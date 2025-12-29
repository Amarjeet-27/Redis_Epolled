#pragma once
#include <unordered_map>

class Server;
class Connection;

class EventLoop
{
    int epollFd_;
    std::unordered_map<int, Connection *> conns_;
    Server &server_;

    void acceptClients();
    void onReadable(int fd);
    void onWritable(int fd);
    void closeConn(int fd);

public:
    explicit EventLoop(Server &server);
    void run();
};