#!/bin/bash
set -e

cleanup() {
    pkill -f myteams_server 2>/dev/null || true
    pkill -f myteams_cli 2>/dev/null || true
    sleep 0.5
}

cleanup

echo "=========================================="
echo "TEST REAL MULTI-CLIENT: Login Broadcast"
echo "=========================================="
./myteams_server 6000 > /tmp/server.log 2>&1 &
SERVER_PID=$!
sleep 0.5

# FIFO pour communication
mkfifo /tmp/alice_in /tmp/bob_out 2>/dev/null || true

# Alice: Login et attend
(
    sleep 0.2; echo "login alice"
    sleep 0.3; echo "logout"
    sleep 0.1
) > /tmp/alice_in &
ALICE_IN=$!

# Bob: Rejoins PUIS attend
((
    sleep 0.1; echo "login bob"
    sleep 0.5
) | ./myteams_cli 127.0.0.1 6000 > /tmp/bob_out 2>&1) &
BOB_PID=$!

# Alice se connecte aussi
./myteams_cli 127.0.0.1 6000 < /tmp/alice_in > /tmp/alice_out 2>&1 &
ALICE_PID=$!

wait $BOB_PID $ALICE_PID $ALICE_IN 2>/dev/null || true
kill $SERVER_PID 2>/dev/null || true

echo "---"
echo "Bob received (should include 007 from alice):"
grep "^007" /tmp/bob_out && echo "LOGIN BROADCAST WORKS" || echo "NO LOGIN EVENT"

cleanup

echo ""
echo "=========================================="
echo "TEST REAL MULTI-CLIENT: Create Team Broadcast"
echo "=========================================="
./myteams_server 6001 > /tmp/server.log 2>&1 &
SERVER_PID=$!
sleep 0.5

# Alice: Create team
(
    sleep 0.2; echo "login alice"
    sleep 0.2; echo "create "TestTeam" "Description""
    sleep 0.3; echo "logout"
) > /tmp/alice_in 2>&1 &

# Bob: Just login
(
    sleep 0.3; echo "login bob"
    sleep 0.5
) | ./myteams_cli 127.0.0.1 6001 > /tmp/bob_out 2>&1 &

# Alice
./myteams_cli 127.0.0.1 6001 < /tmp/alice_in > /tmp/alice_out 2>&1

wait
kill $SERVER_PID 2>/dev/null || true

echo "---"
echo "Bob's responses:"
head -20 /tmp/bob_out | grep "^[0-9]"
if grep "^777.*TEAM" /tmp/bob_out; then
    echo "TEAM BROADCAST WORKS"
else
    echo "NO TEAM BROADCAST"
fi

cleanup
