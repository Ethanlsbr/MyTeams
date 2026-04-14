#pragma once

#include <string>
#include <vector>
#include <poll.h>
#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdexcept>
#include <string>

namespace myteams {
    class ResponseParser;
    class Client {
        public:
            Client(const std:: string& ip, int port);
            ~Client();

            void run();

        private:
            int _socket;
            bool _running;
            std::string _lastCommand;
            int _lastArgCount;
            std::string _recvBuffer;
            std::vector<std::string> _lastArgs;
            std::string _selfUuid;
            std::string _teamCtx;
            std::string _chanCtx;
            std::string _threadCtx;

            void setupConnection(const std:: string& ip, int port);
            void processReceivedData();
            void handleServerResponse(struct pollfd &fd);
            void handleUserInput(struct pollfd &fd);
            void dispatchEvent(const ResponseParser &parser);
    };
}
