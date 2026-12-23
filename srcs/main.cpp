#include <exception>
#include <iostream>
#include <vector>

#include "../includes/net/Server.hpp"

// set up server (parse config file) in main
// listening for client request
// parse chars into request
// handle request
// send back response
int main(int ac, char **av)
{
    (void)ac;
    (void)av;
    try
    {
        // TODO: replace with the addresses read from the config file
        std::vector<ListenAddress> addrs;
        addrs.push_back(ListenAddress("127.0.0.1", 8080));
        addrs.push_back(ListenAddress("127.0.0.1", 8081));

        Server server(addrs);
        server.run();
    }
    catch (const std::exception &e)
    {
        std::cerr << "webserv: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
