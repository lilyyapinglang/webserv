#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <string>
#include <vector>
#include <map>
#include <set>

// enum HttpMethods
// {
//     GET,
//     POST,
//     DELETE,
//     PUT,
//     QUERY,
//     HEAD,
//     OPTIONS,
//     TRACE,
//     PATCH,
//     CONNECT,
//     UNKNOWN
// };

std::set<std::string> directives_allowed = {
    "root",
    "index",
    "autoindex",
    "client_max_body_size",
    "allow_methods",
    "upload_store",
    "cgi_pass",
    "redirect",
    "error_page",
    "listen",
    "server_name"};

struct locationConfig
{
    std::string route;
    std::string root;
    std::vector<std::string> index;
    bool autoindex;
    size_t client_max_body_size; // size_t vs it ?
    std::vector<std::string> allow_methods;
    std::string upload_store;                    // 指定上传文件的保存目录，通常配合 location /uploads 使用）
    std::map<std::string, std::string> cgi_pass; // （指定 /cgi-bin 或特定后缀文件的解释器路径）
    std::map<int, std::string> redirect;         // （将某个旧 URL 路径重定向到新路径，如 301）
    std::map<int, std::string> error_page;

    locationConfig() : autoindex(false), client_max_body_size(0) {}
};

struct serverConfig
{
    // int listen; // ip:port
    std::string host;
    int port;                             // uint16_t vs int?
    std::vector<std::string> server_name; // domain name
    std::string root;
    std::vector<std::string> index;
    size_t client_max_body_size; // size_t vs it ?
    std::map<int, std::string> error_page;
    std::vector<locationConfig> locations;
    bool autoindex = false;

    // provide a default constructor
    serverConfig() : host("0.0.0.0"), port(80), autoindex(false), client_max_body_size(1024 * 1024) {}
};

struct cgiConfig
{
    std::string REQUEST_METHOD;
    std::string SCRIPT_NAME;
    std::string QUERY_STRING;
    std::string SERVER_PROTOCOL;
    std::string HTTP_HOST;
    std::string CONTENT_TYPE;
    std::string CONTENT_LENGTH;
    std::string SCRIPT_FILENAME;
    std::string SERVER_NAME;
    std::string PATH_INFO;

    // others
};

void print_strings(const std::vector<std::string> &values);
void print_error_pages(const std::map<int, std::string> &pages);

void print_location_config(const locationConfig &location);
void print_server_configs(const std::vector<serverConfig> &servers);

#endif