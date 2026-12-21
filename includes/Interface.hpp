#ifndef INTERFACE_HPP
#define INTERFACE_HPP

#include <string>
#include <map>

struct ClientConnection
{
    int fd;
    std::string server_ip;
    int server_port;
    std::string client_ip;
    int client_port;
    std::string read_buffer;
};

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

std::string buildHttpResponse(const HttpRequest &request, const ClientConnection &conn);

ClientConnection createFakeConnection(
    const std::string &server_ip = "127.0.0.1",
    int server_port = 8080,
    const std::string &client_ip = "127.0.0.1",
    int client_port = 54321)
{
    ClientConnection conn;
    conn.fd = -1; // Dummy FD (not needed for routing/building logic)
    conn.server_ip = server_ip;
    conn.server_port = server_port;
    conn.client_ip = client_ip;
    conn.client_port = client_port;
    conn.read_buffer = "";
    return conn;
}

#endif