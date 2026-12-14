#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <string>
#include <vector>
#include <map>
#include <set>
enum HttpMethods
{
    GET,
    POST,
    DELETE,
    PUT
};

struct locationConfig
{
    std::string route;
    std::string root;
    bool autoindex;
    std::set<HttpMethods> allow_methods;
    std::string upload_store;
};

struct serverConfig
{
    // int listen;
    // std::vector<std::string> servername;
    // std::string root;
    // std::vector<std::string> index;
    // int client_max_body_size;
    // std::map<int, std::string> error_page;
    std::unordered_map<std::string, std::vector<std::string>> *data;
    std::vector<locationConfig> *locations;
};

#endif