#include "connection.h"
#include "datastore.h"
#include <unistd.h>
#include <errno.h>
#include <cstring>
#include <cctype>
#include <sys/socket.h>
DataStore datastore; // global datastore instance

Connection::Connection(int fd)
    : fd_(fd) {}

int Connection::fd() const
{
    return fd_;
}

bool Connection::hasPendingWrite() const
{
    return !write_buffer_.empty();
}

bool Connection::handleRead()
{
    char buf[4096];

    while (true)
    {
        ssize_t n = recv(fd_, buf, sizeof(buf), 0);

        if (n > 0)
        {
            RespResult res = resp_parser_.feed(buf, n);

            if (res.type == RespResultType::Incomplete)
            {
                continue;
            }

            if (res.type == RespResultType::Error)
            {
                write_buffer_ = "-ERR Protocol error: " + res.error + "\r\n";
                return true;
            }

            auto &tokens = res.command;
            if (tokens.empty())
                continue;

            std::string cmd = tokens[0];
            for (char &c : cmd)
                c = std::toupper(c);

            std::string response;

            if (cmd == "SET" && (tokens.size() == 3 || tokens.size() == 5))
            {
                int ttl = -1;
                if (tokens.size() == 5)
                {
                    if (tokens[3] != "EX")
                        response = "-ERR syntax error\r\n";
                    else
                        ttl = std::stoi(tokens[4]);
                }

                if (response.empty())
                {
                    datastore.set(tokens[1], tokens[2], ttl);
                    response = "+OK\r\n";
                }
            }
            else if (cmd == "GET" && tokens.size() == 2)
            {
                std::string value;
                if (datastore.get(tokens[1], value))
                    response = "$" + std::to_string(value.size()) + "\r\n" + value + "\r\n";
                else
                    response = "$-1\r\n";
            }
            else if (cmd == "DEL" && tokens.size() == 2)
            {
                bool ok = datastore.del(tokens[1]);
                response = ":" + std::to_string(ok ? 1 : 0) + "\r\n";
            }
            else if (cmd == "TTL" && tokens.size() == 2)
            {
                int t = datastore.ttl(tokens[1]);
                response = ":" + std::to_string(t) + "\r\n";
            }
            else if (cmd == "PERSIST" && tokens.size() == 2)
            {
                bool ok = datastore.persist(tokens[1]);
                response = ":" + std::to_string(ok ? 1 : 0) + "\r\n";
            }
            else
            {
                response = "-ERR unknown command\r\n";
            }

            write_buffer_ += response;
        }
        else if (n == 0)
        {
            return false;
        }
        else
        {
            if (errno == EAGAIN || errno == EWOULDBLOCK)
                break;

            perror("recv");
            return false;
        }
    }

    return true;
}

bool Connection::handleWrite()
{
    while (!write_buffer_.empty())
    {
        ssize_t n = send(fd_, write_buffer_.data(),
                         write_buffer_.size(), 0);

        if (n > 0)
        {
            write_buffer_.erase(0, n);
        }
        else
        {
            if (errno == EAGAIN || errno == EWOULDBLOCK)
                break;

            perror("send");
            return false;
        }
    }

    return true;
}
