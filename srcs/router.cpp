#include "../includes/Interface.hpp"
#include "../includes/Config.hpp"
#include "../includes/Router.hpp"
#include <vector>
#include <iostream>

/*
> GET / HTTP/1.1
> Host: example.com
> User-Agent: curl/8.18.0
> Accept: xx
>
*/
// / vs /upload vs /upload/img.  req.path =  /upload/cat.png, /hss /up
int check_matched_length(const std::string &loc_route, const std::string &search_path)
{
    const char *route = loc_route.c_str();
    const char *path = search_path.c_str();

    int matched_chars = 0;
    while (*route && *path)
    {
        // advance until route is finished or path is finished or in the middle they are different
        if (*route == *path)
        {
            route++;
            path++;
            matched_chars++;
        }
        else
            return -1;
    }

    // if route is not finished, but path is finished ,like route =/upload  path = /up
    if (*route != '\0')
        return -1;
    // OK here route is finished but path is not finished, there are several possibilities
    // route can be finished with / or just normal chars ?
    // like route=/upload/ path =/upload/cat.png"
    else if (!loc_route.empty() && loc_route[loc_route.size() - 1] == '/')
        return matched_chars;
    // like route = /upload path=/upload
    else if (*path == '\0')
        return matched_chars;
    // like route = /upload, path = /upload/cat.png
    else if (*path == '/')
        return matched_chars;
    else
        return -1;
}

//  extracts hostname without ":port" and converts to lowercase

std::string extractHostname(const HttpRequest &request)
{
    // check if there is Host header in the request
    std::map<std::string, std::string>::const_iterator it = request.headers.find("Host");
    if (it == request.headers.end())
        return "";

    std::string hostHeader = it->second;
    for (size_t i = 0; i < hostHeader.size(); i++)
        std::tolower(static_cast<unsigned char>(hostHeader[i]));
    size_t colonPos = hostHeader.find(':');
    if (colonPos != std::string::npos)
        return hostHeader.substr(0, colonPos);
    return hostHeader;
}

const serverConfig &searchServer(const HttpRequest &request, const std::vector<serverConfig> &serverConfigs, const ClientConnection &conn1)
{
    // look at the port and ip address of the request
    // match the listen directive of each server
    // no listen directive?
    // a block containing no listen directive will use the default value of 0.0.0.0 : 80.
    // A block that is missing a port, and has an IP address of 111.111.111.111 will become 111.111.111.111:80.
    // When there is no IP address, a block with port 8888 will acquire the default IP address to append to create 0.0.0.0:8888.
    std::vector<const serverConfig *> candidates;
    if (serverConfigs.empty())
        throw std::runtime_error("serverConfigs is empty...");
    std::string target_host = extractHostname(request);
    for (std::vector<serverConfig>::const_iterator it = serverConfigs.begin(); it != serverConfigs.end(); ++it)
    {
        // check if listen directive exist
        // Filter by exact IP:Port first
        if ((*it).host == conn1.server_ip && (*it).port == conn1.server_port)
            candidates.push_back(&(*it));
    }

    // if no exact ip match, fall back to wildcard 0.0.0.0 on the same port
    if (candidates.empty())
    {
        for (size_t i = 0; i < serverConfigs.size(); ++i)
        {
            if (serverConfigs[i].host == "0.0.0.0" && serverConfigs[i].port == conn1.server_port)
            {
                candidates.push_back(&serverConfigs[i]);
            }
        }
    }
    // Safety fallback if config had no matching port at all
    if (candidates.empty())
        return serverConfigs[0];

    // try to match server_name among candaites :
    for (size_t i = 0; i < candidates.size(); ++i)
    {
        // Assuming server_name is std::vector<std::string>
        for (size_t j = 0; j < candidates[i]->server_names.size(); ++j)
        {
            if (candidates[i]->server_names[j] == target_host)
            {
                return *candidates[i];
            }
        }
    }
    // fallback to the default_server or serverconfig[0]
    // Fallback to default_server (or first matching candidate)
    return *candidates[0];
}

locationConfig searchLoc(const HttpRequest &req, const serverConfig &server_matched)
{
    std::string path = req.path;
    std::cout << "req.path is " << req.path << std::endl;

    // iteraction through all location configs.
    const std::vector<locationConfig> &v = server_matched.locations;
    int numofchar_matched;
    int max_char_matched = 0;
    locationConfig matchedmaxLocation;
    std::cout << "loop throu all locations..." << std::endl;
    for (std::vector<locationConfig>::const_iterator it = v.begin(); it != v.end(); ++it)
    {
        std::cout << (*it).route << std::endl;
        numofchar_matched = check_matched_length((*it).route, path);
        if (numofchar_matched > max_char_matched)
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
// cgiConfig construct_cgi_env(locationConfig cgi_loc, HttpRequest req)
// {
//     cgiConfig cgi;
//     cgi.REQUEST_METHOD = req.method;
//     cgi.SCRIPT_NAME = req.path;  // (no ?)
//     cgi.QUERY_STRING = req.path; // after ?
//     cgi.SERVER_PROTOCOL = req.version;
//     cgi.HTTP_HOST = req.headers["Host"];

//     // check script suffix
// }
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
