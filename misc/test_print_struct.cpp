#include <iostream>
#include <string>
#include <vector>
#include <map>

// Assuming a basic structure for locationConfig
struct locationConfig
{
    std::string path;
    // Add your other location fields here...
};

// 1. Overload << for locationConfig first
std::ostream &operator<<(std::ostream &os, const locationConfig &loc)
{
    os << "Location path: " << loc.path;
    // Print other locationConfig members here
    return os;
}

// 2. Overload << for serverConfig
std::ostream &operator<<(std::ostream &os, const serverConfig &cfg)
{
    os << "=== Server Config ===\n";
    os << "Host: " << cfg.host << "\n";
    os << "Port: " << cfg.port << "\n";
    os << "Root: " << cfg.root << "\n";
    os << "Client Max Body Size: " << cfg.client_max_body_size << "\n";
    os << "Autoindex: " << (cfg.autoindex ? "on" : "off") << "\n";

    // Print server_name vector
    os << "Server Names: ";
    for (size_t i = 0; i < cfg.server_name.size(); ++i)
    {
        os << cfg.server_name[i] << (i + 1 < cfg.server_name.size() ? ", " : "");
    }
    os << "\n";

    // Print index vector
    os << "Index: ";
    for (size_t i = 0; i < cfg.index.size(); ++i)
    {
        os << cfg.index[i] << (i + 1 < cfg.index.size() ? ", " : "");
    }
    os << "\n";

    // Print error_page map
    os << "Error Pages:\n";
    for (std::map<int, std::string>::const_iterator it = cfg.error_page.begin(); it != cfg.error_page.end(); ++it)
    {
        os << "  " << it->first << " -> " << it->second << "\n";
    }

    // Print locations vector
    os << "Locations (" << cfg.locations.size() << "):\n";
    for (size_t i = 0; i < cfg.locations.size(); ++i)
    {
        os << "  [" << i << "] " << cfg.locations[i] << "\n";
    }

    return os;
}

int main()
{
    serverConfig config;
    config.server_name.push_back("example.com");
    config.error_page[404] = "/404.html";

    std::cout << config << std::endl;
    return 0;
}
