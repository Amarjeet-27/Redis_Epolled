#include "client_handler.h"
#include "datastore.h"
#include "command_parser.h"
#include "resp_parser.h"

#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <cstring>

static DataStore datastore;

ClientHandler::ClientHandler(int client_fd)
    : client_fd_(client_fd) {}

void ClientHandler::operator()()
{
    std::cout << "Client handler started (fd=" << client_fd_ << ")\n";

    char buffer[1024];
    RespParser resp_parser;

    while (true)
    {
        memset(buffer, 0, sizeof(buffer));

        ssize_t bytes = recv(client_fd_, buffer, sizeof(buffer), 0);

        if (bytes == 0)
        {
            std::cout << "Client disconnected (fd=" << client_fd_ << ")\n";
            break;
        }
        else if (bytes < 0)
        {
            perror("recv");
            break;
        }
        auto res = resp_parser.feed(buffer, bytes); // get complete commands
        // if no complete command yet, continue reading
        if (res.type == RespResultType::Incomplete)
            continue;
        if (res.type == RespResultType::Error)
        {
            std::string err = "-ERR Protocol error: invalid RESP format\r\n";
            send(client_fd_, err.c_str(), err.size(), 0);
            continue;
        }
        auto &tokens = res.command;
        if (tokens.empty())
            continue;
        std::string c = tokens[0];
        for (auto &ch : c)
            ch = toupper(ch);

        std::string response;

        if (c == "SET" &&
            (tokens.size() == 3 || tokens.size() == 5))
        {

            int ttl = -1;

            if (tokens.size() == 5)
            {
                if (tokens[3] != "EX")
                {
                    response = "-ERR syntax error\r\n";
                }
                ttl = std::stoi(tokens[4]);
            }
            if (response.empty())
            {
                datastore.set(tokens[1], tokens[2], ttl);
                response = "+OK\r\n";
            }
        }

        else if (c == "GET" && tokens.size() == 2)
        {
            std::string value;
            if (datastore.get(tokens[1], value))
            {
                response = "$" + std::to_string(value.size()) + "\r\n" + value + "\r\n";
            }
            else
            {
                response = "$-1\r\n";
            }
        }
        else if (c == "DEL" && tokens.size() == 2)
        {
            bool deleted = datastore.del(tokens[1]);
            response = deleted ? ":1\r\n" : ":0\r\n";
        }
        else if (c == "TTL" && tokens.size() == 2)
        {
            int ttl = datastore.ttl(tokens[1]);
            response = ":" + std::to_string(ttl) + "\r\n";
        }
        else if (c == "PERSIST" && tokens.size() == 2)
        {
            bool removed = datastore.persist(tokens[1]);
            response = removed ? ":1\r\n" : ":0\r\n";
        }
        else
        {
            response = "-ERR Unknown command\r\n";
        }
        send(client_fd_, response.c_str(), response.size(), 0);
    }
    close(client_fd_);
    std::cout << "Client handler terminated (fd=" << client_fd_ << ")\n";
}
