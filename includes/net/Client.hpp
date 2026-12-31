#ifndef NET_CLIENT_HPP
#define NET_CLIENT_HPP

#include <string>
#include <vector>

#include "../Config.hpp"
#include "../Interface.hpp"

class Client
{
public:
    Client(const ClientConnection &conn, const std::vector<serverConfig> &configs);
    ~Client();

    void    onReadable();
    void    onWritable();

    short   events() const;
    bool    isClosing() const;
    void    markClosing();

private:
    enum State
    {
        READING,
        WRITING,
        CLOSING
    };

    Client(const Client &);
    Client &operator=(const Client &);

    void    processRequest();
    void    respond(const std::string &raw);
    void    respondError(int code);

    ClientConnection                _conn;
    const std::vector<serverConfig> &_configs;
    State                           _state;
    std::string                     _inBuf;
    std::string                     _outBuf;
    size_t                          _outOffset;
};

#endif
