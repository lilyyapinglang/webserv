#include "../includes/Handler.hpp"

struct HttpRequest
{
    std::string method;
    std::string path;
    std::string version;
    // std::map<std::string, std::string> headers;
    // std::string body;
    // int client_port;
    // int error_code;
};

std::string buildHttpResponse(const HttpRequest &request)
{

    return "";
}

int main()
{

}