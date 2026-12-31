#include "../../includes/net/Client.hpp"
#include "../../includes/Response.hpp"
#include "../../includes/Router.hpp"

#include <algorithm>
#include <sstream>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

namespace
{
    const size_t    BUFFER_SIZE = 16384;
    const size_t    MAX_HEADERS_SIZE = 8192;

    const char *reasonPhrase(int code)
    {
        switch (code)
        {
            case 400: return "Bad Request";
            case 404: return "Not Found";
            case 431: return "Request Header Fields Too Large";
            case 501: return "Not Implemented";
            case 505: return "HTTP Version Not Supported";
            default:  return "Internal Server Error";
        }
    }

    bool hasDotDotSegment(const std::string &path)
    {
        return (path + "/").find("/../") != std::string::npos;
    }

    bool hasControlChar(const std::string &s)
    {
        for (size_t i = 0; i < s.size(); ++i)
        {
            const unsigned char c = static_cast<unsigned char>(s[i]);
            if (c < 0x20 || c == 0x7f)
                return true;
        }
        return false;
    }

    HttpRequest parseRequestLine(const std::string &line)
    {
        HttpRequest req;
        req.client_port = 0;
        req.error_code = 400;

        const size_t sp1 = line.find(' ');
        const size_t sp2 = line.rfind(' ');
        if (sp1 == std::string::npos || sp1 == 0 || sp1 == sp2)
            return req;

        req.method = line.substr(0, sp1);
        req.raw_uri = line.substr(sp1 + 1, sp2 - sp1 - 1);
        req.version = line.substr(sp2 + 1);

        const size_t query = req.raw_uri.find('?');
        req.path = req.raw_uri.substr(0, query);
        if (query != std::string::npos)
            req.query_string = req.raw_uri.substr(query + 1);

        if (hasControlChar(line) || req.raw_uri.find(' ') != std::string::npos
            || req.path.empty() || req.path[0] != '/' || hasDotDotSegment(req.path)
            || req.version.compare(0, 5, "HTTP/") != 0)
            return req;

        if (req.version != "HTTP/1.1" && req.version != "HTTP/1.0")
            req.error_code = 505;
        else if (req.method != "GET")
            req.error_code = 501;
        else
            req.error_code = 0;
        return req;
    }
}

Client::Client(const ClientConnection &conn, const std::vector<serverConfig> &configs)
    : _conn(conn), _configs(configs), _state(READING), _inBuf(), _outBuf(), _outOffset(0)
{
}

Client::~Client()
{
    close(_conn.fd);
}

short Client::events() const
{
    return _state == WRITING ? POLLOUT : POLLIN;
}

bool Client::isClosing() const
{
    return _state == CLOSING;
}

void Client::markClosing()
{
    _state = CLOSING;
}

void Client::onReadable()
{
    char            buffer[BUFFER_SIZE];
    const ssize_t   n = recv(_conn.fd, buffer, sizeof(buffer), 0);

    if (n <= 0)
    {
        _state = CLOSING;
        return;
    }
    const size_t from = _inBuf.size() < 3 ? 0 : _inBuf.size() - 3;
    _inBuf.append(buffer, n);

    const size_t end = _inBuf.find("\r\n\r\n", from);
    if (std::min(end, _inBuf.size()) > MAX_HEADERS_SIZE)
        respondError(431);
    else if (end != std::string::npos)
        processRequest();
}

void Client::onWritable()
{
    const ssize_t n = send(_conn.fd, _outBuf.data() + _outOffset,
                           _outBuf.size() - _outOffset, MSG_NOSIGNAL);

    if (n <= 0)
    {
        _state = CLOSING;
        return;
    }
    _outOffset += n;
    if (_outOffset == _outBuf.size())
        _state = CLOSING;
}

void Client::processRequest()
{
    HttpRequest req = parseRequestLine(_inBuf.substr(0, _inBuf.find("\r\n")));

    if (req.error_code != 0)
        return respondError(req.error_code);
    req.client_port = _conn.client_port;

    if (searchLoc(req, searchServer(req, _configs, _conn)).root.empty())
        return respondError(404);

    HttpResponse *resp = getHttpResponse(req, _configs, _conn);
    if (resp == NULL)
        return respondError(500);
    try
    {
        resp->version = "HTTP/1.1";
        resp->headers["Connection"] = "close";
        respond(resp2String(resp));
    }
    catch (...)
    {
        delete resp;
        throw;
    }
    delete resp;
}

void Client::respond(const std::string &raw)
{
    _outBuf = raw;
    _outOffset = 0;
    _state = WRITING;
}

void Client::respondError(int code)
{
    std::ostringstream status;
    status << code << " " << reasonPhrase(code);

    const std::string body = "<html><body><h1>" + status.str() + "</h1></body></html>\n";

    std::ostringstream raw;
    raw << "HTTP/1.1 " << status.str() << "\r\n"
        << "Content-Type: text/html\r\n"
        << "Content-Length: " << body.size() << "\r\n"
        << "Connection: close\r\n\r\n"
        << body;
    respond(raw.str());
}
