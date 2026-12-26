#ifndef ROUTER_HPP
#define ROUTER_HPP
#include "./Config.hpp"
#include "./Interface.hpp"

const serverConfig &searchServer(const HttpRequest &request, const std::vector<serverConfig> &serverConfigs, const ClientConnection &conn1);

locationConfig searchLoc(const HttpRequest &req, const serverConfig &server_matched);

#endif