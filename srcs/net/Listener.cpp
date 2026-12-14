#include "../../includes/net/Listener.hpp"

#include <cerrno>
#include <cstring>
#include <sstream>
#include <stdexcept>
#include <fcntl.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

namespace
{
    std::string toString(int n)
    {
        std::ostringstream oss;
        oss << n;
        return oss.str();
    }

    std::string makeLabel(const ListenAddress &addr)
    {
        return (addr.host.empty() ? "*" : addr.host) + ":" + toString(addr.port);
    }

    bool isWildcard(const struct sockaddr_in &a)
    {
        return a.sin_addr.s_addr == htonl(INADDR_ANY);
    }

    bool sameEndpoint(const struct sockaddr_in &a, const struct sockaddr_in &b)
    {
        return a.sin_addr.s_addr == b.sin_addr.s_addr && a.sin_port == b.sin_port;
    }
}


ListenAddress::ListenAddress() : host(), port(0) {}

ListenAddress::ListenAddress(const std::string &h, int p) : host(h), port(p) {}


Listener::Listener(const std::string &label, const struct sockaddr_in &addr)
    : _fd(-1), _label(label)
{
    _fd = socket(AF_INET, SOCK_STREAM, 0);
    if (_fd < 0)
        fail("socket");

    // Allows an immediate restart while the old port is still in TIME_WAIT
    int one = 1;
    if (setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one)) < 0)
        fail("setsockopt(SO_REUSEADDR)");

    // accept() must never block the single poll() loop.
    if (fcntl(_fd, F_SETFL, O_NONBLOCK) < 0)
        fail("fcntl(O_NONBLOCK)");

    if (bind(_fd, reinterpret_cast<const struct sockaddr *>(&addr), sizeof(addr)) < 0)
        fail("bind");

    if (listen(_fd, SOMAXCONN) < 0)
        fail("listen");
}

Listener::~Listener()
{
    if (_fd >= 0)
        close(_fd);
}

int Listener::fd() const
{
    return _fd;
}

const std::string &Listener::label() const
{
    return _label;
}

