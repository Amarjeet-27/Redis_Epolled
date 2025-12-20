#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H

class ClientHandler
{
    int client_fd_;

public:
    explicit ClientHandler(int client_fd);
    void operator()();
};

#endif // CLIENT_HANDLER_H
