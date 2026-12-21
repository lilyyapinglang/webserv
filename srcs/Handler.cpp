#include "../includes/Interface.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdio>
#include <algorithm>
#include "../includes/Config.hpp"
#include <sys/stat.h>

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

    else if (request.method == "POST")
    {
        // check file size, check content-length ?
        // save file to disk with filename
        std::string filename = "example.txt";
        std::string save_path = "./var/www/upload_storage";
        // Create an ofstream object
        std::ofstream file;
        // Open the file in output mode
        // myfile.open("/Library/Application/randomfilename/example.txt");
        file.open(save_path + "/" + filename);
        file << request.body;
        file.close();
        resp->status_code = 200;
        resp->response_msg = "OK";
    }
    else if (request.method == "DELETE")
    {
        std::string filename = "example.txt";
        std::string save_path = "./var/www/upload_storage";
        std::string total_path = save_path + "/" + filename;
        // Remove the file named "myfile.txt"
        int status = std::remove(total_path.c_str());

        // Check if the file has been successfully removed
        if (status != 0)
        {
            perror("Error deleting file");
        }
        else
        {
            std::cout << "File successfully deleted" << std::endl;
            resp->status_code = 204;
            resp->response_msg = "No Content";
        }

        return 0;
    }

    return resp;
}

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

locationConfig searchLoc(HttpRequest req, serverConfig server_matched)
{
    std::string real_path;
    std::string query_string;

    size_t quesPos = req.path.find('?');
    if (quesPos != std::string::npos)
    {
        real_path = req.path.substr(0, quesPos);
        query_string = req.path.substr(quesPos + 1, req.path.size());
        req.headers["qstring"] = query_string;
    }
    else
        real_path = req.path;
    // iteraction through all location configs.
    std::vector<locationConfig> v = server_matched.locations;
    int numofchar_matched;
    int max_char_matched = 0;
    locationConfig matchedmaxLocation;
    for (auto it = v.begin(); it != v.end(); ++it)
    {
        std::cout << "find a loc route : " << (*it).route << std::endl;
        numofchar_matched = check_matched_length((*it).route, real_path);
        if (numofchar_matched > max_char_matched)
        {
            max_char_matched = numofchar_matched;
            matchedmaxLocation = (*it);
        }
    }

    return matchedmaxLocation;
}

//  extracts hostname without ":port" and converts to lowercase

std::string extractHostname(const HttpRequest &request)
{
    // check if there is Host header in the request
    auto it = request.headers.find("Host");
    if (it == request.headers.end())
        return "";

    const std::string &hostHeader = it->second;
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
    std::string target_host = extractHostname(request);

    // TODO: Step 1: Filter by exact IP:Port first
    // TODO: If no exact IP match, fall back to wildcard 0.0.0.0 on the same port
    // TODO: Safety fallback if config had no matching port at all

    // TODO: Step 2: Match server_name among candidates
    // TODO: Step 3: Fallback to default_server (or first matching candidate)
    for (auto it = serverConfigs.begin(); it != serverConfigs.end(); ++it)
    {
        // check if listen directive exist

        if ((*it).host == conn1.server_ip && (*it).port == conn1.server_port) // Filter by exact IP:Port first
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

    if (candidates.empty())

        return serverConfigs[0];

    // try to match server_name among candaites :

    for (size_t i = 0; i < candidates.size(); ++i)
    {
        // Assuming server_name is std::vector<std::string>
        for (size_t j = 0; j < candidates[i]->server_name.size(); ++j)
        {
            if (candidates[i]->server_name[j] == target_host)
            {
                return *candidates[i];
            }
        }
    }
    std::cout << "ddd" << std::endl;
    // fallback to the default_server or serverconfig[0]
    return *candidates[0];
}

HttpResponse *getHttpResponse_new(const HttpRequest &request, std::vector<serverConfig> serverConfigs, ClientConnection conn1)
{

    HttpResponse *resp = new HttpResponse();

    // look for host and port to get serverblock
    // then search for location block
    // then check methods
    serverConfig server_matched = searchServer(request, serverConfigs, conn1);
    locationConfig loc_matched = searchLoc(request, server_matched);
    std::cout << "matched route is !!! " << loc_matched.route << std::endl;
    std::string root = (loc_matched.root.empty()) ? server_matched.root : loc_matched.root;

    if (loc_matched.allow_methods.empty() || (std::find(loc_matched.allow_methods.begin(), loc_matched.allow_methods.end(), request.method) != loc_matched.allow_methods.end()))
    {

        // try to execute method.
        // get , find file with root+path ;
        // post. write file to upload_store.....
        if (request.method == "GET")
        {
            // look for files
            std::map<std::string, std::string>::const_iterator it = request.headers.find("Host");
            // std::string host = (it != request.headers.end()) ? it->second : "";
            // std::string file_path = host + request.path; // loc_matched.root + loc_matched.route

            std::string file_path = root + loc_matched.route;
            std::cout
                << "file path is " << file_path << std::endl;

            // check if it is directory ....

            struct stat s;
            if (stat(file_path.c_str(), &s) == 0)
            {
                if (s.st_mode & S_IFDIR)
                {
                    // it's a directory
                    file_path = file_path + server_matched.index[0];
                }
                else if (s.st_mode & S_IFREG)
                {
                    // it's a file
                }
                else
                {
                    // something else
                }
            }
            else
            {
                // error
                throw errno;
            }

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
                file_path = root + default_error_path;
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

        else if (request.method == "POST")
        {
            // check file size, check content-length ?
            // save file to disk with filename
            std::string filename = "example.txt";
            std::string save_path = loc_matched.upload_store;
            std::cout << "save_path: " << save_path << std::endl;
            std::string upload_filepath = save_path + "/" + filename;
            // Create an ofstream object
            // std::ofstream file;
            std::ofstream outfile(upload_filepath.c_str(), std::ios::binary);

            if (!outfile.is_open())
            {
                // Return 500 Internal Server Error (or 403 if permission denied)
                resp->status_code = 500;
                resp->response_msg = "Internal Server Error";
            }
            if (request.body.size() > server_matched.client_max_body_size)
            {
                resp->status_code = 413;
                resp->response_msg = "Payload Too Large";
            }
            outfile << request.body;
            outfile.close();

            resp->status_code = 201;
            resp->response_msg = "Created";
            resp->headers["Location"] = loc_matched.route + "/" + filename;
        }
        else if (request.method == "DELETE")
        {
            std::string filename = "example.txt";
            std::string save_path = loc_matched.upload_store;
            std::string total_path = save_path + "/" + filename;
            // Remove the file named "myfile.txt"
            int status = std::remove(total_path.c_str());

            // Check if the file has been successfully removed
            if (status != 0)
            {
                perror("Error deleting file");
            }
            else
            {
                std::cout << "File successfully deleted" << std::endl;
                resp->status_code = 204;
                resp->response_msg = "No Content";
            }

            // return 0;
        }
    }
    else
    {
        // method not allowed;
        resp->status_code = 405;
        resp->response_msg = "Method Not Allowed";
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

std::string read_file2str(std::string filePath)
{
    // Open the file using ifstream
    std::ifstream file(filePath);

    // confirm file opening
    if (!file.is_open())
    {
        // print error message and return
        std::cerr << "Failed to open file: " << filePath << std::endl;

        return "";
    }

    // Read the file line by line into a string
    std::string line;
    while (getline(file, line))
    {
        std::cout << line << std::endl;
    }

    // Close the file
    file.close();
    return line;
}

int main()
{
    HttpResponse *resp_p;
    std::string resp_str;
    // --- Test Case 1: Standard local request ---
    ClientConnection conn1 = createFakeConnection("127.0.0.1", 8080);
    // --- Test Case 2: Different interface IP (Testing specific IP vs 0.0.0.0) ---
    // ClientConnection conn2 = createFakeConnection("192.168.1.10", 80);

    HttpRequest req1;
    req1.method = "GET";
    req1.raw_uri = "/index.html";
    req1.path = "/index.html";
    req1.version = "HTTP/1.1";
    req1.headers["Host"] = "example.com";
    req1.error_code = 0;
    HttpRequest req2;
    req2.method = "GET";
    req2.raw_uri = "/index2.html";
    req2.path = "/index2.html";
    req2.version = "HTTP/1.1";
    req2.headers["Host"] = "example.com";
    req2.error_code = 0;
    /*
    POST /upload?filename=report.pdf HTTP/1.1
    Host: example.com
    Content-Type: application/pdf
    Content-Length: 2048

    <raw binary bytes of report.pdf>

    or
    POST /upload HTTP/1.1
    Host: api.example.com
    Content-Type: multipart/form-data; boundary=----FormBoundary

    ------FormBoundary
    Content-Disposition: form-data; name="file"; filename="photo.jpg"
    Content-Type: image/jpeg

    [binary image data]
    ------FormBoundary--
    */
    HttpRequest req3 = {"POST", "/uploads?filename=example.txt", "HTTP/1.1"};
    req3.method = "POST";
    req3.raw_uri = "/uploads?filename=example.txt";
    req3.path = "/uploads";
    req3.query_string = "filename=example.txt";
    // req3.query_params = {"filename" : "example.txt"};
    req3.version = "HTTP/1.1";
    req3.headers["Host"] = "example.com";
    req3.headers["Content-Type"] = "text/plain";
    // req3.body = read_file2str("./srcs/example.txt");
    req3.body = "Hello world !! ";
    req3.headers["Content-Length"] = req1.body.length();
    req3.error_code = 0;
    /*
    DELETE /file.html HTTP/1.1
    Host: example.com
    */
    HttpRequest req4 = {"DELETE", "/delete?filename=example.txt", "HTTP/1.1"};
    req4.method = "DELETE";
    req4.raw_uri = "/delete?filename=example.txt";
    req4.path = "/delete";
    req4.query_string = "filename=example.txt";
    req3.version = "HTTP/1.1";
    req4.headers["Host"] = "example.com";
    req4.error_code = 0;

    // HttpRequest req5 = {"PUT", "/delete?filename=example.txt", "HTTP/1.1"};
    // req5.headers["Host"] = "example.com";
    // req5.error_code = 0;

    // let's assume req only have raw bytes

    // get serverconfig vectors
    std::vector<serverConfig> server_configs = parseServerconfig("./config/correct_config_exmaple");

    print_server_configs(server_configs);

    std::cout << "------------sending back resposne-------------" << std::endl;
    // resp_p = getHttpResponse(req1);
    // req1 = req5;

    HttpRequest tests[] = {req1, req2, req3, req4};
    for (int i = 0; i < 4; ++i)
    {
        std::cout << "------------ Test " << (i + 1) << " (" << tests[i].method << " " << tests[i].path << ") -------------\n";
        HttpResponse *resp_p = getHttpResponse_new(tests[i], server_configs, conn1);
        std::cout << resp2String(resp_p) << "\n";
        delete resp_p;
    }
    // resp_p = getHttpResponse_new(req1, server_configs, conn1);
    // resp_str = resp2String(resp_p);
    // std::cout << resp_str << std::endl;
    // delete (resp_p);
    return 0;
}