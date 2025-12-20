#ifndef SERVER_H
#define SERVER_H

class Server
{

    int port_;
    int server_fd_;
    void setupSocket();

public:
    explicit Server(int port);
    void start();
};
#endif // SERVER_H