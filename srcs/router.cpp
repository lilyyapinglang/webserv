#include "../includes/Interface.hpp"
#include "../includes/Config.hpp"
#include <vector>
#include <iostream>

/*
> GET / HTTP/1.1
> Host: example.com
> User-Agent: curl/8.18.0
> Accept: xx
>
*/

int check_matched_length(std::string loc_route, std::string search_path)
{
    const char *route = loc_route.c_str();
    const char *path = search_path.c_str();

    int matched_chars;
    while (*route || *path)
    {
        if (*route == *path)
        {
            route++;
            path++;
            matched_chars++;
        }
        else
            return -1;
    }
    return matched_chars;
}

serverConfig searchServer(std::vector<serverConfig> servers, std::string host_name, int port)
{
    for (std::vector<serverConfig>::const_iterator it = servers.begin();
         it != servers.end(); ++it)

    {
        if ((*it).host == host_name && (*it).port == port)
            return *it;
    }
    // if not found, take the 1st block
    return servers[0];
}

locationConfig searchLoc(HttpRequest req, std::vector<serverConfig> servers)
{
    std::string path = req.path;

    serverConfig server_found = searchServer(servers, req.headers["Host"], req.client_port);

    // iteraction through all location configs.
    std::vector<locationConfig> v = server_found.locations;
    int numofchar_matched;
    int max_char_matched;
    locationConfig matchedmaxLocation;
    for (auto it = v.begin(); it != v.end(); ++it)
    {
        std::cout << (*it).route << std::endl;
        numofchar_matched = check_matched_length((*it).route, path);
        if (max_char_matched > numofchar_matched)
        {
            max_char_matched = numofchar_matched;
            matchedmaxLocation = (*it);
        }
    }

    return matchedmaxLocation;
}

// list files in the directory

// redirect  ?

// limite on methods  405

//  cgi ??

// try to add enviernemtn variable to the os ...
cgiConfig construct_cgi_env(locationConfig cgi_loc, HttpRequest req)
{
    cgiConfig cgi;
    cgi.REQUEST_METHOD = req.method;
    cgi.SCRIPT_NAME = req.path;  // (no ?)
    cgi.QUERY_STRING = req.path; // after ?
    cgi.SERVER_PROTOCOL = req.version;
    cgi.HTTP_HOST = req.headers["Host"];

    // check script suffix
}
// Client → Web Server(HTTP)

/*
GET /cgi-bin/greet.cgi?name=Ada&lang=en HTTP/1.1
Host: example.com
User-Agent: curl/8.0
Accept: text/html

//Web Server → CGI Script (Environment)

REQUEST_METHOD=GET
SCRIPT_NAME=/cgi-bin/greet.cgi
QUERY_STRING=name=Ada&lang=en
SERVER_PROTOCOL=HTTP/1.1
HTTP_HOST=example.com


// CGI Script → Web Server (stdout)

Content-Type: text/html; charset=utf-8

<html><body><h1>Hello, Ada!</h1></body></html>

Web Server → Client (HTTP)

// HTTP/1.1 200 OK
Date: Wed, 16 Dec 2026 19:11:00 GMT
Server: Apache
Content-Type: text/html; charset=utf-8
Content-Length: 43

<html><body><h1>Hello, Ada!</h1></body></html>

*/
