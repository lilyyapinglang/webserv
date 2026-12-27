#include <exception>
#include <iostream>
#include <vector>

#include "../includes/net/Server.hpp"
#include "../includes/Config.hpp"

<<<<<<< HEAD
// set up server (parse config file) in main
// listening for client request
// parse chars into request
// handle request
// send back response
=======
>>>>>>> refs/remotes/origin/test/integration
int main(int ac, char **av)
{
    const char *path = (ac > 1) ? av[1] : "config/default.config";

    try
    {
        std::vector<serverConfig> configs = parseServerconfig(path);

        std::vector<ListenAddress> addrs;
        for (size_t i = 0; i < configs.size(); ++i)
            addrs.push_back(ListenAddress(configs[i].host, configs[i].port));

        Server server(addrs, configs);
        server.run();
    }
    catch (const std::exception &e)
    {
        std::cerr << "webserv: " << e.what() << std::endl;
        return 1;
    }
    catch (...)
    {
        std::cerr << "webserv: invalid config file" << std::endl;
        return 1;
    }
    return 0;
}
