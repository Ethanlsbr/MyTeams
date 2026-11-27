#!/bin/bash

# Test script for thread and comment handlers

cd /home/leo/epitech/my_teams

# Start server in background
timeout 30 ./myteams_server 8080 &
SERVER_PID=$!
sleep 2

# Connect and test
{
    echo '/login "test_user"'
    sleep 0.5
    echo '/create "TestTeam" "Description"'
    sleep 0.5
    echo '/list'
    sleep 0.5
    # Get the team ID from the output and use it
    echo '/use "TestTeam"'
    sleep 0.5
    # Create a thread
    echo '/create_thread "First Thread" "This is the body"'
    sleep 0.5
    # List threads
    echo '/threads'
    sleep 0.5
    # Create a comment
    echo '/create_comment "First Thread" "Great thread!"'
    sleep 0.5
    # List comments
    echo '/comments "First Thread"'
    sleep 0.5
    echo '/logout'
} | nc 127.0.0.1 8080

# Clean up
kill $SERVER_PID 2>/dev/null
wait $SERVER_PID 2>/dev/null

echo "Test completed"
