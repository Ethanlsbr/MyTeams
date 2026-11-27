#!/bin/bash

# Start server in background
./myteams_server 4242 &
SERVER_PID=$!
sleep 1

# Test multi-client broadcast
{
    echo "login alice"
    sleep 0.3
    echo "create \"Team1\" \"First Team\""
    sleep 0.5
} | ./myteams_cli 127.0.0.1 4242 > /tmp/alice.log 2>&1 &
ALICE_PID=$!

sleep 0.5

# Bob logs in and should receive Alice's login + creation events
{
    echo "login bob"
    sleep 0.5
    echo "exit"
} | ./myteams_cli 127.0.0.1 4242 > /tmp/bob.log 2>&1 &
BOB_PID=$!

wait $ALICE_PID
wait $BOB_PID
kill $SERVER_PID 2>/dev/null

echo "=== ALICE'S LOG ==="
cat /tmp/alice.log

echo ""
echo "=== BOB'S LOG (should include events broadcast) ==="
cat /tmp/bob.log

# Check if bob received team creation event
if grep -q "777" /tmp/bob.log; then
    echo ""
    echo "BROADCAST WORKING: Bob received event code 777"
else
    echo ""
    echo "NO BROADCAST: Bob didn't receive events"
fi
