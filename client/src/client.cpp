/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** client.cpp
*/

#include "client.hpp"
#include "responseparser.hpp"
#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <poll.h>
extern "C" {
    int client_event_logged_in(char const *user_uuid, const char *user_name);
    int client_event_logged_out(char const *user_uuid, const char *user_name);
}
namespace myteams {
    Client::Client(const std:: string& ip, int port) : _socket(-1), _running(false) {
        setupConnection(ip, port);
    }
    Client::~Client() {
        if (_socket != -1)
            close(_socket);
    }
    void Client::setupConnection(const std:: string& ip, int port) {
        struct sockaddr_in server_addr;
        _socket = socket(AF_INET, SOCK_STREAM, 0);
        if (_socket < 0)
            throw std:: runtime_error("Failed to create socket");
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        if (inet_pton(AF_INET, ip.c_str(), &server_addr.sin_addr) <= 0)
            throw std:: runtime_error("Invalid IP address");
        if (connect(_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
            throw std:: runtime_error("Connection failed");
        _running = true;
    }
    void Client::handleServerResponse(struct pollfd &fd) {
        char buffer[2048];
        ssize_t bytes = 0;
        ResponseParser parser;

        if (!(fd.revents & POLLIN) && !(fd.revents & POLLHUP))
            return;
        bytes = read(_socket, buffer, sizeof(buffer) - 1);
        if (bytes <= 0) {
            std:: cout << "\n[myTeams] Server disconnected." << std:: endl;
            _running = false;
            return;
        }
        buffer[bytes] = '\0';
        parser.parse(buffer);
        dispatchEvent(parser);
    }
    void Client::dispatchEvent(const ResponseParser &parser) {
        int code = parser.getCode();
        const std:: vector<std:: string>& args = parser.getArgs();
        if ((code == 7) && (args.size() >= 2))
            client_event_logged_in(args[0].c_str(), args[1].c_str());
        else if (code == 7)
            std:: cerr << "\n[!] WARNING: Ethan to do fix commands return" << std:: endl;
        if ((code == 2) && (args.size() >= 2))
            client_event_logged_out(args[0].c_str(), args[1].c_str());
    }
    void Client::handleUserInput(struct pollfd &fd) {
        std:: string input;
        if (!(fd.revents & POLLIN))
            return;
        if (!std:: getline(std::cin, input)) {
            _running = false;
            return;
        }
        if (input == "/quit") {
            _running = false;
            return;
        }
        if (!input.empty()) {
            input += "\n";
            write(_socket, input.c_str(), input.length());
        }
    }
    void Client::run() {
        struct pollfd fds[2];
        fds[0].fd = STDIN_FILENO;
        fds[0].events = POLLIN;
        fds[1].fd = _socket;
        fds[1].events = POLLIN;
        std:: cout << "[myTeams] Connected to the server. Ready." << std:: endl;
        while (_running) {
            if (poll(fds, 2, -1) < 0)
                break;
            handleServerResponse(fds[1]);
            handleUserInput(fds[0]);
        }
    }
}
