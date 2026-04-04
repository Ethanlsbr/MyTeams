#pragma once

#include <string>
#include <vector>
#include <ostream>
#include <iostream>

namespace myteams {
    class ResponseParser {
        public:
            ResponseParser();
            ~ResponseParser();
            
            void parse(const std:: string& buffer);
            int getCode() const;
            const std:: vector<std:: string>& getArgs() const;

        private:
            int _code;
            std:: vector<std:: string> _args;

            void extractCode(const std:: string& buffer);
            void extractArgs(const std:: string& buffer);
    };
}
