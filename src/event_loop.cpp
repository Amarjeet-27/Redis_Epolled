#include "event_loop.h"
#include "server.h"
#include "connection.h"
#include "net_utils.h"
#include <iostream>
#include <sys/epoll.h>
#include <unistd.h>

constexpr int MAX_EVENTS = 60;

EventLoop::EventLoop(Server &server)
    : server_(server)
{
    epollFd_ = epoll_create1(0);
    if (epollFd_ == -1)
    {
        perror("epoll_create1");
        exit(EXIT_FAILURE);
    }
    epoll_event event;
    event.data.fd = server_.listenFd();
    event.events = EPOLLIN; // level-triggered for read
    if (epoll_ctl(epollFd_, EPOLL_CTL_ADD, server_.listenFd(), &event) == -1)
    {
        perror("epoll_ctl: listen socket");
        exit(EXIT_FAILURE);
    }
}

void EventLoop::run()
{
    epoll_event events[MAX_EVENTS];

    while (true)
    {
        int n = epoll_wait(epollFd_, events, MAX_EVENTS, -1); // number of clients who wants to talk to server.

        for (int i = 0; i < n; i++)
        {
            int fd = events[i].data.fd;
            if (fd == server_.listenFd()) // if
            {
                acceptClients();
            }
            else
            {
                if (events[i].events & EPOLLIN) // readable event
                {
                    onReadable(fd);
                }
                if (events[i].events & EPOLLOUT) // writable event
                {
                    onWritable(fd);
                }
            }
        }
    }
}

void EventLoop::acceptClients()
{
    while (true)
    {
        int client_fd = server_.acceptClient();

        if (client_fd == -1)
        {
            if (errno == EAGAIN || errno == EWOULDBLOCK)
                break;
            perror("accept");
            break;
        }
        std::cout << "Accepted client fd: " << client_fd << std::endl;
        makeNonBlocking(client_fd);

        epoll_event event;
        event.data.fd = client_fd;
        event.events = EPOLLIN; // level-triggered for read

        if (epoll_ctl(epollFd_, EPOLL_CTL_ADD, client_fd, &event) == -1)
        {
            perror("epoll_ctl: add client");
            close(client_fd);
            continue;
        }

        conns_[client_fd] = new Connection(client_fd);
    }
}

void EventLoop::onReadable(int fd)
{
    auto it = conns_.find(fd);
    if (it == conns_.end())
        return;

    Connection *conn = it->second;
    if (!conn->handleRead())
    {
        closeConn(fd);
        return;
    }

    if (conn->hasPendingWrite())
    {
        epoll_event event;
        event.data.fd = fd;
        event.events = EPOLLIN | EPOLLOUT; // Monitor both read and write

        if (epoll_ctl(epollFd_, EPOLL_CTL_MOD, fd, &event) == -1)
        {
            perror("epoll_ctl: mod client for write");
            closeConn(fd);
        }
    }
}

void EventLoop::onWritable(int fd)
{
    auto it = conns_.find(fd);
    if (it == conns_.end())
        return;

    Connection *conn = it->second;
    if (!conn->handleWrite())
    {
        closeConn(fd);
        return;
    }

    if (!conn->hasPendingWrite())
    {
        epoll_event event;
        event.data.fd = fd;
        event.events = EPOLLIN; // Back to monitoring only read

        if (epoll_ctl(epollFd_, EPOLL_CTL_MOD, fd, &event) == -1)
        {
            perror("epoll_ctl: mod client for read");
            closeConn(fd);
        }
    }
}

void EventLoop::closeConn(int fd)
{
    epoll_ctl(epollFd_, EPOLL_CTL_DEL, fd, nullptr);
    close(fd);
    auto it = conns_.find(fd);
    if (it != conns_.end())
    {
        delete it->second;
        conns_.erase(it);
    }
}