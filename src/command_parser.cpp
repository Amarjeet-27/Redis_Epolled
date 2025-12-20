#include "command_parser.h"
#include <sstream> // for std::istringstream

std::vector<std::string> CommandParser::parse(const std::string &input)
{
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream iss(input);
    while (iss >> token)
    {
        tokens.push_back(token);
    }
    return tokens;
}