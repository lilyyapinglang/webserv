#ifndef NET_SERVER_HPP
#define NET_SERVER_HPP

#include <map>
#include <string>
#include <vector>
#include <poll.h>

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
        bool        isListener;
        bool        closing;
        std::string out;

        FdInfo();
        explicit FdInfo(bool listener);
    };

    Server(const Server &);
    Server &operator=(const Server &);

    void    watch(int fd, bool isListener);
    void    handleEvent(int fd, short revents);
    void    acceptClient(int listenFd);
    void    readFrom(int fd, FdInfo &info);
    void    writeTo(int fd, FdInfo &info);
    void    updateFds();

    std::vector<Listener *>     _listeners;
    std::vector<struct pollfd>  _pfds;
    std::map<int, FdInfo>       _fds;
    std::vector<serverConfig>   _configs;
};

#endif
