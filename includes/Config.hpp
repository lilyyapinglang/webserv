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

struct locationConfig
{
    // location specific directives
    std::string route;
    std::vector<std::string> allow_methods;
    std::string upload_store;                    // 指定上传文件的保存目录，通常配合 location /uploads 使用）
    std::map<std::string, std::string> cgi_pass; // （指定 /cgi-bin 或特定后缀文件的解释器路径）
    std::pair<int, std::string> redirect;        // （将某个旧 URL 路径重定向到新路径，如 301）
    // both, default in server , override in location
    std::string root;
    std::vector<std::string> index;
    int autoindex; // // -1 unset, 0 off, 1, on
    size_t client_max_body_size;
    bool has_client_max_body_size;
    std::map<int, std::string>
        error_pages;
    // a default constructor
    locationConfig() : redirect(0, ""), autoindex(-1), client_max_body_size(0), has_client_max_body_size(false) {}
};

struct serverConfig
{
    // server specific directives
    // int listen; // ip:port
    std::string host;
    int port;                              // uint16_t vs int?
    std::vector<std::string> server_names; // domain names
    std::vector<locationConfig> locations; // the list of routes inside this server
    // both, default in server , override in location
    std::string root;
    std::vector<std::string> index;
    int autoindex;               // -1 unset, 0 off, 1, on
    size_t client_max_body_size; // size_t vs it ?
    std::map<int, std::string> error_pages;

    // provide a default constructor
    serverConfig() : host("0.0.0.0"), port(80), autoindex(-1), client_max_body_size(1024 * 1024) {}
    const locationConfig *matchLocation(const std::string &uri) const;
};

// helper functions to print parse results, for testing purpose
void print_strings(const std::vector<std::string> &values);
void print_error_pages(const std::map<int, std::string> &pages);

void print_location_config(const locationConfig &location);
void print_server_configs(const std::vector<serverConfig> &servers);

std::vector<serverConfig> parseServerconfig(std::string config_file_path);

struct cgiConfig
{
    std::string REQUEST_METHOD; //GET / POST/DELETE
    std::string SCRIPT_NAME; // /cgi-bin/login.py
    std::string QUERY_STRING; // after? , user=alice&id=123
    std::string SERVER_PROTOCOL; //HTTP/1.1
    std::string HTTP_HOST;
    std::string CONTENT_TYPE; // 请求体的 MIME 类型 application/x-www-form-urlencoded
    std::string CONTENT_LENGTH; //请求体（Body）的字节长度（POST 必填）
    std::string SCRIPT_FILENAME; //CGI 脚本的绝对路径（PHP-CGI 等必需）/var/www/cgi-bin/login.py
    std::string SERVER_NAME;
    std::string PATH_INFO; ///extra/path
    // others HTTP_*
};

#endif