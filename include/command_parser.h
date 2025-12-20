#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H

#include <string>
#include <vector>

class CommandParser
{
public:
    static std::vector<std::string> parse(const std::string &input);
};

#endif // COMMAND_PARSER_H
