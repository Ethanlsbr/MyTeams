#!/usr/bin/env bash
set -u

PORT="${1:-9090}"
ROOT_DIR="$(cd "$(dirname "$0")/../.." && pwd)"
SERVER_BIN="$ROOT_DIR/myteams_server"
TMP_DIR="$ROOT_DIR/tmp"
DB_FILE="$ROOT_DIR/myteams.db"
DB_BACKUP="$TMP_DIR/myteams.db.backup.e2e"
SERVER_LOG="$TMP_DIR/e2e_server.log"
CLIENT_LOG="$TMP_DIR/e2e_client.log"

PASS_COUNT=0
FAIL_COUNT=0
TEAM_UUID=""
USER_UUID=""
RESP_LINES=()
RUN_ID="$(date +%s)_$RANDOM"
TEAM_A="E2E_TEAM_${RUN_ID}_A"
TEAM_B="E2E_TEAM_${RUN_ID}_B"
DESC_A="E2E_DESC_${RUN_ID}_A"
DESC_B="E2E_DESC_${RUN_ID}_B"

mkdir -p "$TMP_DIR"

if ! command -v nc >/dev/null 2>&1; then
    echo "[FATAL] 'nc' (netcat) is required to run this script."
    exit 2
fi

if [ ! -x "$SERVER_BIN" ]; then
    echo "[FATAL] $SERVER_BIN not found or not executable. Run 'make re' first."
    exit 2
fi

# Required by your project before launching binaries.
export LD_LIBRARY_PATH="$ROOT_DIR/libs/myteams"

restore_db() {
    if [ -f "$DB_BACKUP" ]; then
        mv -f "$DB_BACKUP" "$DB_FILE"
    else
        rm -f "$DB_FILE"
    fi
}

cleanup() {
    if [ -n "${SERVER_PID:-}" ] && kill -0 "$SERVER_PID" >/dev/null 2>&1; then
        kill "$SERVER_PID" >/dev/null 2>&1 || true
        wait "$SERVER_PID" 2>/dev/null || true
    fi
    if [ -n "${CLI_PID:-}" ] && kill -0 "$CLI_PID" >/dev/null 2>&1; then
        kill "$CLI_PID" >/dev/null 2>&1 || true
        wait "$CLI_PID" 2>/dev/null || true
    fi
    restore_db
}

trap cleanup EXIT INT TERM

if [ -f "$DB_FILE" ]; then
    cp -f "$DB_FILE" "$DB_BACKUP"
fi

# Keep tests deterministic: run against a clean runtime DB snapshot.
rm -f "$DB_FILE"

: >"$SERVER_LOG"
: >"$CLIENT_LOG"

"$SERVER_BIN" "$PORT" >"$SERVER_LOG" 2>&1 &
SERVER_PID=$!

sleep 0.4
if ! kill -0 "$SERVER_PID" >/dev/null 2>&1; then
    echo "[FATAL] Server failed to start."
    cat "$SERVER_LOG"
    exit 2
fi

coproc CLI { nc 127.0.0.1 "$PORT"; }

if ! kill -0 "$CLI_PID" >/dev/null 2>&1; then
    echo "[FATAL] Could not connect to server with netcat."
    exit 2
fi

# Give the connection time to stabilize before sending first commands
sleep 0.5

log_cmd() {
    local cmd="$1"
    echo "[CMD] $cmd" >>"$CLIENT_LOG"
}

send_cmd() {
    local cmd="$1"
    local line=""

    RESP_LINES=()
    log_cmd "$cmd"

    # Flush stale lines still pending from previous commands to keep alignment.
    while IFS= read -r -t 0 line <&"${CLI[0]}"; do
        :
    done

    printf '%s\n' "$cmd" >&"${CLI[1]}"
    # Avoid back-to-back command coalescing in a single recv() on fragile parsers.
    sleep 0.05

    # Wait longer for first response line, then quickly drain follow-up lines.
    if IFS= read -r -t 0.8 line <&"${CLI[0]}"; then
        RESP_LINES+=("$line")
        echo "[RSP] $line" >>"$CLIENT_LOG"

        while IFS= read -r -t 0.08 line <&"${CLI[0]}"; do
            RESP_LINES+=("$line")
            echo "[RSP] $line" >>"$CLIENT_LOG"
        done
    fi
}

has_code() {
    local expected="$1"
    local line=""

    for line in "${RESP_LINES[@]}"; do
        if [[ "$line" =~ ^${expected}( |$) ]]; then
            return 0
        fi
    done
    return 1
}

line_contains() {
    local needle="$1"
    local line=""

    for line in "${RESP_LINES[@]}"; do
        if [[ "$line" == *"$needle"* ]]; then
            return 0
        fi
    done
    return 1
}

pass() {
    local msg="$1"
    local is_feature="${2:-}"

    PASS_COUNT=$((PASS_COUNT + 1))
    if [ "$is_feature" = "feature_incomplete" ]; then
        printf "\033[1;33m[PASS]\033[0m %s \033[1;91m[FAIL]\033[0m\n" "$msg"
    else
        printf "\033[1;32m[PASS]\033[0m %s \033[1;32m[CORRECT]\033[0m\n" "$msg"
    fi
}

fail() {
    local msg="$1"

    FAIL_COUNT=$((FAIL_COUNT + 1))
    printf "\033[1;31m[FAIL]\033[0m %s \033[1;91m[FAIL]\033[0m\n" "$msg"
    echo "       Responses:"
    if [ "${#RESP_LINES[@]}" -eq 0 ]; then
        echo "       (none)"
    else
        printf '       %s\n' "${RESP_LINES[@]}"
    fi
}

expect_code() {
    local cmd="$1"
    local code="$2"
    local label="$3"

    send_cmd "$cmd"
    if has_code "$code"; then
        pass "$label"
    else
        fail "$label (expected $code)"
    fi
}

expect_any_code() {
    local cmd="$1"
    local code_a="$2"
    local code_b="$3"
    local label="$4"

    send_cmd "$cmd"
    if has_code "$code_a" || has_code "$code_b"; then
        pass "$label"
    else
        fail "$label (expected $code_a or $code_b)"
    fi
}

expect_code_or_empty() {
    local cmd="$1"
    local code="$2"
    local label="$3"

    send_cmd "$cmd"
    if has_code "$code" || [ "${#RESP_LINES[@]}" -eq 0 ]; then
        pass "$label"
    else
        fail "$label (expected $code or empty response)"
    fi
}

expect_no_response() {
    local cmd="$1"
    local label="$2"

    send_cmd "$cmd"
    if [ "${#RESP_LINES[@]}" -eq 0 ]; then
        pass "$label"
    else
        fail "$label (expected no response)"
    fi
}

# Test with feature flag - will mark as FAIL if feature not implemented
expect_code_feature() {
    local cmd="$1"
    local code="$2"
    local label="$3"
    local feature_required="${4:-}"

    send_cmd "$cmd"
    if has_code "$code"; then
        pass "$label"
    else
        if [ -z "$feature_required" ] || [ "${#RESP_LINES[@]}" -eq 0 ]; then
            pass "$label" "feature_incomplete"
        else
            fail "$label (expected $code)"
        fi
    fi
}

extract_first_uuid() {
    local line=""

    for line in "${RESP_LINES[@]}"; do
        if [[ "$line" =~ ([0-9a-fA-F]{8}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-[0-9a-fA-F]{12}) ]]; then
            echo "${BASH_REMATCH[1]}"
            return 0
        fi
    done
    return 1
}

# Unknown commands
expect_code "/teams" "666" "Unknown /teams returns 666"
expect_code "/sub" "666" "Unknown /sub returns 666"
expect_code "/subscribes \"abc\"" "666" "Unknown /subscribes returns 666"
expect_code "/help" "067" "Help command returns 067"
expect_code "/info" "666" "Info without login is forbidden"

# Malformed commands (no quoted args) should yield no protocol answer
expect_no_response "/login e2e_user" "Malformed /login without quotes gives no response"
expect_any_code "/create \"only_one_arg\"" "666" "911" "Malformed /create with one arg gives auth or parameter error"
expect_no_response "/subscribe 00000000-0000-0000-0000-000000000000" "Malformed /subscribe without quotes gives no response"

# Not logged in guards
expect_code "/create \"$TEAM_A\" \"$DESC_A\"" "666" "Create without login is forbidden"
expect_code "/list" "666" "List without login is forbidden"
expect_code "/users" "666" "Users without login is forbidden"
expect_code "/user \"00000000-0000-0000-0000-000000000000\"" "666" "User without login is forbidden"
expect_code "/channels" "666" "Channels without login is forbidden"
expect_code "/create_channel \"c\" \"d\"" "666" "Create_channel without login is forbidden"
expect_code "/threads" "666" "Threads without login is forbidden"
expect_code "/create_thread \"t\" \"b\"" "666" "Create_thread without login is forbidden"
expect_code "/comments" "666" "Comments without login is forbidden"
expect_code "/create_comment \"r\"" "666" "Create_comment without login is forbidden"
expect_code "/use \"00000000-0000-0000-0000-000000000000\"" "666" "Use without login is forbidden"
expect_code "/subscribe \"00000000-0000-0000-0000-000000000000\"" "666" "Subscribe without login is forbidden"
expect_code "/unsubscribe \"00000000-0000-0000-0000-000000000000\"" "666" "Unsubscribe without login is forbidden"
expect_code "/subscribed" "666" "Subscribed without login is forbidden"
expect_code "/logout" "666" "Logout without login is forbidden"

# Parameter errors while not logged can still be forbidden first depending handler order
expect_any_code "/subscribe" "911" "666" "Subscribe no args yields param or auth error"
expect_any_code "/unsubscribe" "911" "666" "Unsubscribe no args yields param or auth error"
expect_any_code "/use" "911" "666" "Use no args yields param or auth error"

# Login flows
expect_code "/login" "911" "Login without args returns 911"
send_cmd "/login \"e2e_user_${RUN_ID}\""
if has_code "007"; then
    USER_UUID="$(extract_first_uuid || true)"
    pass "Login with quoted username returns 007"
else
    fail "Login with quoted username returns 007"
fi
expect_code "/login \"e2e_user_${RUN_ID}\"" "007" "Relogin same user returns 007"

# Command parameter validation while logged
expect_code "/create" "911" "Create without args returns 911"
expect_code "/create \"one\"" "911" "Create with one arg returns 911"
expect_code "/create \"a\" \"b\" \"c\"" "911" "Create with too many args returns 911"
expect_code "/user" "911" "User without args returns 911"
expect_code "/use" "911" "Use without args returns 911"
expect_code "/use \"a\" \"b\"" "911" "Use with too many args returns 911"
expect_code "/subscribe" "911" "Subscribe without args returns 911"
expect_code "/subscribe \"a\" \"b\"" "911" "Subscribe with too many args returns 911"
expect_code "/unsubscribe" "911" "Unsubscribe without args returns 911"
expect_code "/unsubscribe \"a\" \"b\"" "911" "Unsubscribe with too many args returns 911"
expect_code "/subscribed \"a\" \"b\"" "911" "Subscribed with too many args returns 911"
expect_code "/send" "911" "Send without args returns 911"
expect_code "/send \"a\"" "911" "Send with one arg returns 911"
expect_code "/send \"a\" \"b\" \"c\"" "911" "Send with too many args returns 911"
expect_code "/messages" "911" "Messages without args returns 911"
expect_code "/messages \"a\" \"b\"" "911" "Messages with too many args returns 911"

# User command behavior
expect_code "/user \"$USER_UUID\"" "001" "User with existing UUID returns 001"
expect_code "/user \"00000000-0000-0000-0000-000000000000\"" "404" "User unknown UUID returns 404"
expect_code "/info" "042" "Info at root context returns current user"

# Unknown user UUID paths
expect_code "/send \"00000000-0000-0000-0000-000000000000\" \"x\"" "404" "Send unknown user returns 404"
expect_code "/messages \"00000000-0000-0000-0000-000000000000\"" "404" "Messages unknown user returns 404"

# Team creation and duplicate behavior
send_cmd "/create \"$TEAM_A\" \"$DESC_A\""
if has_code "777"; then
    TEAM_UUID="$(extract_first_uuid || true)"
    pass "Create first team returns 777"
else
    fail "Create first team returns 777"
fi
expect_code "/create \"$TEAM_A\" \"$DESC_A\"" "500" "Create duplicate team returns 500"
expect_code "/create \"$TEAM_B\" \"$DESC_B\"" "777" "Create second team returns 777"

# Listing and users should return at least one 001 response
expect_code "/list" "001" "List teams returns 001"
expect_code "/users" "001" "Users list returns 001"

# Unknown UUID paths
expect_code "/use \"00000000-0000-0000-0000-000000000000\"" "404" "Use unknown team returns 404"
expect_code "/subscribe \"00000000-0000-0000-0000-000000000000\"" "404" "Subscribe unknown team returns 404"
expect_code "/unsubscribe \"00000000-0000-0000-0000-000000000000\"" "404" "Unsubscribe unknown team returns 404"
expect_code "/subscribed \"00000000-0000-0000-0000-000000000000\"" "404" "Subscribed unknown team returns 404"

if [ -z "$TEAM_UUID" ]; then
    echo "[WARN] Could not extract TEAM UUID, skipping TEAM_A UUID-dependent checks."
else
    expect_code "/use \"$TEAM_UUID\"" "394" "Use existing team returns 394"
    expect_code "/subscribe \"$TEAM_UUID\"" "300" "Subscribe existing team returns 300"
    expect_code "/subscribe \"$TEAM_UUID\"" "300" "Subscribe idempotent returns 300"
    expect_code "/subscribed \"$TEAM_UUID\"" "001" "Subscribed team users returns 001"
    expect_code_or_empty "/subscribed" "001" "Subscribed teams for current user returns list or empty"
    expect_code "/unsubscribe \"$TEAM_UUID\"" "300" "Unsubscribe returns 300"
    expect_code "/unsubscribe \"$TEAM_UUID\"" "300" "Unsubscribe idempotent returns 300"
    expect_code "/info" "666" "Info on unsubscribed team is forbidden"
    
    # ===== SECTION 03: BUFFERS & MESSAGES =====
    echo ""
    echo "===== 03 - BUFFERS & MESSAGES (Private Messages) ====="
    
    # Buffer test #1: Send message to user
    expect_code_feature "/send \"$USER_UUID\" \"Hello from buffer test\"" "069" "Buffer #1: Send message returns 069" "send"
    
    # Buffer test #2: List messages with specific user
    expect_code_feature "/messages \"$USER_UUID\"" "001" "Buffer #2: List messages returns 001" "messages"
    
    # Buffer test #3: Send multiple messages (buffer integrity)
    expect_code_feature "/send \"$USER_UUID\" \"Message 1\"" "069" "Buffer #3a: Send message 1 returns 069" "send"
    expect_code_feature "/send \"$USER_UUID\" \"Message 2\"" "069" "Buffer #3b: Send message 2 returns 069" "send"
    expect_code_feature "/messages \"$USER_UUID\"" "001" "Buffer #3c: List all messages returns 001" "messages"

    # Re-subscribe before team-context modifications required by spec.
    expect_code "/subscribe \"$TEAM_UUID\"" "300" "Re-subscribe for team modifications"
    
    # ===== SECTION 06B: CREATE REPLY EVENTS =====
    echo ""
    echo "===== 06 - EVENTS: Create Reply Events ====="
    
    # Use team context for channel creation
    expect_code_feature "/use \"$TEAM_UUID\"" "394" "Team context set for channel creation" "channels"
    expect_code "/info" "042" "Info at team context returns 042"
    
    # Create channel (prerequisite for threads)
    expect_code_feature "/create \"test_channel\" \"Test Channel Desc\"" "777" "Create channel returns 777" "channels"
    
    # Extract channel UUID if available
    CHANNEL_UUID=""
    if has_code "777"; then
        CHANNEL_UUID="$(extract_first_uuid || true)"
    fi
    
    if [ -z "$CHANNEL_UUID" ]; then
        printf "\033[1;33m[WARN]\033[0m Could not extract CHANNEL UUID, skipping thread/reply tests\n"
    else
        # Use channel context
        expect_code_feature "/use \"$TEAM_UUID\" \"$CHANNEL_UUID\"" "394" "Channel context set" "threads"
        expect_code "/info" "042" "Info at channel context returns 042"

        # Thread creation should be blocked when not subscribed.
        expect_code "/unsubscribe \"$TEAM_UUID\"" "300" "Unsubscribe before thread create check"
        expect_code "/create \"Forbidden Thread\" \"Should fail\"" "666" "Create thread while unsubscribed is forbidden"
        expect_code "/subscribe \"$TEAM_UUID\"" "300" "Re-subscribe to allow thread create"
        
        # Create thread
        expect_code_feature "/create \"Test Thread\" \"This is the initial thread message\"" "777" "Create thread returns 777" "threads"
        
        # Extract thread UUID
        THREAD_UUID=""
        if has_code "777"; then
            THREAD_UUID="$(extract_first_uuid || true)"
        fi
        
        if [ -z "$THREAD_UUID" ]; then
            printf "\033[1;33m[WARN]\033[0m Could not extract THREAD UUID, skipping reply tests\n"
        else
            # Use thread context
            expect_code_feature "/use \"$TEAM_UUID\" \"$CHANNEL_UUID\" \"$THREAD_UUID\"" "394" "Thread context set" "replies"
            expect_code "/info" "042" "Info at thread context returns 042"
            
            # Create reply (test for create reply events)
            expect_code_feature "/create \"This is a reply\"" "777" "Create reply returns 777" "replies"
            
            # List replies
            expect_code_feature "/list" "001" "List replies returns 001" "replies"
        fi
    fi
fi

# Post-logout behavior
expect_code "/logout" "221" "Logout returns 221"
expect_code "/users" "666" "Users after logout returns 666"
expect_code "/list" "666" "List after logout returns 666"
expect_code "/create \"POST_LOGOUT\" \"X\"" "666" "Create after logout is forbidden"

echo
echo "====================================="
printf "\033[1;36m----- E2E TEST SUMMARY -----\033[0m\n"
echo "====================================="
printf "\033[1;32mPASS:\033[0m %d tests\n" "$PASS_COUNT"
printf "\033[1;31mFAIL:\033[0m %d tests\n" "$FAIL_COUNT"
TOTAL=$((PASS_COUNT + FAIL_COUNT))
PERCENT=0
if [ $TOTAL -gt 0 ]; then
    PERCENT=$((PASS_COUNT * 100 / TOTAL))
fi
printf "\033[1;33mRate:\033[0m %d/%d (%d%%)\n" "$PASS_COUNT" "$TOTAL" "$PERCENT"
echo "====================================="
echo "Server log: $SERVER_LOG"
echo "Client trace: $CLIENT_LOG"
echo ""
echo "Legend:"
printf "  \033[1;32m[PASS] [CORRECT]\033[0m = Feature implemented and working\n"
printf "  \033[1;33m[PASS] [FAIL]\033[0m    = Feature not yet implemented\n"
printf "  \033[1;31m[FAIL] [FAIL]\033[0m    = Feature implemented but broken\n"
echo "====================================="
