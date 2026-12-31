#include "../includes/Response.hpp"
#include "../includes/Interface.hpp"
#include "../includes/Router.hpp"
#include <iostream>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fstream>
#include <sstream>
#include <unistd.h>
#include <algorithm>
#include <dirent.h>
#include <cstring>


#define SERVER_CONFIG_FILE_PATH "./config/subject_required_config"

static std::map<std::string, std::string> init_mime_map()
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

int readFile(const char *filename, std::string *str)
{
    std::ifstream ifs(filename, std::ios::binary);
    if (!ifs)
        return -1;
    std::stringstream buffer;
    buffer << ifs.rdbuf();
    *str = buffer.str();
    return 0;
}

std::string generateDefaultErrorPage(int status_code, const std::string &status_msg)
{
    std::ostringstream oss;
    oss << "<!DOCTYPE html>\n"
        << "<html><head><title>" << status_code << " " << status_msg << "</title></head>"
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
    if (it != loc_matched.error_pages.end() && readFile(file_path.c_str(), &text) != -1)
    {
        file_path = loc_matched.root + "/" + it->second;
        std::cout << "error page file path is " << file_path << std::endl;
        return text;
    }
    else
        // if not found, generate defulat error page
        return (generateDefaultErrorPage(status_code, status_msg));
}

std::string getDirectoryList(std::string file_path, std::string req_path)
{
    // return "../\n 5ox.html \n defau;t.html \n footer.html\n";
    std::ostringstream oss;

    DIR *dirp = opendir(file_path.c_str());
    if (dirp == NULL)
        return ""; // error
    oss << "<!DOCTYPE html>\n"
        << "<html><head><title>" << "Index of" << " " << req_path << "</title></head>"
        << "<body><h1>" << "Index of" << " " << req_path << "</h1>"
        << "<hr>"
        << "<table cellpadding= \"4\" >";
    dirent *dp;
    while ((dp = readdir(dirp)) != NULL)
    {
        std::cout << dp->d_name << std::endl;
        if (dp->d_type == DT_DIR)
        {
            if (std::strcmp(dp->d_name, ".") == 0)
                continue;
            else
            {

                // oss << "<a href>" << dp->d_name << "/" << "</a>\n";
                oss << "<td><a href = " << dp->d_name << "/" << ">" << dp->d_name << "/" << "</a></td>"
                    << " <td>-</td>"
                    << "<td align=\"right\">-</td>";
            }
        }
        else if (dp->d_type == DT_REG)
        {
            // oss << "<a href>" << dp->d_name << "</a>";
            struct stat s;
            std::cout << file_path + dp->d_name << std::endl;
            if (stat((file_path + dp->d_name).c_str(), &s) == 0) // exist ?
            {
                // oss << "  size!! ";  //<< st_mtimespec;
                // oss << "  time !! "; //<< st_size;
                oss << "<td><a href = " << dp->d_name << "/" << ">" << dp->d_name << "/" << "</a></td>"
                    << " <td align=\"left\">size!!</td>"
                    << "<td align=\"right\">time !!</td>";
            }
        }
        else if (dp->d_type == DT_LNK)
        {
            // 看目标：用 stat() 追踪，目标有效则显示，死链则忽略?
        }
        else if (dp->d_type == DT_UNKNOWN)
        {
            // 降级检查：改用 stat() 的 st_mode 判断
        }
        oss << "<tr>";
    }
    closedir(dirp);
    oss << "</table>";
    oss << "<hr><center>webserv/1.0</center></body></html>\n";
    return oss.str();
}

std::string cgiExetention(std::string req_path, std::map<std::string, std::string> cgi_pass)
{
    /*
    潜在的子串误判：req_path.find(suffix) 只找第一次出现的位置。
    如果路径是 /cgi-bin/test.py.bak，或者 /cgi-bin/my.py_folder/script.py，只找一次会错位。
    */
    // check if req_bath contains registered scirpt type and then followed by/
    for (std::map<std::string, std::string>::const_iterator it = cgi_pass.begin(); it != cgi_pass.end(); it++)
    {
        std::string suffix = it->first;
        // std::cout << "suffix is " << suffix << std::endl;
        std::string script_path;
        std::string path_info;
        size_t pos = req_path.find(suffix);
        if (pos != std::string::npos) // if find .py
        {
            if (pos + suffix.length() == req_path.length()) // end
            {
                script_path = req_path;
                return it->first;
            }
            else if (req_path.at(pos + suffix.length()) == '/') // not end
            {
                script_path = req_path.substr(0, pos);
                path_info = req_path.substr(pos, req_path.length());
                return it->first;
            }
            // not script , go to file
        }
        // not script, go to file
    }
    return "";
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

    // TODO: need to check redirect  first , and returns immedaitely

    // check if the path is a script match:
    std::string extension = cgiExetention(request.path, loc_matched.cgi_pass);
    // 确认目标脚本文件存在（access(path, F_OK)）且具有可执行权限（access(path, X_OK)），否则直接返回 404 Not Found 或 403 Forbidden
    if (!extension.empty())
    {
        // is cgi script
        std::cout << "this is a cgi script" << std::endl;
        std::string intrepreter = loc_matched.cgi_pass[extension];

        //script_dir = "./var/www/cgi_bin", script_name = "test.py"
        std::string script_dir = getDirectory(full_script_path);
        std::string script_name = getFilfName(full_script_path);
        // 执行 fork() + execve()，设置 SCRIPT_NAME, SCRIPT_FILENAME, PATH_INFO 等环境变量
        #define READ 0
        #define WRITE 1
        int pipe_in[2]; // parent process write -> child process read (stdin)
        int pipe_out[2]; // child process write- > parent process read (stdout)
        pipe(pipe_in);
        pipe(pipe_out);
        pid_t pid = fork(); 
        if (pid == 0) //child process 
        {
            //switch current working direcotory to the direcotor where there is cgi script
            chdir();
            if(chdir(script_dir.ctr())<0)
            {
                perror("chdir");
                _exit(1);
            }
            //redirect 
            // Close STDIN_FILENO, let fd->STDIN_FILENO point to pipe_in[READ]
            dup2(pipe_in[READ], STDIN_FILENO);
            //close STDOUT_FILENO, let fd-> STDOUT_FILENO , point to pipe_out[WRITE]
            dup2(pipe_out[WRITE],STDOUT_FILENO);
           // closed rongyu pipe ends
            close(pipe_in[READ]);
            close(pipe_in[READ]);
            close(pipe_out[WRITE]);
            close(pipe_out[WRITE])
            //close other sockets ? close server_fd and client_fd inheriated from parent process

            char arg0[] = "python"; // interpreter.c_str()
            //char arg1[] = "./var/www/cgi_bin/test.py"; 
            char arg1[] = "test.py"; // script_name.c_str()
            char *argv[] = {arg0, arg1, NULL};

            // char env0[] = "PATH=/bin:/usr/bin";
            
            // char *envp[] = {env0, NULL};
            std::vectors<std::string> env_strs;
            env_strs.pushback("REQUEST METHOD="+request.method);
            env_strs.pushback("QUERY_STRING="+request.query);
            env_strs.pushback("SCRIPT_FILENAME="+script_name);
            env_strs.pushback("SERVER_PROTOCOL=HTTP/1.1");
            //....
            if(!request.body.empty())
            {
                // push back content bodya lenght;
                std::ostringstream oss;
                oss<<request.body.length();
                env_strs.push_back("CONTENT_LENGTH="+oss.str());
            }

            std::vectors<char *> envp;
            for (size_t i=0; i< env_strs.size();++i)
            {
                envp.push_back(const_char<char *>(env_str[i].c_str()));
            }
            envp.push_back(NULL);

            // execve("/bin/echo", argv, envp);
            execve(intrepreter.c_str(), argv, &envp[0]);
            perror("execve");
            _exit(127);
        }
        if (pid > 0)
        {
            // in parrent process 
            // close unnessary ends
            close(pipe_in[READ]);
            close(pipe_out[WRITE]);
            if(requst.method =="POST" && !request.body.empty())
            {
                //write request body into pipe_in[1]
                size_t len=request.body.length();
                size i=0;
                write(pipe_in[WRITE], request.body.c_str(),len);
            }

            close(pipe_in[WRITE]);
            std::string cgi_output;
            char buffer[4096];
            ssize_t bytes_read;
            // read cgi output from pipeout read end 
            while((bytes_read=read(pipe_out[READ],buffer,sizeof(buf)-1))>0)
            {
                buffer[bytes_read]='\0';
                cgi_output+=buffer;
            }
            close(pipe_out[READ]);
            
            int status;
            waitpid(pid, &status, 0);

            //todo: parse cgi_output (split header and body, construct httpresponse)
             std::cout << "CGIT OUTPUT: " <<cgi_output<< std::endl;
        }
        return 0;
    }
    // go execpath
    else
    {
        std::cout << "this is not a cgi script" << std::endl;
    }
    // go static file search path;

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
            struct stat s;
            if (stat(file_path.c_str(), &s) == 0) // exist ?
            {
                if (s.st_mode & S_IFDIR)
                {
                    // it's a directory
                    // if it ends without /, return 301 or 302
                    if (!file_path.empty() && file_path[file_path.size() - 1] != '/')
                    {
                        resp->status_code = 301;
                        resp->response_msg = "Moved Permanently";
                        resp->headers["Location"] = request.path + '/';
                        return resp;
                    }
                    else if (file_path[file_path.size() - 1] == '/')
                    {
                        // look for index files
                        // index = empty
                        if (loc_matched.index.empty())
                        {
                            if (loc_matched.autoindex == 0 || loc_matched.autoindex == -1) // off
                            {
                                resp->status_code = 403;
                                resp->response_msg = "Forbidden";
                            }
                            else // autoindex = on
                            {
                                resp->status_code = 200;
                                resp->response_msg = "OK";
                                resp->body = getDirectoryList(file_path, request.path);
                            }
                        }
                        else // indeix !=empty
                        {
                            for (size_t i = 0; i < loc_matched.index.size(); i++)
                            {
                                // try to access
                                std::string index_file_path = file_path + loc_matched.index[i];
                                std::cout << "index file path is: " << index_file_path << std::endl;
                                std::string res;
                                if (readFile(index_file_path.c_str(), &res) == 0)
                                {
                                    resp->body = res;
                                    resp->status_code = 200;
                                    resp->response_msg = "OK";
                                    resp->headers["Content-Type"] = getMIMEtypes(file_path);
                                    break;
                                }
                                else
                                {
                                    resp->status_code = 404;
                                    resp->response_msg = "Not Found";
                                    resp->body = findErrorPage(resp->status_code, resp->response_msg, loc_matched);
                                }
                            }
                        }
                    }
                }
                else if (s.st_mode & S_IFREG)
                {
                    // it's a file,
                    // get the file
                    std::string res;
                    // 检查文件是否存在
                    if (access(file_path.c_str(), F_OK) != 0)
                    {
                        resp->status_code = 404;
                        resp->response_msg = "Not Found";
                        resp->body = findErrorPage(resp->status_code, resp->response_msg, loc_matched);
                    }
                    // 检查读权限
                    else if (access(file_path.c_str(), R_OK) == 0 && readFile(file_path.c_str(), &res) == 0)
                    {
                        resp->body = res;
                        resp->status_code = 200;
                        resp->response_msg = "OK";
                        resp->headers["Content-Type"] = getMIMEtypes(file_path);
                    }
                    else
                    {
                        resp->status_code = 403;
                        resp->response_msg = "Forbidden";
                        resp->body = findErrorPage(resp->status_code, resp->response_msg, loc_matched);
                    }
                }
                else
                {
                    // something else
                    std::cout << "not a direcoty and not a file" << std::endl;
                    resp->status_code = 404;
                    resp->response_msg = "Not Found";
                    resp->body = findErrorPage(resp->status_code, resp->response_msg, loc_matched);
                    // return resp;
                }
            }
            else
            {
                // error
                std::cout << "i'm herereee file path does not exit " << std::endl;
                resp->status_code = 400;
                resp->response_msg = "Bad request";
                resp->body = findErrorPage(resp->status_code, resp->response_msg, loc_matched);
                // return resp;
                //  throw errno;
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
