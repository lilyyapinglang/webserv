#include "../includes/Interface.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdio>
#include <algorithm>
#include "../includes/Config.hpp"

#include "../includes/Response.hpp"

/*
You need at least the GET, POST, and DELETE methods.
*/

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

/*
get example asks for the resource at example.com/contact

GET /contact HTTP/1.1
Host: example.com
User-Agent: curl/8.6.0
Accept: */
/*

*/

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

// int main()
// {
//     HttpResponse *resp_p;
//     std::string resp_str;
//     // --- Test Case 1: Standard local request ---
//     ClientConnection conn1 = createFakeConnection("127.0.0.1", 8080);
//     // --- Test Case 2: Different interface IP (Testing specific IP vs 0.0.0.0) ---
//     // ClientConnection conn2 = createFakeConnection("192.168.1.10", 80);

//     HttpRequest req1;
//     req1.method = "GET";
//     req1.raw_uri = "/index.html";
//     req1.path = "/index.html";
//     req1.version = "HTTP/1.1";
//     req1.headers["Host"] = "example.com";
//     req1.error_code = 0;
//     HttpRequest req2;
//     req2.method = "GET";
//     req2.raw_uri = "/index2.html";
//     req2.path = "/index2.html";
//     req2.version = "HTTP/1.1";
//     req2.headers["Host"] = "example.com";
//     req2.error_code = 0;
//     /*
//     POST /upload?filename=report.pdf HTTP/1.1
//     Host: example.com
//     Content-Type: application/pdf
//     Content-Length: 2048

//     <raw binary bytes of report.pdf>

//     or
//     POST /upload HTTP/1.1
//     Host: api.example.com
//     Content-Type: multipart/form-data; boundary=----FormBoundary

//     ------FormBoundary
//     Content-Disposition: form-data; name="file"; filename="photo.jpg"
//     Content-Type: image/jpeg

//     [binary image data]
//     ------FormBoundary--
//     */
//     HttpRequest req3 = {"POST", "/uploads?filename=example.txt", "HTTP/1.1"};
//     req3.method = "POST";
//     req3.raw_uri = "/uploads?filename=example.txt";
//     req3.path = "/uploads";
//     req3.query_string = "filename=example.txt";
//     // req3.query_params = {"filename" : "example.txt"};
//     req3.version = "HTTP/1.1";
//     req3.headers["Host"] = "example.com";
//     req3.headers["Content-Type"] = "text/plain";
//     // req3.body = read_file2str("./srcs/example.txt");
//     req3.body = "Hello world !! ";
//     req3.headers["Content-Length"] = req1.body.length();
//     req3.error_code = 0;
//     /*
//     DELETE /file.html HTTP/1.1
//     Host: example.com
//     */
//     HttpRequest req4 = {"DELETE", "/delete?filename=example.txt", "HTTP/1.1"};
//     req4.method = "DELETE";
//     req4.raw_uri = "/delete?filename=example.txt";
//     req4.path = "/delete";
//     req4.query_string = "filename=example.txt";
//     req3.version = "HTTP/1.1";
//     req4.headers["Host"] = "example.com";
//     req4.error_code = 0;

//     // HttpRequest req5 = {"PUT", "/delete?filename=example.txt", "HTTP/1.1"};
//     // req5.headers["Host"] = "example.com";
//     // req5.error_code = 0;

//     // let's assume req only have raw bytes

//     // get serverconfig vectors
//     std::vector<serverConfig> server_configs = parseServerconfig("./config/correct_config_exmaple");

//     print_server_configs(server_configs);

//     std::cout << "------------sending back resposne-------------" << std::endl;

//     HttpRequest tests[] = {req1, req2, req3, req4};
//     for (int i = 0; i < 4; ++i)
//     {
//         std::cout << "------------ Test " << (i + 1) << " (" << tests[i].method << " " << tests[i].path << ") -------------\n";
//         HttpResponse *resp_p = getHttpResponse(tests[i], server_configs, conn1);
//         std::cout << resp2String(resp_p) << "\n";
//         delete resp_p;
//     }

//     return 0;
// }