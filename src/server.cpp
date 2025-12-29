#include "server.h"
#include "net_utils.h"

#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <thread>

Server::Server(int port) : port_(port), server_fd_(-1)
{
    setupSocket();
}

void Server::setupSocket()
{
    server_fd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd_ == -1)
    {
        std::cerr << "Failed to create socket" << std::endl;
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    if (setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
    {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    sockaddr_in address;
    std::memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port_);

    if (bind(server_fd_, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        std::cerr << "Bind failed" << std::endl;
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd_, SOMAXCONN) < 0)
    {
        std::cerr << "Listen failed" << std::endl;
        exit(EXIT_FAILURE);
    }

    std::cout << "Server listening on port " << port_ << std::endl;

    int val = makeNonBlocking(server_fd_);
    if (val == -1)
    {
        std::cerr << "Failed to set non-blocking mode" << std::endl;
        exit(EXIT_FAILURE);
    }
}

int Server::listenFd() const
{
    return server_fd_;
}

int Server::acceptClient()
{
    sockaddr_in client_address;
    socklen_t client_addr_len = sizeof(client_address);
    int client_fd = accept(server_fd_, (struct sockaddr *)&client_address, &client_addr_len);
    // std::cout << "Accepted client fd: " << client_fd << std::endl;
    return client_fd;
}
