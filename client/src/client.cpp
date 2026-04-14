/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** client.cpp
*/

#include "client.hpp"
#include "responseparser.hpp"
#include <algorithm>
#include <arpa/inet.h>
#include <cctype>
#include <ctime>
#include <iostream>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

extern "C" {
#include "logging_client.h"
}

namespace {
static std::vector<std::string> extract_quoted_args(const std::string &input)
{
    std::vector<std::string> args;
    bool in_quotes = false;
    std::string current;

    for (char c : input) {
        if (c == '"') {
            if (in_quotes)
                args.push_back(current);
            current.clear();
            in_quotes = !in_quotes;
        } else if (in_quotes) {
            current += c;
        }
    }
    return args;
}

static int safe_to_int(const std::string &value, int fallback)
{
    try {
        return std::stoi(value);
    } catch (...) {
        return fallback;
    }
}

static time_t safe_to_time(const std::string &value, time_t fallback)
{
    try {
        return static_cast<time_t>(std::stoll(value));
    } catch (...) {
        return fallback;
    }
}

static bool looks_numeric(const std::string &value)
{
    if (value.empty())
        return false;
    for (char c : value) {
        if (!std::isdigit(static_cast<unsigned char>(c)))
            return false;
    }
    return true;
}
}

namespace myteams {
    Client::Client(const std::string &ip, int port) : _socket(-1),
        _running(false), _lastArgCount(0)
    {
        setupConnection(ip, port);
    }

    Client::~Client()
    {
        if (_socket != -1)
            close(_socket);
    }

    void Client::setupConnection(const std::string &ip, int port)
    {
        struct sockaddr_in server_addr;

        _socket = socket(AF_INET, SOCK_STREAM, 0);
        if (_socket < 0)
            throw std::runtime_error("Failed to create socket");
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        if (inet_pton(AF_INET, ip.c_str(), &server_addr.sin_addr) <= 0)
            throw std::runtime_error("Invalid IP address");
        if (connect(_socket, (struct sockaddr *)&server_addr,
            sizeof(server_addr)) < 0)
            throw std::runtime_error("Connection failed");
        _running = true;
    }

    void Client::handleServerResponse(struct pollfd &fd)
    {
        char buffer[2048];
        ssize_t bytes = 0;
        size_t pos = 0;
        std::string line;
        ResponseParser parser;

        if (!(fd.revents & POLLIN) && !(fd.revents & POLLHUP))
            return;
        bytes = read(_socket, buffer, sizeof(buffer) - 1);
        if (bytes <= 0) {
            std::cout << "\n[myTeams] Server disconnected." << std::endl;
            _running = false;
            return;
        }
        buffer[bytes] = '\0';
        _recvBuffer.append(buffer, static_cast<size_t>(bytes));
        while ((pos = _recvBuffer.find('\n')) != std::string::npos) {
            line = _recvBuffer.substr(0, pos + 1);
            _recvBuffer.erase(0, pos + 1);
            parser.parse(line);
            dispatchEvent(parser);
        }
    }

    void Client::dispatchEvent(const ResponseParser &parser)
    {
        int code = parser.getCode();
        const std::vector<std::string> &args = parser.getArgs();

        if ((code == 7) && (args.size() >= 2)) {
            if (_lastCommand == "/login")
                _selfUuid = args[0];
            client_event_logged_in(args[0].c_str(), args[1].c_str());
            return;
        }
        if ((code == 221) && (args.size() >= 2)) {
            client_event_logged_out(args[0].c_str(), args[1].c_str());
            return;
        }
        if ((code == 666) && (_lastCommand != "/login")) {
            client_error_unauthorized();
            return;
        }
        if ((code == 500) && (_lastCommand == "/create")) {
            client_error_already_exist();
            return;
        }
        if (code == 404) {
            if (_lastCommand == "/subscribe" || _lastCommand == "/unsubscribe"
                || _lastCommand == "/subscribed") {
                client_error_unknown_team(_lastArgs.empty() ? "" :
                    _lastArgs[0].c_str());
                return;
            }
            if (_lastCommand == "/user") {
                client_error_unknown_user(_lastArgs.empty() ? "" :
                    _lastArgs[0].c_str());
                return;
            }
            if (!_threadCtx.empty()) {
                client_error_unknown_thread(_threadCtx.c_str());
                return;
            }
            if (!_chanCtx.empty()) {
                client_error_unknown_channel(_chanCtx.c_str());
                return;
            }
        }
        if ((code == 394) && (_lastCommand == "/use") && !args.empty()) {
            if (_lastArgCount == 1) {
                _teamCtx = args[0];
                _chanCtx.clear();
                _threadCtx.clear();
            }
            if ((_lastArgCount >= 2) && (_lastArgs.size() >= 2)) {
                _chanCtx = _lastArgs[1];
                _threadCtx.clear();
            }
            if ((_lastArgCount >= 3) && (_lastArgs.size() >= 3))
                _threadCtx = _lastArgs[2];
            return;
        }
        if ((code == 300) && (args.size() >= 2)) {
            if (_lastCommand == "/subscribe")
                client_print_subscribed(args[1].c_str(), args[0].c_str());
            if (_lastCommand == "/unsubscribe")
                client_print_unsubscribed(args[1].c_str(), args[0].c_str());
            return;
        }
        if ((code == 69) && (args.size() >= 2)) {
            if ((_lastCommand != "/send") && (_lastCommand != "/messages"))
                client_event_private_message_received(args[0].c_str(),
                    args[1].c_str());
            return;
        }
        if ((code == 777) && (args.size() >= 3)) {
            // Broadcast: team creation from another client
            if ((args[0] == "TEAM") && (args.size() >= 4)) {
                client_event_team_created(args[1].c_str(), args[2].c_str(),
                    args[3].c_str());
                return;
            }
            // Broadcast: channel creation from another client
            if ((args[0] == "CHANNEL") && (args.size() >= 4)) {
                client_event_channel_created(args[2].c_str(), args[3].c_str(),
                    "");
                return;
            }
            // Broadcast: thread creation from another client
            if ((args[0] == "THREAD") && (args.size() >= 6)) {
                client_event_thread_created(args[3].c_str(), "author_unknown",
                    time(NULL), args[4].c_str(), args[5].c_str());
                return;
            }
            // Broadcast: passive reply (old format with 4 args starting with UUID)
            if ((_lastCommand != "/create") && (args.size() >= 4) &&
                (args[0] != "TEAM") && (args[0] != "CHANNEL") && 
                (args[0] != "THREAD")) {
                client_event_thread_reply_received(args[0].c_str(),
                    args[1].c_str(), args[2].c_str(), args[3].c_str());
                return;
            }
            // Own actions
            if ((_lastCommand == "/create") && (_lastArgCount == 2) &&
                _teamCtx.empty()) {
                client_print_team_created(args[0].c_str(), args[1].c_str(),
                    args[2].c_str());
                client_event_team_created(args[0].c_str(), args[1].c_str(),
                    args[2].c_str());
                return;
            }
            if ((_lastCommand == "/create") && (_lastArgCount == 2) &&
                !_teamCtx.empty() && _chanCtx.empty()) {
                client_print_channel_created(args[0].c_str(), args[1].c_str(),
                    args[2].c_str());
                client_event_channel_created(args[0].c_str(), args[1].c_str(),
                    args[2].c_str());
                return;
            }
            if ((_lastCommand == "/create") && (_lastArgCount == 2)) {
                client_print_thread_created(args[0].c_str(), _selfUuid.c_str(),
                    time(NULL), args[1].c_str(), args[2].c_str());
                client_event_thread_created(args[0].c_str(), _selfUuid.c_str(),
                    time(NULL), args[1].c_str(), args[2].c_str());
                return;
            }
        }
        if ((code == 777) && (args.size() >= 2) && (_lastArgCount == 1) &&
            (_lastCommand == "/create")) {
            client_print_reply_created(_threadCtx.c_str(), _selfUuid.c_str(),
                time(NULL), args[1].c_str());
            client_event_thread_reply_received(_teamCtx.c_str(),
                _threadCtx.c_str(), _selfUuid.c_str(), args[1].c_str());
            return;
        }
        if (((code == 1) || (code == 42)) && (args.size() >= 3)) {
            if (_lastCommand == "/user") {
                client_print_user(args[0].c_str(), args[1].c_str(),
                    safe_to_int(args[2], 0));
                return;
            }
            if ((_lastCommand == "/users") || ((_lastCommand == "/subscribed")
                && (_lastArgCount == 1))) {
                client_print_users(args[0].c_str(), args[1].c_str(),
                    safe_to_int(args[2], 0));
                return;
            }
            if ((_lastCommand == "/subscribed") && (_lastArgCount == 0)) {
                client_print_teams(args[0].c_str(), args[1].c_str(),
                    args[2].c_str());
                return;
            }
            if ((_lastCommand == "/messages") && (args.size() >= 3)) {
                client_private_message_print_messages(args[0].c_str(),
                    safe_to_time(args[1], time(NULL)), args[2].c_str());
                return;
            }
            if (_lastCommand == "/list") {
                if (args.size() >= 5) {
                    client_channel_print_threads(args[0].c_str(),
                        args[1].c_str(), safe_to_time(args[2], time(NULL)),
                        args[3].c_str(), args[4].c_str());
                    return;
                }
                if (args.size() >= 4) {
                    client_thread_print_replies(args[0].c_str(),
                        args[1].c_str(), safe_to_time(args[2], time(NULL)),
                        args[3].c_str());
                    return;
                }
                if (_teamCtx.empty())
                    client_print_teams(args[0].c_str(), args[1].c_str(),
                        args[2].c_str());
                else
                    client_team_print_channels(args[0].c_str(),
                        args[1].c_str(), args[2].c_str());
                return;
            }
            if (_lastCommand == "/info") {
                if (args.size() >= 5) {
                    client_print_thread(args[0].c_str(), args[1].c_str(),
                        safe_to_time(args[2], time(NULL)), args[3].c_str(),
                        args[4].c_str());
                    return;
                }
                if (looks_numeric(args[2])) {
                    client_print_user(args[0].c_str(), args[1].c_str(),
                        safe_to_int(args[2], 0));
                    return;
                }
                if (_chanCtx.empty())
                    client_print_team(args[0].c_str(), args[1].c_str(),
                        args[2].c_str());
                else
                    client_print_channel(args[0].c_str(), args[1].c_str(),
                        args[2].c_str());
            }
        }
    }

    void Client::handleUserInput(struct pollfd &fd)
    {
        std::string input;

        if (!(fd.revents & POLLIN))
            return;
        if (!std::getline(std::cin, input)) {
            _running = false;
            return;
        }
        if (input == "/quit") {
            _running = false;
            return;
        }
        if (!input.empty()) {
            _lastCommand = input.substr(0, input.find(' '));
            _lastArgCount = static_cast<int>(std::count(input.begin(),
                input.end(), '"') / 2);
            _lastArgs = extract_quoted_args(input);
            input += "\n";
            write(_socket, input.c_str(), input.length());
        }
    }

    void Client::run()
    {
        struct pollfd fds[2];

        fds[0].fd = STDIN_FILENO;
        fds[0].events = POLLIN;
        fds[1].fd = _socket;
        fds[1].events = POLLIN;
        std::cout << "[myTeams] Connected to the server. Ready." << std::endl;
        while (_running) {
            if (poll(fds, 2, -1) < 0)
                break;
            handleServerResponse(fds[1]);
            handleUserInput(fds[0]);
        }
    }
}
