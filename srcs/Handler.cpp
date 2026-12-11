#include "../includes/Handler.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#define SERVER_CONFIG_FILE_PATH "./config/subject_required_config"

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

// Source - https://stackoverflow.com/a/890229
// Posted by Eric Scrivner, modified by community. See post 'Timeline' for change history
// Retrieved 2026-12-11, License - CC BY-SA 3.0

std::vector<std::string> explode(const std::string &str, const char &ch)
{
    std::string next;
    std::vector<std::string> result;

    // For each character in the string
    for (std::string::const_iterator it = str.begin(); it != str.end(); it++)
    {
        // If we've hit the terminal character
        if (*it == ch)
        {
            // If we have some characters accumulated
            if (!next.empty())
            {
                // Add them to the result vector
                result.push_back(next);
                next.clear();
            }
        }
        else
        {
            // Accumulate the next character into the sequence
            next += *it;
        }
    }
    if (!next.empty())
        result.push_back(next);
    return result;
}

// Function to split a string into tokens based on a
// delimiter
void splitString(std::string &input, char delimiter,
                 std::string arr[], int &index)
{
    // Creating an input string stream from the input string
    std::istringstream stream(input);

    // Temporary string to store each token
    std::string token;

    // Read tokens from the string stream separated by the
    // delimiter
    while (getline(stream, token, delimiter))
    {
        // Add the token to the array
        arr[index++] = token;
    }
}

std::string get_error_path(std::string config_filepath)
{
    // read config file
    std::ifstream file(config_filepath);
    // parse until error page line
    std::string line;
    std::string stub = "error_page";
    std::vector<std::string> result;

    std::cout << "config filepath is :" << config_filepath << std::endl;
    if (file.is_open())
    {
        while (getline(file, line))
        {
            size_t pos = 0;
            if ((pos = line.find(stub)) != std::string::npos)
            {
                // ignore parts after ;
                //  std::cout << line << std::endl;
                result = explode(line, ' ');
                std::cout << result[2] << std::endl;
                // return result[2];
                break;
            }
        }
        // close once all lines are read

        file.close();
    }
    else
    {
        std::cout << "Unable to open file !" << std::endl;
    }
    return "/default_error_404.html";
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
        }
        else
        {
            resp->status_code = 404;
            resp->response_msg = "Not Found";
            // search for error page in server_config
            std::string default_error_path = get_error_path(SERVER_CONFIG_FILE_PATH);
            file_path = host + default_error_path;
            std::cout << "error file path is " << file_path << std::endl;
        }
        resp->version = request.version;
        resp->headers["Date"] = currentDateTime();
        resp->headers["Content-Type"] = getMIMEtypes(file_path);
        // Last-Modified: Thu, 17 Oct 2019 07:18:26 GMT ?
        //  Content-Length: 1234? or Transfer-Encoding: chunked , never both
        //  Connection ?
        // body
        std::string text;
        char ch;
        int len = 0;
        std::ifstream file_body(file_path);
        while (file_body.get(ch))
        {
            text += ch;
            len++;
        }
        resp->body = text;
        resp->headers["Content-Length"] = std::to_string(len);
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
    HttpRequest req1 = {"GET", "/index2.html", "HTTP/1.1"};

    req1.headers["host"] = "./var/www";
    // HttpRequest req2 = {"POST", "/create", "HTTP/1.1"};
    // HttpRequest req3 ={"DELETE","/delete", "HTTP/1.1"};
    resp_p = getHttpResponse(req1);
    resp_str = resp2String(resp_p);
    std::cout << resp_str << std::endl;
    delete (resp_p);
    return 0;
}