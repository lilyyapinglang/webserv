#include "../includes/Handler.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

/*
You need at least the GET, POST, and DELETE methods.
*/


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

HttpResponse *getHttpResponse(const HttpRequest &request)
{

    HttpResponse *resp = new HttpResponse();
    if(request.method == "GET")
    {
        //look for files 
        std::map<std::string, std::string>::const_iterator it = request.headers.find("host");
        std::string host = (it != request.headers.end()) ? it->second : "";
        std::string file_path = host + request.path;

        std::ifstream file(file_path);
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

/*
HTTP/1.1 200 OK
Content-Type: text/html; charset=UTF-8
Date: Fri, 21 Jun 2024 14:18:33 GMT
Last-Modified: Thu, 17 Oct 2019 07:18:26 GMT
Content-Length: 1234

<!doctype html>
<!-- HTML content follows -->
*/
std::string resp2String(HttpResponse *resp)
{
    std::string res="";
    std::ostringstream oss;
    oss << resp->status_code;
    res= resp->version + " " + oss.str() + " " + resp->response_msg + "\r\n";

    return res;
}

int main()
{
    HttpResponse *resp_p;
    std::string resp_str;
    HttpRequest req1={"GET", "/index.html", "HTTP/1.1"};
    req1.headers["host"]="../www";
    // HttpRequest req2 = {"POST", "/create", "HTTP/1.1"};
    // HttpRequest req3 ={"DELETE","/delete", "HTTP/1.1"};
    resp_p= getHttpResponse(req1);
    resp_str=resp2String(resp_p);
    std::cout <<resp_str << std::endl;
    delete(resp_p);
    return 0;
}