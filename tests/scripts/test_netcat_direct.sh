#!/bin/bash

# Test 0502: /messages
echo "=========================================="
echo "TEST 0502: /messages command"
echo "=========================================="
./myteams_server 5000 > /tmp/server1.log 2>&1 &
SERVER=$!
sleep 0.5

# Alice sends message
(
  sleep 0.1; echo 'login "alice"'
  sleep 0.3; echo 'logout'
) | nc 127.0.0.1 5000 > /tmp/alice1.log 2>&1 &

sleep 0.3

# Bob sends to alice  
(
  sleep 0.1; echo 'login "bob"'
  sleep 0.2; echo 'send "alice" "hello"'
  sleep 0.2; echo 'messages "alice"'
  sleep 0.2; echo 'logout'
) | nc 127.0.0.1 5000 > /tmp/bob1.log 2>&1 &

wait
kill $SERVER 2>/dev/null || true
sleep 0.5

echo "Bob's responses:"
head -20 /tmp/bob1.log | grep "^[0-9]"
