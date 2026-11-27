#!/bin/bash

echo "=========================================="
echo "VÉRIFICATION: TOUTES LES FONCTIONS SERVER"
echo "=========================================="

SERVER_FUNCS=(
    "server_event_team_created"
    "server_event_channel_created"
    "server_event_thread_created"
    "server_event_reply_created"
    "server_event_user_subscribed"
    "server_event_user_unsubscribed"
    "server_event_user_created"
    "server_event_user_loaded"
    "server_event_user_logged_in"
    "server_event_user_logged_out"
    "server_event_private_message_sended"
)

for func in "${SERVER_FUNCS[@]}"
do
    count=$(grep -r "$func" server/src --include="*.c" | grep -v "^Binary" | wc -l)
    if [ $count -gt 0 ]; then
        echo "$func - APPELÉE ($count fois)"
        grep -r "$func" server/src --include="*.c" | head -1 | cut -d: -f1
    else
        echo "$func - NON APPELÉE"
    fi
done

echo ""
echo "=========================================="
echo "VÉRIFICATION: TOUTES LES FONCTIONS CLIENT"
echo "=========================================="

CLIENT_FUNCS=(
    "client_event_logged_in"
    "client_event_logged_out"
    "client_event_team_created"
    "client_event_channel_created"
    "client_event_thread_created"
    "client_event_thread_reply_received"
    "client_event_private_message_received"
    "client_print_team"
    "client_print_channel"
    "client_print_thread"
    "client_print_user"
    "client_print_users"
    "client_print_teams"
)

for func in "${CLIENT_FUNCS[@]}"
do
    count=$(grep -r "$func" client/src --include="*.cpp" | wc -l)
    if [ $count -gt 0 ]; then
        echo "$func - APPELÉE ($count fois)"
    else
        echo "$func - NON APPELÉE"
    fi
done
