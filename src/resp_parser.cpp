#include "resp_parser.h"
#include <cstdlib>

static bool parseInt(const std::string &s, int &out)
{
    if (s.empty())
        return false;
    for (char c : s)
    {
        if (!std::isdigit(c) && c != '-')
            return false;
    }
    try
    {
        out = std::stoi(s);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

bool RespParser::readLine(size_t &pos, std::string &line)
{
    auto end = buffer_.find("\r\n", pos);
    if (end == std::string::npos)
        return false;
    line = buffer_.substr(pos, end - pos);
    pos = end + 2;
    return true;
}

RespResult RespParser::tryParse()
{
    size_t pos = 0;

    // Expect array
    if (buffer_.empty())
        return {RespResultType::Incomplete, {}, ""};
    if (buffer_[0] != '*')
        return {RespResultType::Error, {}, "invalid RESP format"};
    std::string line;
    if (!readLine(pos, line))
        return {RespResultType::Incomplete, {}, ""};
    int n = 0;
    if (!parseInt(line.substr(1), n) || n < 0 || n > MAX_ARRAY_LEN)
        return {RespResultType::Error, {}, "invalid array length"};

    std::vector<std::string> out;
    out.reserve(n);

    for (int i = 0; i < n; ++i)
    {
        // Expect bulk string
        if (pos >= buffer_.size() || buffer_[pos] != '$')
            return {RespResultType::Error, {}, "expected bulk string"};

        if (!readLine(pos, line))
            return {RespResultType::Incomplete, {}, ""};
        int len = 0;
        if (!parseInt(line.substr(1), len) || len < 0 || len > MAX_BULK_LEN)
            return {RespResultType::Error, {}, "invalid bulk length"};

        if (pos + len + 2 > buffer_.size())
            return {RespResultType::Incomplete, {}, ""};
        std::string value = buffer_.substr(pos, len);
        pos += len;
        if (buffer_.substr(pos, 2) != "\r\n")
            return {RespResultType::Error, {}, "missing CRLF after bulk"};
        pos += 2;
        out.emplace_back(value);
    }

    buffer_.erase(0, pos);
    return {RespResultType::Ok, std::move(out), ""};
}

RespResult RespParser::feed(const char *data, size_t len)
{
    buffer_.append(data, len);
    return tryParse();
}
