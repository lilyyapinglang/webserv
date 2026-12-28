#include "../includes/Interface.hpp"
#include "../includes/Config.hpp"
#include "../includes/Response.hpp"
#include <iostream>

ClientConnection createFakeConnection(
    const std::string &server_ip = "127.0.0.1",
    int server_port = 8080,
    const std::string &client_ip = "127.0.0.1",
    int client_port = 54321)
{
    ClientConnection conn;
    conn.fd = -1; // Dummy FD (not needed for routing/building logic)
    conn.server_ip = server_ip;
    conn.server_port = server_port;
    conn.client_ip = client_ip;
    conn.client_port = client_port;
    conn.read_buffer = "";
    return conn;
}

#include <fstream>
void saveHtml(const std::string &body, const std::string &path)
{
    std::ofstream file(path.c_str(), std::ios::out | std::ios::binary);
    if (file)
        file.write(body.data(), body.size());
}
int main()
{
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
    HttpRequest req3;
    req3.method = "POST";
    req3.raw_uri = "/uploads?filename=example.txt";
    req3.path = "/uploads";
    req3.query_string = "filename=example.txt";
    req3.query_params["filename"] = "example.txt";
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
    HttpRequest req4;
    req4.method = "DELETE";
    req4.raw_uri = "/delete?filename=example.txt";
    req4.path = "/delete";
    req4.query_string = "filename=example.txt";
    req4.version = "HTTP/1.1";
    req4.headers["Host"] = "example.com";
    req4.error_code = 0;

    // test autoindex
    HttpRequest req5;
    req5.method = "GET";
    req5.raw_uri = "/";
    req5.path = "/";
    req5.query_string = "";
    req5.version = "HTTP/1.1";
    req5.headers["Host"] = "example.com";
    req5.error_code = 0;

    // test get cgi
    HttpRequest req6;
    req6.method = "GET";
    req6.raw_uri = "/cgi-bin/test.py?name=42&campus=paris";
    req6.path = "/cgi-bin/test.py";
    req6.query_string = "name=42&campus=paris"; // mapped directly to QUERY_STRING
    req6.body = "";
    req6.version = "HTTP/1.1";
    req6.headers["Host"] = "example.com";
    req6.error_code = 0;

    // test post cgi
    HttpRequest req7;
    req7.method = "POST";
    req7.raw_uri = "/cgi-bin/submit.py";
    req7.path = "/cgi-bin/submit.py";
    req7.query_string = ""; // mapped directly to QUERY_STRING
    req7.body = "user=alice&score=100";
    req7.version = "HTTP/1.1";
    req7.headers["Host"] = "example.com";
    req7.headers["Content-Type"] = "application/x-www-form-urlencoded";
    req7.headers["Content-Length"] = req7.body.size();
    req7.error_code = 0;

    // test multipart upload

    // let's assume req only have raw bytes

    // get serverconfig vectors
    std::vector<serverConfig> server_configs = parseServerconfig("./config/default.config");

    std::cout << "------------server_configs all filled-------------" << std::endl;

    print_server_configs(server_configs);

    std::cout << "------------sending back resposne-------------" << std::endl;

    HttpRequest tests[] = {req1, req2, req3, req4, req5, req6, req7};
    for (int i = 0; i < 7; ++i)
    {
        std::cout << "------------ Test " << (i + 1) << " (" << tests[i].method << " " << tests[i].path << ") -------------\n";
        HttpResponse *resp_p = getHttpResponse(tests[i], server_configs, conn1);
        saveHtml(resp_p->body, "webserve-response.html");
        std::cout << resp2String(resp_p) << "\n";
        delete resp_p;
    }

    return 0;
}