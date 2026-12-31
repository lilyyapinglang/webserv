#ifndef NET_SERVER_HPP
#define NET_SERVER_HPP

#include <map>
#include <vector>
#include <poll.h>

#include "Client.hpp"
#include "Listener.hpp"
#include "../Config.hpp"

class Server
{
public:
    Server(const std::vector<ListenAddress> &addrs,
           const std::vector<serverConfig> &configs);
    ~Server();

    void    run();

private:
    struct FdInfo
    {
        enum Type
        {
            LISTEN,
            CLIENT
        };

        Type        type;
        Listener    *listener;
        Client      *client;

        FdInfo();
        explicit FdInfo(Listener *l);
        explicit FdInfo(Client *c);
    };

    Server(const Server &);
    Server &operator=(const Server &);

    void    watch(int fd, const FdInfo &info);
    void    handleEvent(int fd, short revents);
    void    acceptClient(const Listener &listener);
    void    updateFds();

    std::vector<Listener *>     _listeners;
    std::vector<struct pollfd>  _pfds;
    std::map<int, FdInfo>       _fds;
    std::vector<serverConfig>   _configs;
};

#endif
