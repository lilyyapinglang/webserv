#ifndef CONFIG_HPP
#define CONFIG_HPP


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
    enum HttpMethods allow_methods[];
    std::string upload_store;
};

struct serverConfig
{
    int listen;
    std::vector<std::string> servername;
    std::string root;
    std::vector<std::string> index;
    int client_max_body_size;
    std::map<int, std::string page> error_page;
    std::vector<locationConfig> *locations;444
};

#endif