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

void Listener::fail(const std::string &step)
{
    const std::string msg = step + " " + _label + ": " + std::strerror(errno);

    if (_fd >= 0)
    {
        close(_fd);
        _fd = -1;
    }
    throw std::runtime_error(msg);
}

struct sockaddr_in Listener::resolve(const ListenAddress &addr)
{
    if (addr.port < 1 || addr.port > 65535)
        throw std::runtime_error("invalid port " + toString(addr.port)
                                 + " (expected 1-65535)");

    struct addrinfo hints = addrinfo();         // value-init: all fields zeroed
    hints.ai_family = AF_INET;                  // IPv4 only
    hints.ai_socktype = SOCK_STREAM;            // TCP
    hints.ai_flags = AI_PASSIVE | AI_NUMERICSERV; // NULL host => INADDR_ANY

    const std::string   service = toString(addr.port);
    const char          *node = addr.host.empty() ? NULL : addr.host.c_str();
    struct addrinfo     *res = NULL;

    const int rc = getaddrinfo(node, service.c_str(), &hints, &res);
    if (rc != 0)
        throw std::runtime_error("getaddrinfo " + makeLabel(addr) + ": " + gai_strerror(rc));

    const struct sockaddr_in out = *reinterpret_cast<struct sockaddr_in *>(res->ai_addr);
    freeaddrinfo(res);
    return out;
}

std::vector<Listener *> openListeners(const std::vector<ListenAddress> &addrs)
{
    if (addrs.empty())
        throw std::runtime_error("no listen address configured");

    std::vector<struct sockaddr_in> endpoints;
    std::vector<std::string>        labels;

    for (size_t i = 0; i < addrs.size(); ++i)
    {
        const struct sockaddr_in sa = Listener::resolve(addrs[i]);
        bool duplicate = false;

        for (size_t j = 0; j < endpoints.size(); ++j)
        {
            if (sameEndpoint(sa, endpoints[j]))
            {
                duplicate = true;
                break;
            }
            if (sa.sin_port == endpoints[j].sin_port
                && isWildcard(sa) != isWildcard(endpoints[j]))
                throw std::runtime_error("listen " + makeLabel(addrs[i]) + " conflicts with "
                                         + labels[j] + " (wildcard address on the same port)");
        }
        if (!duplicate)
        {
            endpoints.push_back(sa);
            labels.push_back(makeLabel(addrs[i]));
        }
    }
    std::vector<Listener *> listeners;
    listeners.reserve(endpoints.size());
    try
    {
        for (size_t i = 0; i < endpoints.size(); ++i)
            listeners.push_back(new Listener(labels[i], endpoints[i]));
    }
    catch (...)
    {
        closeListeners(listeners);
        throw;
    }
    return listeners;
}

void closeListeners(std::vector<Listener *> &listeners)
{
    for (size_t i = 0; i < listeners.size(); ++i)
        delete listeners[i];
    listeners.clear();
}

