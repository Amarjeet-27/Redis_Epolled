#pragma once
#include <string>
#include "resp_parser.h"

class Connection
{

    int fd_;
    RespParser resp_parser_;
    std::string write_buffer_;

public:
    explicit Connection(int fd);

    int fd() const; // this constant does not modify any mutable members
    bool handleRead();
    bool handleWrite();
    bool hasPendingWrite() const;
};
