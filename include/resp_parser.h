#ifndef RESP_PARSER_H
#define RESP_PARSER_H

#include <string>
#include <vector>
#include <optional>
enum class RespResultType
{
    Incomplete,
    Ok,
    Error
};

struct RespResult
{
    RespResultType type;
    std::vector<std::string> command;
    std::string error;
};

class RespParser
{
public:
    RespResult feed(const char *data, size_t len);
    static constexpr int MAX_ARRAY_LEN = 1024;
    static constexpr int MAX_BULK_LEN = 1 << 20; // 1MB

private:
    std::string buffer_;

    RespResult tryParse();
    bool readLine(size_t &pos, std::string &line);
};

#endif
