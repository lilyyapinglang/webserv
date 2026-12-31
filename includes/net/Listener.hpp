#ifndef LISTENER_HPP
#define LISTENER_HPP

#include <string>
#include <vector>
#include <netinet/in.h>

struct ListenAddress
{
    std::string host;
    int         port;

    ListenAddress();
    ListenAddress(const std::string &h, int p);
};

class Listener
{
public:
    Listener(const ListenAddress &address, const struct sockaddr_in &addr);
    ~Listener();

    int                 fd() const;
    const std::string   &label() const;
    const ListenAddress &address() const;

    static struct sockaddr_in   resolve(const ListenAddress &addr);

private:
    Listener(const Listener &);
    Listener &operator=(const Listener &);

    void    fail(const std::string &step);

    int             _fd;
    ListenAddress   _address;
    std::string     _label;
};

std::vector<Listener *> openListeners(const std::vector<ListenAddress> &addrs);
void                    closeListeners(std::vector<Listener *> &listeners);

#endif
