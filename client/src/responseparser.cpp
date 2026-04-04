/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** ResponseParser.cpp
*/

#include "responseparser.hpp"

namespace myteams {
    ResponseParser::ResponseParser() : _code(-1) {
    }
    ResponseParser::~ResponseParser() {
    }
    void ResponseParser:: extractCode(const std:: string& buffer) {
        std:: string codeStr;
        if (buffer.length() < 3)
            return;
        codeStr = buffer.substr(0, 3);
        try {
            _code = std:: stoi(codeStr);
        } catch (...) {
            _code = -1;
        }
    }
    void ResponseParser::extractArgs(const std:: string& buffer) {
        bool inQuotes = false;
        std:: string currentArg;
        _args.clear();
        for (char c : buffer) {
            if (c == '"') {
                if (inQuotes)
                    _args.push_back(currentArg);
                currentArg.clear();
                inQuotes = !inQuotes;
            } else if (inQuotes) {
                currentArg += c;
            }
        }
    }
    void ResponseParser::parse(const std:: string& buffer) {
        extractCode(buffer);
        extractArgs(buffer);
        std:: cout << "[Parsed] Code: " << _code << " | Args: ";
        for (size_t i = 0; i < _args.size(); i++) {
            std:: cout << _args[i];
            if (i < _args.size() - 1)
                std:: cout << ", ";
        }
        std:: cout << std:: endl;
    }
    int ResponseParser:: getCode() const {
        return _code;
    }
    const std:: vector<std::string>& ResponseParser:: getArgs() const {
        return _args;
    }
}
