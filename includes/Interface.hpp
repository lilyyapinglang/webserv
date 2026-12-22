#ifndef INTERFACE_HPP
#define INTERFACE_HPP

#include <string>
#include <map>

/*
> GET / HTTP/1.1
> Host: example.com
> User-Agent: curl/8.18.0
> Accept: xx
>
*/
struct HttpRequest
{
    std::string method;
    std::string raw_uri;
    std::string path;
    std::string query_string;
    std::map<std::string, std::string> query_params;
    std::string version;
    std::map<std::string, std::string> headers;
    std::string body;
    int client_port;
    int error_code;
};

/*
also need a HttpResponse struct but leave it simple for now
*/
struct ClientConnection
{
    int fd;
    std::string server_ip;
    int server_port;
    std::string client_ip;
    int client_port;
    std::string read_buffer;
};

std::string buildHttpResponse(const HttpRequest &request, const ClientConnection &conn);



#endif