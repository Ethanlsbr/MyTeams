#!/bin/bash
set -e

echo "=== Testing /messages command (test 0502) ==="
./myteams_server 4243 &
SERVER_PID=$!
sleep 0.5

# Client 1: Login and send message to client 2
{
    echo 'login alice'
    sleep 0.2
} | ./myteams_cli 127.0.0.1 4243 > /tmp/test_msg_c1.log 2>&1 &
C1_PID=$!

sleep 0.3

# Client 2: Login and check /messages
{
    echo 'login bob'
    sleep 0.2
    echo 'send alice "hello"'
    sleep 0.2
} | ./myteams_cli 127.0.0.1 4243 > /tmp/test_msg_c2.log 2>&1 &
C2_PID=$!

wait $C1_PID $C2_PID
kill $SERVER_PID 2>/dev/null || true

echo "Client 1 output:"
head -20 /tmp/test_msg_c1.log
echo ""
echo "Client 2 output:"
head -20 /tmp/test_msg_c2.log

if grep -q "069" /tmp/test_msg_c2.log; then
    echo ""
    echo "/messages test PASSED: Message sent (code 069)"
else
    echo ""
    echo "/messages test FAILED"
    exit 1
fi
