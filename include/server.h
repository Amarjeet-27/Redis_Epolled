#ifndef SERVER_H
#define SERVER_H

class Server
{

    int port_;
    int server_fd_;
    void setupSocket();

public:
    explicit Server(int port);
    int listenFd() const;
    int acceptClient();
};
#endif // SERVER_H