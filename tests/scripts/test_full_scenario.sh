#!/bin/bash
./myteams_server 4244 &
SERVER_PID=$!
sleep 0.5

# Test 1: Multi-client events (login/logout/create)
echo "=== Testing Multi-Client Events (Tests 0601-0603, 0802-0804) ==="

printf '%s\n' \
    'login alice' \
    'create "Team1" "Description"' \
    'use "Team1"' \
    'subscribe' \
    'create "Channel1" "Channel Desc"' \
    'use "Channel1"' \
    'subscribe' \
    'create "Title" "Body text"' \
    'exit' | ./myteams_cli 127.0.0.1 4244 > /tmp/alice.log 2>&1 &
ALICE_PID=$!

sleep 0.3

printf '%s\n' \
    'login bob' \
    'exit' | ./myteams_cli 127.0.0.1 4244 > /tmp/bob.log 2>&1 &
BOB_PID=$!

wait $ALICE_PID $BOB_PID
kill $SERVER_PID 2>/dev/null || true

echo ""
echo "=== ALICE'S LOG (creator) ==="
grep -E "^(007|221|777|394|300|042)" /tmp/alice.log | head -20 || echo "No response codes found"

echo ""
echo "=== BOB'S LOG (broadcaster receiver) ==="
grep -E "^(007|221|777|394|300|042)" /tmp/bob.log | head -20 || echo "No response codes found"

# Check for broadcasts
echo ""
if grep -q "^777" /tmp/bob.log; then
    echo "BROADCASTS WORKING: Bob received event (code 777)"
    grep "^777" /tmp/bob.log
else
    echo "NO BROADCASTS: Bob didn't receive any 777 events"
fi

if grep -q "^007" /tmp/bob.log; then
    echo "LOGIN EVENT: Bob received Alice's login (code 007)"
else
    echo "NO LOGIN EVENT: Bob didn't receive Alice's login (code 007)"
fi
