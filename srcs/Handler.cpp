#include "../includes/Handler.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

std::map<std::string, std::string> file_ext2mime =
    {
        {".html", "text/html"},
        {".htm", "text/html"},
        {".css", "text/css"},
        {".js", "application/javascript"},
        {".txt", "text/plain"},
        {".json", "application/json"},
        {".xml", "application/xml"},
        {".csv", "text/csv"},
        {".png", "image/png"},
        {".jpg", "image/jpeg"},
        {".jpeg", "image/jpeg"},
        {".gif", "image/gif"},
        {".svg", "image/svg+xml"},
        {".ico", "image/x-icon"},
        {".webp", "image/webp"},
        {".pdf", "application/pdf"},
        {".mp4", "video/mp4"},
        {".mp3", "audio/mpeg"}};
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

// Get the current date/time. The format is YYYY-MM-DD.HH:mm:ss
const std::string currentDateTime()
{
    time_t now = time(0);
    struct tm tstruct;
    char buf[80];
    tstruct = *localtime(&now);
    // Visit http://en.cppreference.com/w/cpp/chrono/c/strftime
    // for more information about the date/time format
    strftime(buf, sizeof(buf), "%Y-%m-%d.%X", &tstruct);

    return buf;
}

std::string getMIMEtypes(std::string file_path)
{
    size_t found;
    found = file_path.find_last_of('.');
    if (found == std::string::npos || found == 0)
        return "application/octet-stream";
    else
    {
        std::string file_extentsion = file_path.substr(found, file_path.length());
        auto it = file_ext2mime.find(file_extentsion);
        if (it != file_ext2mime.end())
            return file_ext2mime[file_extentsion];
        else
            return "application/octet-stream";
    }
}

/*
get example asks for the resource at example.com/contact

GET /contact HTTP/1.1
Host: example.com
User-Agent: curl/8.6.0
Accept: */
/*

*/

HttpResponse *getHttpResponse(const HttpRequest &request)
{

    HttpResponse *resp = new HttpResponse();
    if (request.method == "GET")
    {
        // look for files
        std::map<std::string, std::string>::const_iterator it = request.headers.find("host");
        std::string host = (it != request.headers.end()) ? it->second : "";
        std::string file_path = host + request.path;

        std::cout << "file path is " << file_path << std::endl;
        std::ifstream file(file_path);
        if (file.good())
        {
            resp->status_code = 200;
            resp->response_msg = "OK";
            // body
            std::string text;
            char ch;
            int len = 0;
            // remove "\r\n"
            while (file.get(ch))
            {
                text += ch;
                len++;
            }
            resp->body = text;
            resp->headers["Content-Length"] = std::to_string(len);
        }
        else
        {
            resp->status_code = 404;
            resp->response_msg = "Not Found";
        }
        resp->version = request.version;
        resp->headers["Date"] = currentDateTime();
        resp->headers["Content-Type"] = getMIMEtypes(file_path);
        // Last-Modified: Thu, 17 Oct 2019 07:18:26 GMT ?
        //  Content-Length: 1234? or Transfer-Encoding: chunked , never both
        //  Connection ?
        //  body?
    }

    return resp;
}

/*
HTTP/1.1 200 OK
Server: webserv/1.0
Date: Thu, 10 Dec 2026 14:07:54 GMT
Content-Type: text/html
Content-Length: 577
Connection: keep-alive

<!doctype html>...

*/
std::string resp2String(HttpResponse *resp)
{
    std::string res = "";
    std::ostringstream oss;
    oss << resp->status_code;
    res = resp->version + " " + oss.str() + " " + resp->response_msg + "\r\n";
    for (auto it = resp->headers.begin(); it != resp->headers.end(); ++it)
        res += it->first + ": " + it->second + "\r\n";
    res += "\r\n";
    res += resp->body;
    return res;
}

void init_mime_map()
{
    std::map<std::string, std::string> file_ext2mime =
        {
            {".html", "text/html"},
            {".htm", "text/html"},
            {".css", "text/css"},
            {".js", "application/javascript"},
            {".txt", "text/plain"},
            {".json", "application/json"},
            {".xml", "application/xml"},
            {".csv", "text/csv"},
            {".png", "image/png"},
            {".jpg", "image/jpeg"},
            {".jpeg", "image/jpeg"},
            {".gif", "image/gif"},
            {".svg", "image/svg+xml"},
            {".ico", "image/x-icon"},
            {".webp", "image/webp"},
            {".pdf", "application/pdf"},
            {".mp4", "video/mp4"},
            {".mp3", "audio/mpeg"}};
}

int main()
{
    HttpResponse *resp_p;
    std::string resp_str;
    HttpRequest req1 = {"GET", "/index.html", "HTTP/1.1"};

    req1.headers["host"] = "./www";
    // HttpRequest req2 = {"POST", "/create", "HTTP/1.1"};
    // HttpRequest req3 ={"DELETE","/delete", "HTTP/1.1"};
    resp_p = getHttpResponse(req1);
    resp_str = resp2String(resp_p);
    std::cout << resp_str << std::endl;
    delete (resp_p);
    return 0;
}