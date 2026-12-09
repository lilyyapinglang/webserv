#include "../includes/Handler.hpp"
#include <iostream>
#include <fstream>

/*
You need at least the GET, POST, and DELETE methods.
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

/*
get example asks for the resource at example.com/contact

GET /contact HTTP/1.1
Host: example.com
User-Agent: curl/8.6.0
Accept: *//*

*/

HttpResponse *buildHttpResponse(const HttpRequest &request)
{

    HttpResponse *resp;
    if(request.method == "GET")
    {
        //look for files 
        std::ifstream file(request.path);
        if(file.good())
        {
            resp->status_code=200;
            resp->response_msg = "OK";
            resp->version=request.version;
        }
        else
        {
            resp->status_code= 404;
            resp->response_msg="Not Found";
            resp->version=request.version;
        }
            
    }

    return resp;
}

int main()
{
    HttpRequest req1={"GET", "/index.html", "HTTP/1.1"};
    // HttpRequest req2 = {"POST", "/create", "HTTP/1.1"};
    // HttpRequest req3 ={"DELETE","/delete", "HTTP/1.1"};

}