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
class ParserUtils {
    public:
        static std::vector<std::string> extractQuotedArgs(const std::string &input)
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

        static bool looksNumeric(const std::string &value)
        {
            if (value.empty())
                return false;
            for (char c : value) {
                if (!std::isdigit(static_cast<unsigned char>(c)))
                    return false;
            }
            return true;
        }
};

class SocketReader {
    public:
        static bool hasServerEvent(const struct pollfd &fd)
        {
            return (fd.revents & POLLIN) || (fd.revents & POLLHUP);
        }

        static bool appendSocketData(int socket_fd, std::string &recv_buffer)
        {
            char buffer[2048];
            ssize_t bytes = read(socket_fd, buffer, sizeof(buffer) - 1);

            if (bytes <= 0)
                return false;
            buffer[bytes] = '\0';
            recv_buffer.append(buffer, static_cast<size_t>(bytes));
            return true;
        }
};

class EventDispatcher {
    public:
        EventDispatcher(const std::string &last_command, int last_arg_count,
            const std::vector<std::string> &last_args, std::string &self_uuid,
            std::string &team_ctx, std::string &chan_ctx,
            std::string &thread_ctx) : _lastCommand(last_command),
            _lastArgCount(last_arg_count), _lastArgs(last_args),
            _selfUuid(self_uuid), _teamCtx(team_ctx), _chanCtx(chan_ctx),
            _threadCtx(thread_ctx)
        {
        }

        void dispatch(const myteams::ResponseParser &parser)
        {
            int code = parser.getCode();
            const std::vector<std::string> &args = parser.getArgs();

            if (handleAuthEvents(code, args))
                return;
            if (handleErrorEvents(code))
                return;
            if (handleUseEvent(code, args))
                return;
            if (handleSubscriptionEvents(code, args))
                return;
            if (handleCreateEvents(code, args))
                return;
            handleQueryEvents(code, args);
        }

    private:
        const std::string &_lastCommand;
        int _lastArgCount;
        const std::vector<std::string> &_lastArgs;
        std::string &_selfUuid;
        std::string &_teamCtx;
        std::string &_chanCtx;
        std::string &_threadCtx;

        bool handleAuthEvents(int code, const std::vector<std::string> &args)
        {
            if ((code == 7) && (args.size() >= 2)) {
                _selfUuid = args[0];
                client_event_logged_in(args[0].c_str(), args[1].c_str());
                return true;
            }
            if ((code == 221) && (args.size() >= 2)) {
                client_event_logged_out(args[0].c_str(), args[1].c_str());
                return true;
            }
            return false;
        }

        bool handleErrorEvents(int code)
        {
            if ((code == 666) && (_lastCommand != "/login"))
                return client_error_unauthorized(), true;
            if ((code == 500) && (_lastCommand == "/create"))
                return client_error_already_exist(), true;
            if (code != 404)
                return false;
            if (_lastCommand == "/subscribe" || _lastCommand == "/unsubscribe"
                || _lastCommand == "/subscribed")
                return client_error_unknown_team(_lastArgs.empty() ? "" :
                    _lastArgs[0].c_str()), true;
            if (_lastCommand == "/user")
                return client_error_unknown_user(_lastArgs.empty() ? "" :
                    _lastArgs[0].c_str()), true;
            if (!_threadCtx.empty())
                return client_error_unknown_thread(_threadCtx.c_str()), true;
            if (!_chanCtx.empty())
                return client_error_unknown_channel(_chanCtx.c_str()), true;
            return false;
        }

        bool handleUseEvent(int code, const std::vector<std::string> &args)
        {
            if ((code != 394) || (_lastCommand != "/use"))
                return false;
            if (_lastArgCount == 1) {
                _teamCtx = args.empty() ? "" : args[0];
                _chanCtx.clear();
                _threadCtx.clear();
            }
            if ((_lastArgCount >= 2) && (_lastArgs.size() >= 2)) {
                _chanCtx = _lastArgs[1];
                _threadCtx.clear();
            }
            if ((_lastArgCount >= 3) && (_lastArgs.size() >= 3))
                _threadCtx = _lastArgs[2];
            return true;
        }

        bool handleSubscriptionEvents(int code,
            const std::vector<std::string> &args)
        {
            if ((code == 300) && (args.size() >= 2)) {
                if (_lastCommand == "/subscribe")
                    client_print_subscribed(args[1].c_str(), args[0].c_str());
                if (_lastCommand == "/unsubscribe")
                    client_print_unsubscribed(args[1].c_str(), args[0].c_str());
                return true;
            }
            if ((code == 69) && (args.size() >= 2) && (_lastCommand != "/send")
                && (_lastCommand != "/messages"))
                return client_event_private_message_received(args[0].c_str(),
                    args[1].c_str()), true;
            return false;
        }

        bool handleCreateTwoArgs(const std::vector<std::string> &args)
        {
            if (_teamCtx.empty())
                return client_print_team_created(args[0].c_str(), args[1].c_str(),
                    args[2].c_str()), client_event_team_created(args[0].c_str(),
                    args[1].c_str(), args[2].c_str()), true;
            if (_chanCtx.empty())
                return client_print_channel_created(args[0].c_str(),
                    args[1].c_str(), args[2].c_str()),
                    client_event_channel_created(args[0].c_str(), args[1].c_str(),
                    args[2].c_str()), true;
            return client_print_thread_created(args[0].c_str(), _selfUuid.c_str(),
                time(NULL), args[1].c_str(), args[2].c_str()),
                client_event_thread_created(args[0].c_str(), _selfUuid.c_str(),
                time(NULL), args[1].c_str(), args[2].c_str()), true;
        }

        bool handleCreateEvents(int code, const std::vector<std::string> &args)
        {
            if ((_lastCommand != "/create") || (code != 777))
                return false;
            if ((_lastArgCount == 2) && (args.size() >= 3))
                return handleCreateTwoArgs(args);
            if ((_lastArgCount == 1) && (args.size() >= 2))
                return client_print_reply_created(_threadCtx.c_str(),
                    _selfUuid.c_str(), time(NULL), args[1].c_str()),
                    client_event_thread_reply_received(_teamCtx.c_str(),
                    _threadCtx.c_str(), _selfUuid.c_str(), args[1].c_str()), true;
            return false;
        }

        bool handleUserEvents(const std::vector<std::string> &args)
        {
            if (_lastCommand == "/user")
                return client_print_user(args[0].c_str(), args[1].c_str(),
                    ParserUtils::safeToInt(args[2], 0)), true;
            if ((_lastCommand == "/users") || ((_lastCommand == "/subscribed")
                && (_lastArgCount == 1)))
                return client_print_users(args[0].c_str(), args[1].c_str(),
                    ParserUtils::safeToInt(args[2], 0)), true;
            if ((_lastCommand == "/subscribed") && (_lastArgCount == 0))
                return client_print_teams(args[0].c_str(), args[1].c_str(),
                    args[2].c_str()), true;
            if (_lastCommand == "/messages")
                return client_private_message_print_messages(args[0].c_str(),
                    static_cast<time_t>(ParserUtils::safeToInt(args[1],
                    static_cast<int>(time(NULL)))), args[2].c_str()), true;
            return false;
        }

        bool handleListEvent(const std::vector<std::string> &args)
        {
            if (args.size() >= 5)
                return client_channel_print_threads(args[0].c_str(),
                    args[1].c_str(), static_cast<time_t>(ParserUtils::safeToInt(
                    args[2], static_cast<int>(time(NULL)))), args[3].c_str(),
                    args[4].c_str()), true;
            if (args.size() >= 4)
                return client_thread_print_replies(args[0].c_str(),
                    args[1].c_str(), static_cast<time_t>(ParserUtils::safeToInt(
                    args[2], static_cast<int>(time(NULL)))), args[3].c_str()), true;
            if (_teamCtx.empty())
                return client_print_teams(args[0].c_str(), args[1].c_str(),
                    args[2].c_str()), true;
            return client_team_print_channels(args[0].c_str(), args[1].c_str(),
                args[2].c_str()), true;
        }

        bool handleInfoEvent(const std::vector<std::string> &args)
        {
            if (args.size() >= 5)
                return client_print_thread(args[0].c_str(), args[1].c_str(),
                    static_cast<time_t>(ParserUtils::safeToInt(args[2],
                    static_cast<int>(time(NULL)))), args[3].c_str(),
                    args[4].c_str()), true;
            if (ParserUtils::looksNumeric(args[2]))
                return client_print_user(args[0].c_str(), args[1].c_str(),
                    ParserUtils::safeToInt(args[2], 0)), true;
            if (_chanCtx.empty())
                return client_print_team(args[0].c_str(), args[1].c_str(),
                    args[2].c_str()), true;
            return client_print_channel(args[0].c_str(), args[1].c_str(),
                args[2].c_str()), true;
        }

        bool handleQueryEvents(int code, const std::vector<std::string> &args)
        {
            if (((code != 1) && (code != 42)) || (args.size() < 3))
                return false;
            if (handleUserEvents(args))
                return true;
            if (_lastCommand == "/list")
                return handleListEvent(args);
            if (_lastCommand == "/info")
                return handleInfoEvent(args);
            return false;
        }
};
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
        if (!SocketReader::hasServerEvent(fd))
            return;
        if (!SocketReader::appendSocketData(_socket, _recvBuffer)) {
            std::cout << "\n[myTeams] Server disconnected." << std::endl;
            _running = false;
            return;
        }
        processReceivedData();
    }

    void Client::processReceivedData()
    {
        size_t pos = 0;
        std::string line;
        ResponseParser parser;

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
                    static_cast<time_t>(safe_to_int(args[1],
                    static_cast<int>(time(NULL)))), args[2].c_str());
                return;
            }
            if (_lastCommand == "/list") {
                if (args.size() >= 5) {
                    client_channel_print_threads(args[0].c_str(),
                        args[1].c_str(), static_cast<time_t>(safe_to_int(
                        args[2], static_cast<int>(time(NULL)))),
                        args[3].c_str(), args[4].c_str());
                    return;
                }
                if (args.size() >= 4) {
                    client_thread_print_replies(args[0].c_str(),
                        args[1].c_str(), static_cast<time_t>(safe_to_int(
                        args[2], static_cast<int>(time(NULL)))),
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
                        static_cast<time_t>(safe_to_int(args[2],
                        static_cast<int>(time(NULL)))), args[3].c_str(),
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
            _lastArgs = ParserUtils::extractQuotedArgs(input);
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
