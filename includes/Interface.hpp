#ifndef INTERFACE_HPP
#define INTERFACE_HPP

#include<string>
#include<map>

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
    std::string path;
    std::string version;
    // std::map<std::string, std::string> headers;
    // std::string body;
    // int client_port;
    // int error_code;
};

/*
also need a HttpResponse struct but leave it simple for now 
*/

std::string buildHttpResponse(const HttpRequest &request);

#endif