#include "../../includes/net/Server.hpp"
#include "../../includes/Response.hpp"

#include <cerrno>
#include <csignal>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <fcntl.h>
#include <sys/socket.h>
#include <unistd.h>

namespace
{
    const int POLL_TIMEOUT_MS = 1000;
    const size_t BUFFER_SIZE = 16384;

    volatile sig_atomic_t g_running = 1;
}

extern "C" void handleSigint(int)
{
    g_running = 0;
}

Server::FdInfo::FdInfo() : isListener(false), closing(false), out() {}

Server::FdInfo::FdInfo(bool listener) : isListener(listener), closing(false), out() {}

Server::Server(const std::vector<ListenAddress> &addrs,
               const std::vector<serverConfig> &configs)
    : _listeners(openListeners(addrs)), _pfds(), _fds(), _configs(configs)
{
}

Server::~Server()
{
    for (std::map<int, FdInfo>::iterator it = _fds.begin(); it != _fds.end(); ++it)
        if (!it->second.isListener)
            close(it->first);
    closeListeners(_listeners);
}

void Server::run()
{
    std::signal(SIGINT, handleSigint);
    std::signal(SIGPIPE, SIG_IGN);

    for (size_t i = 0; i < _listeners.size(); ++i)
    {
        watch(_listeners[i]->fd(), true);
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

void Server::watch(int fd, bool isListener)
{
    struct pollfd pfd = pollfd();
    pfd.fd = fd;
    pfd.events = POLLIN;

    _fds[fd] = FdInfo(isListener);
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
    FdInfo &info = _fds[fd];

    try
    {
        if (info.isListener)
        {
            if (revents & POLLIN)
                acceptClient(fd);
        }
        else if (revents & (POLLERR | POLLNVAL))
            info.closing = true;
        else if (revents & POLLOUT)
            writeTo(fd, info);
        else if (revents & POLLIN)
            readFrom(fd, info);
        else
            info.closing = true;
    }
    catch (const std::exception &e)
    {
        std::cerr << "webserv: " << e.what() << std::endl;
        if (!info.isListener)
            info.closing = true;
    }
}

void Server::acceptClient(int listenFd)
{
    const int client = accept(listenFd, NULL, NULL);
    if (client < 0)
        return;

    if (fcntl(client, F_SETFL, O_NONBLOCK) < 0)
    {
        close(client);
        return;
    }
    try
    {
        watch(client, false);
    }
    catch (...)
    {
        close(client);
        throw;
    }
}

void Server::readFrom(int fd, FdInfo &info)
{
    char buffer[BUFFER_SIZE];
    const ssize_t n = recv(fd, buffer, sizeof(buffer), 0);

    if (n <= 0)
        info.closing = true;
    else
    {
        // TEMP (test): ignore the bytes, answer a fixed request
        // HttpRequest req; // what the parser WILL produce (step 5)
        // req.method = "GET";
        // req.raw_uri = "/index.html";
        // req.path = "/index.html";
        // req.version = "HTTP/1.1";
        // req.headers["Host"] = "localhost";
        // req.error_code = 0;

        // test for autoindex
        HttpRequest req;
        req.method = "GET";
        req.raw_uri = "/uploads";
        req.path = "/uploads";
        req.version = "HTTP/1.1";
        req.headers["Host"] = "localhost";
        req.error_code = 0;

        ClientConnection conn; // what the Client WILL fill (step 4)
        conn.fd = fd;
        conn.server_ip = "127.0.0.1";
        conn.server_port = 8080;
        conn.client_port = 0;

        HttpResponse *resp = getHttpResponse(req, _configs, conn);
        info.out += resp2String(resp);
        delete resp;
    }
}

void Server::writeTo(int fd, FdInfo &info)
{
    const ssize_t n = send(fd, info.out.data(), info.out.size(), 0);

    if (n <= 0)
        info.closing = true;
    else
        info.out.erase(0, n);
}

void Server::updateFds()
{
    size_t i = 0;

    while (i < _pfds.size())
    {
        const int fd = _pfds[i].fd;
        const FdInfo &info = _fds[fd];

        if (info.closing)
        {
            close(fd);
            _fds.erase(fd);
            _pfds.erase(_pfds.begin() + i);
            continue;
        }
        _pfds[i].events = info.out.empty() ? POLLIN : POLLOUT;
        ++i;
    }
}
