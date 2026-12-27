#include "../includes/Response.hpp"
#include "../includes/Interface.hpp"
#include "../includes/Router.hpp"
#include <iostream>
#include <sys/stat.h>
#include <fstream>
#include <sstream>
#include <algorithm>
#define SERVER_CONFIG_FILE_PATH "./config/subject_required_config"

std::map<std::string, std::string> init_mime_map()
{
    std::map<std::string, std::string> file_ext2mime;
    file_ext2mime[".html"] = "text/html";
    file_ext2mime[".htm"] = "text/html";
    file_ext2mime[".css"] = "text/css";
    file_ext2mime[".js"] = "application/javascript";
    file_ext2mime[".txt"] = "text/plain";
    file_ext2mime[".json"] = "application/json";
    file_ext2mime[".xml"] = "application/xml";
    file_ext2mime[".csv"] = "text/csv";
    file_ext2mime[".png"] = "image/png";
    file_ext2mime[".jpg"] = "image/jpeg";
    file_ext2mime[".jpeg"] = "image/jpeg";
    file_ext2mime[".gif"] = "image/gif";
    file_ext2mime[".svg"] = "image/svg+xml";
    file_ext2mime[".ico"] = "image/x-icon";
    return file_ext2mime;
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
        std::map<std::string, std::string> file_ext2mime = init_mime_map();
        std::map<std::string, std::string>::const_iterator it = file_ext2mime.find(file_extentsion);
        if (it != file_ext2mime.end())
            return file_ext2mime[file_extentsion];
        else
            return "application/octet-stream";
    }
}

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

std::string get_error_path(std::string config_filepath)
{
    // read config file
    std::ifstream file(config_filepath.c_str());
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

std::string readFile(const char *filename)
{
    std::ifstream ifs(filename, std::ios::binary);
    if (!ifs)
        return "";
    std::stringstream buffer;
    buffer << ifs.rdbuf();
    return buffer.str();
}

std::string generateDefaultErrorPage(int status_code, const std::string &status_msg)
{
    std::ostringstream oss;
    oss << "<!DOCTYPE html>\n"
<<<<<<< HEAD
        << "<html><head><title>" << status_code << " " << status_msg << "</title></head>"
=======
        << "<html><head><title>" << status_code << " " << status_msg << "</title></header></html>"
>>>>>>> refs/remotes/origin/test/integration
        << "<body><center><h1>" << status_code << " " << status_msg << "</h1></center></body>"
        << "<hr><center>webserv/1.0</center></body></html>\n";
    return oss.str();
}

std::string findErrorPage(int status_code, const std::string &status_msg, const locationConfig &loc_matched)
{
    std::string file_path;
    std::string text;
    // search for error page in server_config
    std::map<int, std::string>::const_iterator it = loc_matched.error_pages.find(status_code);
    if (it != loc_matched.error_pages.end() && (text = readFile(file_path.c_str())) == "")
    {

        file_path = loc_matched.root + "/" + it->second;
        std::cout << "error page file path is " << file_path << std::endl;
        return readFile(file_path.c_str());
    }
    else
        // if not found, generate defulat error page
        return (generateDefaultErrorPage(status_code, status_msg));
}
HttpResponse *getHttpResponse(const HttpRequest &request, std::vector<serverConfig> serverConfigs, ClientConnection conn1)
{
    HttpResponse *resp = new HttpResponse();
    // look for host and port to get serverblock
    // then search for location block
    // then check methods
    serverConfig server_matched = searchServer(request, serverConfigs, conn1);
    std::cout << "-----matched server is !!! " << server_matched.host << std::endl;

    locationConfig loc_matched = searchLoc(request, server_matched);
    std::cout << "-----matched route is !!! " << loc_matched.route << std::endl;

    // if allowed method is empty or if the request method is in allowed method list
    if (loc_matched.allow_methods.empty() || (std::find(loc_matched.allow_methods.begin(), loc_matched.allow_methods.end(), request.method) != loc_matched.allow_methods.end()))
    {
        // try to execute method.
        // get , find file with root+path ;
        // post. write file to upload_store.....
        if (request.method == "GET")
        {
            // look for files

            std::string file_path = loc_matched.root + request.path;
            std::cout << "file path is " << file_path << std::endl;
            // check if it is directory ....
            // struct stat s;
            // if (stat(file_path.c_str(), &s) == 0)
            // {
            //     if (s.st_mode & S_IFDIR)
            //     {
            //         // it's a directory
            //         file_path = file_path + server_matched.index[0];
            //     }
            //     else if (s.st_mode & S_IFREG)
            //     {
            //         // it's a file
            //     }
            //     else
            //     {
            //         // something else
            //     }
            // }
            // else
            // {
            //     // error
            //     throw errno;
            // }
            std::ifstream file(file_path.c_str(), std::ios::binary);
            if (file.good())
            {
                resp->body = readFile(file_path.c_str());
                resp->status_code = 200;
                resp->response_msg = "OK";
                resp->headers["Content-Type"] = getMIMEtypes(file_path);
            }
            else
            {
                resp->status_code = 404;
                resp->response_msg = "Not Found";
                resp->body = findErrorPage(resp->status_code, resp->response_msg, loc_matched);
            }
        }
        else if (request.method == "POST")
        {
            // check file size, check content-length ?
            if (request.body.size() > loc_matched.client_max_body_size)
            {
                resp->status_code = 413;
                resp->response_msg = "Payload Too Large";
                resp->body = findErrorPage(resp->status_code, resp->response_msg, loc_matched);
            }
            else
            {
                // save file to disk with filename
                std::string filename;
                std::map<std::string, std::string>::const_iterator it = request.query_params.find("filename");
                if (it != request.query_params.end())
                    filename = it->second;
                else
                    filename = "upload_" + currentDateTime();
                std::string upload_path = loc_matched.upload_store;
                std::cout << "save_path: " << upload_path << std::endl;
                std::string upload_filepath = upload_path + "/" + filename;
                // Create an ofstream object
                // std::ofstream file;
                std::ofstream outfile(upload_filepath.c_str(), std::ios::binary);

                if (!outfile.is_open())
                {
                    // Return 500 Internal Server Error (or 403 if permission denied)
                    resp->status_code = 500;
                    resp->response_msg = "Internal Server Error";
                    resp->body = findErrorPage(resp->status_code, resp->response_msg, loc_matched);
                }
                else
                {
                    outfile << request.body;
                    outfile.close();

                    resp->status_code = 201;
                    resp->response_msg = "Created";
                    resp->headers["Location"] = upload_filepath;
                    std::cout << "uploaded file saved to: " << resp->headers["Location"] << std::endl;
                }
            }
        }
        else if (request.method == "DELETE")
        {

            std::string total_path = loc_matched.root + "/" + request.path;
            // Remove the file named "myfile.txt"

            // Check if the file has been successfully removed
            if (std::remove(total_path.c_str()) != 0)
            {
                resp->status_code = 404;
                resp->response_msg = "Not found";
                resp->body = findErrorPage(resp->status_code, resp->response_msg, loc_matched);
            }
            else
            {
                std::cout << "File successfully deleted" << std::endl;
                resp->status_code = 204;
                resp->response_msg = "No Content";
            }
        }
    }
    else
    {
        // method not allowed;
        resp->status_code = 405;
        resp->response_msg = "Method Not Allowed";
        resp->body = findErrorPage(resp->status_code, resp->response_msg, loc_matched);
    }
    resp->version = request.version;
    resp->headers["Date"] = currentDateTime();
    std::ostringstream oss;
    oss << resp->body.size();
    resp->headers["Content-Length"] = oss.str();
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
    std::cout << "!!!!!------resp 2 string 2 send back-------- " << std::endl;
    std::string res = "";
    std::ostringstream oss;
    oss << resp->status_code;
    res = resp->version + " " + oss.str() + " " + resp->response_msg + "\r\n";
    for (std::map<std::string, std::string>::const_iterator it = resp->headers.begin(); it != resp->headers.end(); ++it)
        res += it->first + ": " + it->second + "\r\n";

    res += "\r\n";
    res += resp->body;
    return res;
}
