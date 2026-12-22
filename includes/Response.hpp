#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include <string>
#include <map>
#include "./Interface.hpp"
#include "./Config.hpp"
/*
HTTP/1.1 200 OK
Content-Type: text/html; charset=UTF-8
Date: Fri, 21 Jun 2024 14:18:33 GMT
Last-Modified: Thu, 17 Oct 2019 07:18:26 GMT
Content-Length: 1234

<!doctype html>
<!-- HTML content follows -->
*/
struct HttpResponse
{
    std::string version;
    int status_code;
    std::string response_msg;
    std::map<std::string, std::string> headers;
    std::string body;
};

HttpResponse *getHttpResponse(const HttpRequest &request, std::vector<serverConfig> serverConfigs, ClientConnection conn1);
std::string resp2String(HttpResponse *response);
#endif