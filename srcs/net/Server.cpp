#include "../../includes/net/Server.hpp"

#include <cerrno>
#include <csignal>
#include <cstring>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <fcntl.h>
#include <sys/socket.h>
#include <unistd.h>

namespace
{
    const int POLL_TIMEOUT_MS = 1000;

    volatile sig_atomic_t g_running = 1;

    std::string ipToString(const struct in_addr &addr)
    {
        const unsigned long ip = ntohl(addr.s_addr);
        std::ostringstream  oss;

        oss << ((ip >> 24) & 255) << '.' << ((ip >> 16) & 255) << '.'
            << ((ip >> 8) & 255) << '.' << (ip & 255);
        return oss.str();
    }
}

extern "C" void handleSigint(int)
{
    g_running = 0;
}

Server::FdInfo::FdInfo() : type(LISTEN), listener(NULL), client(NULL) {}

Server::FdInfo::FdInfo(Listener *l) : type(LISTEN), listener(l), client(NULL) {}

Server::FdInfo::FdInfo(Client *c) : type(CLIENT), listener(NULL), client(c) {}

Server::Server(const std::vector<ListenAddress> &addrs,
               const std::vector<serverConfig> &configs)
    : _listeners(openListeners(addrs)), _pfds(), _fds(), _configs(configs)
{
}

Server::~Server()
{
    for (std::map<int, FdInfo>::iterator it = _fds.begin(); it != _fds.end(); ++it)
        delete it->second.client;
    closeListeners(_listeners);
}

void Server::run()
{
    std::signal(SIGINT, handleSigint);
    std::signal(SIGPIPE, SIG_IGN);

    for (size_t i = 0; i < _listeners.size(); ++i)
    {
        watch(_listeners[i]->fd(), FdInfo(_listeners[i]));
        std::cout << "webserv: listening on " << _listeners[i]->label() << std::endl;
    }

    while (g_running)
    {
        const int ready = poll(&_pfds[0], _pfds.size(), POLL_TIMEOUT_MS);
        if (ready < 0)
        {
            if (errno == EINTR)
                continue;
            throw std::runtime_error(std::string("poll: ") + std::strerror(errno));
        }
        if (ready == 0)
            continue;

        const size_t count = _pfds.size();
        for (size_t i = 0; i < count; ++i)
            if (_pfds[i].revents != 0)
                handleEvent(_pfds[i].fd, _pfds[i].revents);

        updateFds();
    }
}

void Server::watch(int fd, const FdInfo &info)
{
    struct pollfd pfd = pollfd();
    pfd.fd = fd;
    pfd.events = POLLIN;

    _fds[fd] = info;
    try
    {
        _pfds.push_back(pfd);
    }
    catch (...)
    {
        _fds.erase(fd);
        throw;
    }
}

void Server::handleEvent(int fd, short revents)
{
    const FdInfo &info = _fds[fd];

    try
    {
        if (info.type == FdInfo::LISTEN)
        {
            if (revents & POLLIN)
                acceptClient(*info.listener);
        }
        else if (revents & (POLLERR | POLLNVAL))
            info.client->markClosing();
        else if (revents & POLLOUT)
            info.client->onWritable();
        else if (revents & POLLIN)
            info.client->onReadable();
        else
            info.client->markClosing();
    }
    catch (const std::exception &e)
    {
        std::cerr << "webserv: " << e.what() << std::endl;
        if (info.type == FdInfo::CLIENT)
            info.client->markClosing();
    }
}

void Server::acceptClient(const Listener &listener)
{
    struct sockaddr_in  peer = sockaddr_in();
    socklen_t           len = sizeof(peer);

    const int fd = accept(listener.fd(), reinterpret_cast<struct sockaddr *>(&peer), &len);
    if (fd < 0)
        return;

    Client *client = NULL;
    try
    {
        if (fcntl(fd, F_SETFL, O_NONBLOCK) < 0)
            throw std::runtime_error("fcntl(O_NONBLOCK) failed on a client");

        ClientConnection conn;
        conn.fd = fd;
        conn.server_ip = listener.address().host;
        conn.server_port = listener.address().port;
        conn.client_ip = ipToString(peer.sin_addr);
        conn.client_port = ntohs(peer.sin_port);

        client = new Client(conn, _configs);
        watch(fd, FdInfo(client));
    }
    catch (...)
    {
        if (client != NULL)
            delete client;
        else
            close(fd);
        throw;
    }
}

void Server::updateFds()
{
    size_t i = 0;

    while (i < _pfds.size())
    {
        const int       fd = _pfds[i].fd;
        const FdInfo    &info = _fds[fd];

        if (info.type == FdInfo::CLIENT)
        {
            if (info.client->isClosing())
            {
                delete info.client;
                _fds.erase(fd);
                _pfds.erase(_pfds.begin() + i);
                continue;
            }
            _pfds[i].events = info.client->events();
        }
        ++i;
    }
}
