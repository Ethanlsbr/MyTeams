#!/bin/bash

# Cleanup
pkill -f myteams_server 2>/dev/null || true
pkill -f myteams_cli 2>/dev/null || true
sleep 1

echo "=========================================="
echo "TEST 0502: /messages command"
echo "=========================================="
./myteams_server 4250 &
SERVER_PID=$!
sleep 0.5

# Setup: 2 clients, alice sends message to bob
(
  printf 'login alice\nlogout\n'
  sleep 1
) | ./myteams_cli 127.0.0.1 4250 > /tmp/t0502_c1.log 2>&1 &

sleep 0.3

(
  printf 'login bob\nsend alice "test message"\nmessages alice\nlogout\n'
  sleep 1
) | ./myteams_cli 127.0.0.1 4250 > /tmp/t0502_c2.log 2>&1 &

wait
kill $SERVER_PID 2>/dev/null || true
sleep 0.5

echo "Client 2 response codes:"
grep -o "^[0-9][0-9][0-9]" /tmp/t0502_c2.log | head -10
if grep -q "^069" /tmp/t0502_c2.log; then
    echo "TEST 0502 PASS: Send message returns 069"
else
    echo "TEST 0502 FAIL: No 069 response"
fi
echo ""

# Cleanup
pkill -f myteams_server 2>/dev/null || true
wait 2>/dev/null || true
sleep 1

echo "=========================================="
echo "TEST 0601: Events - Login broadcast"
echo "=========================================="
./myteams_server 4251 &
SERVER_PID=$!
sleep 0.5

# Alice logs in
(
  printf 'login alice\n'
  sleep 0.5
) | ./myteams_cli 127.0.0.1 4251 > /tmp/t0601_c1.log 2>&1 &

sleep 0.3

# Bob logs in (should see alice's 007)
(
  printf 'login bob\nlogout\n'
  sleep 0.5
) | ./myteams_cli 127.0.0.1 4251 > /tmp/t0601_c2.log 2>&1 &

wait
kill $SERVER_PID 2>/dev/null || true
sleep 0.5

echo "Bob's responses:"
grep -o "^[0-9][0-9][0-9]" /tmp/t0601_c2.log | head -5
if grep "^007" /tmp/t0601_c2.log | grep -q alice; then
    echo "TEST 0601 PASS: Bob received alice's login event (007)"
else
    echo "TEST 0601 FAIL: Bob didn't receive alice's login broadcast"
fi
echo ""

# Cleanup
pkill -f myteams_server 2>/dev/null || true
wait 2>/dev/null || true
sleep 1

echo "=========================================="
echo "TEST 0602: Events - Logout broadcast"
echo "=========================================="
./myteams_server 4252 &
SERVER_PID=$!
sleep 0.5

# Alice logs in, then logs out
(
  printf 'login alice\nlogout\n'
  sleep 0.3
) | ./myteams_cli 127.0.0.1 4252 > /tmp/t0602_c1.log 2>&1 &

sleep 0.2

# Bob logs in, waits for alice logout, then checks
(
  printf 'login bob\nlogout\n'
  sleep 1
) | ./myteams_cli 127.0.0.1 4252 > /tmp/t0602_c2.log 2>&1 &

wait
kill $SERVER_PID 2>/dev/null || true
sleep 0.5

echo "Bob's responses:"
grep -o "^[0-9][0-9][0-9]" /tmp/t0602_c2.log | head -5
if grep "^221" /tmp/t0602_c2.log | grep -q alice; then
    echo "TEST 0602 PASS: Bob received alice's logout event (221)"
else
    echo "TEST 0602 FAIL: Bob didn't receive alice's logout broadcast"
fi
echo ""

# Cleanup
pkill -f myteams_server 2>/dev/null || true
wait 2>/dev/null || true
sleep 1

echo "=========================================="
echo "TEST 0603: Events - Reply broadcast"
echo "=========================================="
./myteams_server 4253 &
SERVER_PID=$!
sleep 0.5

# Alice: create team/channel/thread/reply, subscribe
(
  printf 'login alice\ncreate "T1" "Desc"\nuse "T1"\nsubscribe\ncreate "C1" "CDesc"\nuse "C1"\nsubscribe\ncreate "Th1" "ThBody"\nuse "Th1"\ncreate "Reply1"\nlogout\n'
  sleep 1
) | ./myteams_cli 127.0.0.1 4253 > /tmp/t0603_c1.log 2>&1 &

sleep 0.5

# Bob: login, subscribe to same team/channel, wait for events
(
  printf 'login bob\n'
  sleep 0.3
) | ./myteams_cli 127.0.0.1 4253 > /tmp/t0603_c2.log 2>&1 &

wait
kill $SERVER_PID 2>/dev/null || true
sleep 0.5

echo "Bob's responses:"
grep -o "^[0-9][0-9][0-9]" /tmp/t0603_c2.log | head -10
# Check if bob saw the reply (777 code with alice's thread context)
if grep "^777" /tmp/t0603_c2.log; then
    echo "TEST 0603 PASS: Bob received reply event (777)"
else
    echo "TEST 0603 FAIL: Bob didn't receive reply broadcast event"
fi
echo ""

# Cleanup
pkill -f myteams_server 2>/dev/null || true
wait 2>/dev/null || true
sleep 1

echo "=========================================="
echo "TEST 0802: Create channel with broadcast"
echo "=========================================="
./myteams_server 4254 &
SERVER_PID=$!
sleep 0.5

# Alice: create team, create channel
(
  printf 'login alice\ncreate "T2" "Desc"\nuse "T2"\nsubscribe\ncreate "C2" "CDesc"\nlogout\n'
  sleep 1
) | ./myteams_cli 127.0.0.1 4254 > /tmp/t0802_c1.log 2>&1 &

sleep 0.3

# Bob: should see channel creation broadcast
(
  printf 'login bob\n'
  sleep 0.5
) | ./myteams_cli 127.0.0.1 4254 > /tmp/t0802_c2.log 2>&1 &

wait
kill $SERVER_PID 2>/dev/null || true
sleep 0.5

echo "Alice's creation:"
grep "^777" /tmp/t0802_c1.log | head -2
echo "Bob's events:"
grep "^777" /tmp/t0802_c2.log | head -2
if grep "^777.*CHANNEL" /tmp/t0802_c2.log; then
    echo "TEST 0802 PASS: Bob received channel creation broadcast"
else
    echo "TEST 0802 FAIL: Bob didn't receive channel creation (777 CHANNEL)"
fi
echo ""

# Cleanup
pkill -f myteams_server 2>/dev/null || true
wait 2>/dev/null || true
sleep 1

echo "=========================================="
echo "TEST 0803: Create thread with broadcast"
echo "=========================================="
./myteams_server 4255 &
SERVER_PID=$!
sleep 0.5

# Alice: create complete structure + thread
(
  printf 'login alice\ncreate "T3" "Desc"\nuse "T3"\nsubscribe\ncreate "C3" "CDesc"\nuse "C3"\nsubscribe\ncreate "Thread" "Body"\nlogout\n'
  sleep 1
) | ./myteams_cli 127.0.0.1 4255 > /tmp/t0803_c1.log 2>&1 &

sleep 0.3

# Bob: should see thread creation broadcast
(
  printf 'login bob\n'
  sleep 0.5
) | ./myteams_cli 127.0.0.1 4255 > /tmp/t0803_c2.log 2>&1 &

wait
kill $SERVER_PID 2>/dev/null || true
sleep 0.5

echo "Bob's events (looking for THREAD broadcast):"
grep "^777" /tmp/t0803_c2.log | grep THREAD || echo "... checking"
if grep "^777.*THREAD" /tmp/t0803_c2.log; then
    echo "TEST 0803 PASS: Bob received thread creation broadcast"
else
    echo "TEST 0803 FAIL: Bob didn't receive thread creation (777 THREAD)"
fi
echo ""

# Cleanup
pkill -f myteams_server 2>/dev/null || true
wait 2>/dev/null || true
sleep 1

echo "=========================================="
echo "TEST 0804: Create reply with broadcast"
echo "=========================================="
./myteams_server 4256 &
SERVER_PID=$!
sleep 0.5

# Alice: create complete structure + reply
(
  printf 'login alice\ncreate "T4" "Desc"\nuse "T4"\nsubscribe\ncreate "C4" "CDesc"\nuse "C4"\nsubscribe\ncreate "Thread" "Body"\nuse "Thread"\ncreate "Reply"\nlogout\n'
  sleep 1
) | ./myteams_cli 127.0.0.1 4256 > /tmp/t0804_c1.log 2>&1 &

sleep 0.3

# Bob: subscribe to same context, should see reply broadcast
(
  printf 'login bob\n'
  sleep 0.5
) | ./myteams_cli 127.0.0.1 4256 > /tmp/t0804_c2.log 2>&1 &

wait
kill $SERVER_PID 2>/dev/null || true
sleep 0.5

echo "Bob's responses:"
grep "^777" /tmp/t0804_c2.log | head -3
if grep "^777" /tmp/t0804_c2.log | grep -qv "TEAM\|CHANNEL\|THREAD"; then
    echo "TEST 0804 PASS: Bob received reply creation broadcast (777 without type marker)"
else
    echo "TEST 0804 FAIL: Bob didn't receive reply broadcast"
fi

# Final cleanup
pkill -f myteams_server 2>/dev/null || true
pkill -f myteams_cli 2>/dev/null || true

echo ""
echo "=========================================="
echo "SUMMARY"
echo "=========================================="
