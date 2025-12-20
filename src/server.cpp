#include "server.h"
#include "client_handler.h"

#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <thread>

Server::Server(int port) : port_(port), server_fd_(-1) {}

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

    if (listen(server_fd_, 3) < 0)
    {
        std::cerr << "Listen failed" << std::endl;
        exit(EXIT_FAILURE);
    }
}

void Server::start()
{
    setupSocket();
    std::cout << "Server started on port: " << port_ << std::endl;

    while (1)
    {
        sockaddr_in client_address;
        socklen_t client_addr_len = sizeof(client_address);
        int client_fd = accept(server_fd_, (struct sockaddr *)&client_address, &client_addr_len);
        if (client_fd < 0)
        {
            std::cerr << "Accept failed" << std::endl;
            continue;
        }
        std::cout << "New connection accepted (fd=" << client_fd << ")\n";

        std::thread([client_fd]()
                    {
                ClientHandler handler(client_fd);
                handler(); })
            .detach();
    }
}