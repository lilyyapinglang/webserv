#ifndef ROUTER_HPP
#define ROUTER_HPP
#include "./Config.hpp"
#include "./Interface.hpp"

const serverConfig &searchServer(const HttpRequest &request, const std::vector<serverConfig> &serverConfigs, const ClientConnection &conn1);

locationConfig searchLoc(HttpRequest req, serverConfig server_matched);

#endif