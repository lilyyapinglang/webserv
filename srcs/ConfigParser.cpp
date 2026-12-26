#include "../includes/Config.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stack>
#include <string>
#include <map>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <cerrno>
#include <stack>
#include <vector>
#include <string>

enum status
{
    OUTSIDE,
    IN_SERVER,
    IN_LOCATION
};

static const char *directives_arr[] = {
    "root", "index", "autoindex", "client_max_body_size",
    "allow_methods", "upload_store", "cgi_pass", "redirect",
    "error_page", "listen", "server_name"};

std::set<std::string> directives_allowed(
    directives_arr,
    directives_arr + sizeof(directives_arr) / sizeof(directives_arr[0]));

int ft_isspace(int c)
{
    if (c == ' ' || c == '\t' || c == '\v' || c == '\n' || c == '\r' || c == '\f')
        return (1);
    return (0);
}

int ft_istoken(int c)
{
    if (c == '{' || c == '}' || c == ';' || c == '#')
        return (1);
    return (0);
}

int ft_ispath(std::string str)
{
    // path  ?
    if (str.empty())
        return 0;
    return 1;
}

int ft_isdigit(char ch)
{
    if (ch >= '0' && ch <= '9')
        return 1;
    return 0;
}

int ft_isalldigit(std::string str)
{
    for (size_t i = 0; i < str.size(); i++)
    {
        if (!ft_isdigit(str[i]))
            return 0;
    }
    return 1;
}

// convert str to size1
bool parse_size(const std::string &size_str, size_t &result)
{
    if (size_str.empty())
        return false;
    size_t len = size_str.size();
    char last_ch = size_str[len - 1];
    std::cout << last_ch << !ft_isdigit(last_ch) << (last_ch != 'm' && last_ch != 'M' && last_ch != 'k' && last_ch != 'K') << std::endl;
    if (!ft_isdigit(last_ch) && (last_ch != 'm' && last_ch != 'M' && last_ch != 'k' && last_ch != 'K'))
    {
        std::cout << "jaa" << std::endl;
        return false;
    }
    if (ft_isdigit(last_ch))
    {
        if (!ft_isalldigit(size_str))
        {
            std::cout << "fsdf" << std::endl;
            return false;
        }
        else
        {
            std::stringstream stream(size_str);
            // size_t output;
            stream >> result;
            return true;
        }
    }
    else if (last_ch == 'm' || last_ch == 'M' || last_ch == 'k' || last_ch == 'K')
    {
        std::string remain = size_str.substr(0, len - 1);
        if (remain.empty() || !ft_isalldigit(remain))
            return false;
        else
        {
            std::stringstream stream(remain);
            // size_t output;
            stream >> result;
            if (last_ch == 'm' || last_ch == 'M')
            {
                result = result * 1024 * 1024;
                return true;
            }
            else if (last_ch == 'k' || last_ch == 'K')
            {
                result = result * 1024;
                return true;
            }
            else
                return false;
        }
    }
    else
        return false;
}

int try_to_add_server_directive(serverConfig &curr_server, std::string directive, std::vector<std::string> values)
{
    /*
    Port only: listen 80; (Listens on all IPv4 interfaces on port 80; default is *:80).
    IPv4 and port: listen 192.168.1.10:8080;
    IPv4 only: listen 127.0.0.1; (Defaults to port 80).
    */
    if (directive == "listen") // set host and port
    {
        size_t pos;
        if ((pos = values[0].find(':')) != std::string::npos)
        { // split :
            curr_server.host = values[0].substr(0, pos);
            curr_server.port = atoi(values[0].substr(pos + 1, values[0].length()).c_str());
        }
        else if (values[0].find('.') != std::string::npos)
        {
            curr_server.host = values[0];
        }
        else
        {
            curr_server.port = atoi(values[0].c_str());
        }
        std::cout << "listen collect finish" << std::endl;
    }
    else if (directive == "server_name")
        curr_server.server_names = values;
    else if (directive == "root")
        curr_server.root = values[0];
    else if (directive == "index")
        curr_server.index = values;
    // 1024”, “8k”, “1m,k or K, M OR m
    else if (directive == "client_max_body_size")
    {
        size_t result;
        if (parse_size(values[0], result) == true)
            curr_server.client_max_body_size = result;
        else
            return -1;
    }

    else if (directive == "error_page")
    {
        int len = values.size();
        if (len > 2)
        {
            for (int i = 0; i < len - 1; i++)
            {
                curr_server.error_pages[atoi(values[i].c_str())] = values[len - 1];
            }
        }
        else
        {
            curr_server.error_pages[atoi(values[0].c_str())] = values[1];
        }
    }
    else if (directive == "autoindex")
    {
        if (values[0] == "on")
            curr_server.autoindex = 1;
        else if (values[0] == "off")
        {
            curr_server.autoindex = 0;
        }
        else if (values[0] == "")
            curr_server.autoindex = -1;
        else
            return -1;
    }

    else
        return -1;
    return 0;
}

bool check_method_valid(std::vector<std::string> values)
{
    static const char *httpmethods_arr[] = {
        "GET",
        "POST",
        "DELETE",
        "PUT",
        "QUERY",
        "HEAD",
        "OPTIONS",
        "TRACE",
        "PATCH",
        "CONNECT",

    };
    std::set<std::string> legit_httpmethods(httpmethods_arr, httpmethods_arr + sizeof(httpmethods_arr) / sizeof(httpmethods_arr[0]));

    for (size_t i = 0; i < values.size(); ++i)
    {
        if (!(legit_httpmethods.find(values[i]) != legit_httpmethods.end()))
            return false;
    }
    return true;
}

int try_to_add_location_directive(locationConfig &curr_location, std::string directive, std::vector<std::string> values)
{
    std::cout << "dirrective is " << directive << std::endl;
    if (directive == "root")
        curr_location.root = values[0];
    else if (directive == "index")
        curr_location.index = values;
    else if (directive == "client_max_body_size")
    {
        curr_location.has_client_max_body_size = true;
        {
            size_t result;
            if (parse_size(values[0], result) == true)
                curr_location.client_max_body_size = result;
            else
                return -1;
        }
    }
    else if (directive == "error_page")
        curr_location.error_pages[atoi(values[0].c_str())] = values[1];
    else if (directive == "autoindex")
    {
        {
            if (values[0] == "on")
                curr_location.autoindex = 1;
            else if (values[0] == "off")
            {
                curr_location.autoindex = 0;
            }
            else if (values[0] == "")
                curr_location.autoindex = -1;
            else
                return -1;
        }
    }
    else if (directive == "allow_methods")
    {
        if (check_method_valid(values))
        {
            std::cout << "allowed methods ok" << std::endl;
            curr_location.allow_methods = values;
        }
        else
        {
            std::cout << "allowed methods syntax error" << std::endl;
            return -1;
        }
    }
    else if (directive == "upload_store")
        curr_location.upload_store = values[0];
    else if (directive == "cgi_pass")
        curr_location.cgi_pass[values[0]] = values[1];
    else if (directive == "return")
    {
        curr_location.redirect.first = atoi(values[0].c_str());
        curr_location.redirect.second = values[1];
    }
    else
    {
        std::cout << "error" << std::endl;
        return -1;
    }
    return 0;
}

// printer test functions
void print_strings(const std::vector<std::string> &values)
{
    for (std::vector<std::string>::const_iterator it = values.begin(); it != values.end(); ++it)
        std::cout << " " << *it;
    std::cout << std::endl;
}

void print_error_pages(const std::map<int, std::string> &pages)
{
    for (std::map<int, std::string>::const_iterator it = pages.begin(); it != pages.end(); ++it)
        std::cout << "    " << it->first << " -> " << it->second << std::endl;
}

void print_location_config(const locationConfig &location)
{
    std::cout << "  Location " << location.route << std::endl;
    std::cout << "    root: " << location.root << std::endl;
    std::cout << "    index:";
    print_strings(location.index);
    std::cout << "    autoindex: " << location.autoindex << std::endl;
    std::cout << "    client_max_body_size: " << location.client_max_body_size << std::endl;
    std::cout << "    allow_methods:";
    print_strings(location.allow_methods);
    std::cout << "    upload_store: " << location.upload_store << std::endl;
    for (std::map<std::string, std::string>::const_iterator it = location.cgi_pass.begin(); it != location.cgi_pass.end(); ++it)
        std::cout << "    cgi_pass: " << it->first << " -> " << it->second << std::endl;
    std::cout << "    redirect: " << location.redirect.first << " -> " << location.redirect.second << std::endl;
    std::cout << "    error_page:" << std::endl;
    print_error_pages(location.error_pages);
}

void print_server_configs(const std::vector<serverConfig> &servers)
{
    for (std::vector<serverConfig>::const_iterator it = servers.begin(); it != servers.end(); ++it)
    {
        std::cout << "Server " << (it - servers.begin() + 1) << std::endl;
        std::cout << "  host: " << it->host << std::endl;
        std::cout << "  port: " << it->port << std::endl;
        std::cout << "  server_name:";
        print_strings(it->server_names);
        std::cout << "  root: " << it->root << std::endl;
        std::cout << "  index:";
        print_strings(it->index);
        std::cout << "  autoindex: " << it->autoindex << std::endl;
        std::cout << "  client_max_body_size: " << it->client_max_body_size << std::endl;
        std::cout << "  error_page:" << std::endl;
        print_error_pages(it->error_pages);
        for (std::vector<locationConfig>::const_iterator location = it->locations.begin(); location != it->locations.end(); ++location)
            print_location_config(*location);
    }
}

std::vector<std::string> file2tokens(std::ifstream &file)
{
    std::vector<std::string> tokens;
    char ch;
    std::string tmp;
    while (file.get(ch))
    {

        // skip spaces
        if (ft_isspace(ch))
            continue;
        // skip comments
        if (ch == '#')
        { // keep i++ until see \n
          // std::cout << "Collecting comments..........." << std::endl;
            // read next one ;
            while (file.get(ch))
            {

                std::cout << ch; // Or whatever
                if (ch == '\n')
                    break;
            }
            continue;
        }
        // collect as tokens
        if (ch == '{' || ch == '}' || ch == ';')
        {
            // std::cout << "tokens: " << ch << std::endl;
            tokens.push_back(std::string() + ch);
            continue;
        }
        // collect words
        else
        { // Start recording characters into a temporary string until i hits whitespace, #, or one of those three symbols ({, }, ;).
          // Push that temporary string into your vector.
            tmp = "";
            tmp += ch;
            // std::cout << "collecting tokens....." << std::endl;
            while (file.get(ch))
            {
                if (ft_isspace(ch))
                {
                    tokens.push_back(tmp);
                    // std::cout << "tmp is: " << tmp << std::endl;
                    break;
                }
                else if (ft_istoken(ch))
                {
                    tokens.push_back(tmp);
                    tokens.push_back(std::string() + ch);
                    break;
                }
                else
                    tmp += ch;
            }
        }
    }
    return tokens;
}

std::vector<serverConfig> parseServerconfig(std::string config_file_path)
{

    // std::ifstream file("./config/correct_config_exmaple");
    std::ifstream file(config_file_path.c_str());
    if (!file)
    {
        std::cout << "Unable to open file";
        throw errno;
    }
    std::stack<char> s;
    std::vector<std::string> tokens = file2tokens(file);
    // char ch;
    std::string serverToken = "server";
    std::string locationToken = "location";
    // Read the file character by character
    std::string tmp;

    // std::unordered_map<std::string, std::vector<std::string>> data;
    std::vector<serverConfig> server_configs;
    std::vector<locationConfig> location_configs;
    std::vector<std::string> values;

    std::cout << std::endl;
    std::cout << "\n-------end !--------" << std::endl;

    // Iterating using iterators
    // for (auto it = tokens.begin(); it != tokens.end(); ++it)
    for (size_t i = 0; i < tokens.size(); ++i)
    {
        std::cout << tokens[i] << " ";
    }

    std::cout << "----------tokens all collected---------------" << std::endl;

    status collect_status = OUTSIDE;
    serverConfig current_server_config;
    locationConfig current_location_config;

    // iterate to collect serverconfig and location configs
    for (std::vector<std::string>::const_iterator it = tokens.begin(); it != tokens.end(); ++it)
    {
        if (collect_status == OUTSIDE)
        // outside any block, only valid word to expect is server
        // if anything else, throw error m
        // once see server, expect { and switch state to in_server
        {
            if (*it == serverToken)
            {
                it++;
                if (*it == "{")
                {
                    current_server_config = serverConfig();
                    collect_status = IN_SERVER;
                    // createa a serverconfig object;
                }
                else
                    throw errno;
            }
            else
                throw errno;
        }
        else if (collect_status == IN_SERVER)
        {
            if (*it == "location")
            {
                // exepct a path, and then {, then switch state to IN_LOCATION
                it++;
                if (ft_ispath(*it))
                {
                    it++;
                    if ((*it) == "{")
                    {
                        std::cout << "in location !!!" << std::endl;
                        current_location_config = locationConfig();
                        current_location_config.route = *(it - 1);
                        collect_status = IN_LOCATION;
                        // createa a serverconfig obhect;
                        // continue;
                    }
                    else
                        throw errno;
                }
                else
                    throw errno;
            }
            else if (*it == "}")
            {

                std::cout << "the server block just ended" << std::endl;
                // 把 server 的默认配置继承给未单独配置的 location
                for (size_t i = 0; i < current_server_config.locations.size(); i++)
                {
                    locationConfig &loc = current_server_config.locations[i];
                    if (loc.root.empty())
                        loc.root = current_server_config.root;
                    if (loc.index.empty())
                        loc.index = current_server_config.index;
                    if (loc.autoindex == -1)
                        loc.autoindex = current_server_config.autoindex;
                    if (loc.has_client_max_body_size == false)
                        loc.client_max_body_size = current_server_config.client_max_body_size;

                    // error pages
                    // std::map<int, std::string> error_pages;
                    for (std::map<int, std::string>::const_iterator it = current_server_config.error_pages.begin(); it != current_server_config.error_pages.end(); ++it)
                    {
                        if (loc.error_pages.find(it->first) == loc.error_pages.end())
                            loc.error_pages[it->first] = it->second;
                    }
                }
                //  save ServerConfig object to vector,
                server_configs.push_back(current_server_config);
                collect_status = OUTSIDE;
                continue;
            }
            else
            {
                // read word until hit;
                int i = 0;
                while (*(it + i) != ";")
                    i++;
                // std::cout << "try to collect for Server directive  : " << *it << std::endl;
                // i=2;
                std::string new_directive = *it;
                // check if new_directive exsit in server config definition;
                if (directives_allowed.find(new_directive) == directives_allowed.end())
                {
                    std::cout << new_directive << " directive not allowed; " << std::endl;
                    throw errno; // unregnised directive, error
                }
                for (int j = 1; j < i; j++)
                {
                    std::string value = *(it + j);

                    // std::cout << "value is: " << value << std::endl;

                    values.push_back(value);
                    // single_server_config.data = data;
                    // std::cout << "Server directive collected : " << new_directive << ": " << value << std::endl;
                }
                if (try_to_add_server_directive(current_server_config, new_directive, values) == -1)
                    throw errno;
                values.clear();
                it += i;
                // collect_status = IN_SERVER;
                continue;
            }
        }
        else if (collect_status == IN_LOCATION)
        {
            // std::cout << "collect_status == IN_LOCATION " << std::endl;
            if (*it == "}")
            {
                // location block just eneded,
                //  save location config into current serverconfig
                // std::cout << "location block just eneded, !!!" << std::endl;
                current_server_config.locations.push_back(current_location_config);
                collect_status = IN_SERVER;
            }
            else
            { // read words until hit ;
                // save that directive to corrent locationconfig
                // read word until hit;
                // std::cout << "collecting directives for location !!!" << std::endl;
                int i = 0;
                while (*(it + i) != ";")
                    i++;
                // TODO: no ; at the end, throw error.
                std::string new_directive = *it;

                // check if new_directive exsit in server config definition;
                if (directives_allowed.find(new_directive) == directives_allowed.end() && new_directive != "return")
                {
                    // std::cout << new_directive << " location directive not allowed; " << std::endl;
                    throw errno; // unregnised directive, error
                }
                for (int j = 1; j < i; j++)
                {
                    std::string value = *(it + j);
                    // std::cout << "value is: " << value << std::endl;

                    values.push_back(value);
                    // single_server_config.data = data;
                    // std::cout << "location directive collected : " << new_directive << ": " << value << std::endl;
                }
                if (try_to_add_location_directive(current_location_config, new_directive, values) == -1)
                {
                    std::cout << "add current loc directive error " << std::endl;
                    throw errno;
                }
                values.clear();
                it += i;
                collect_status = IN_LOCATION;
            }
        }
    }
    return server_configs;
}

// int main(int ac, char **av)
// {
//     // read file

//     // find all server block
//     //  create a list of server objects;
//     // 1. check for closed bracket for server
//     // if yes, try to parse each line ; if no, return configfile error ;
//     // 2. try to check of each line in server block ends with; if yes,  split by spaces, save to ServerConfig structure, if no, return configerror;
//     // 3. if a line starts with location, try to treat it as location block
//     // check if there is path after location
//     // then check open and close bracket like we did before for checking server brackets,
//     // then check each line ends with ; and split each line in location part with space, as we did for server.
//     // save to the a vectors of LocationConfigs,
//     // finally i got a full serverconfig,
//     // then i look to search another server block.
//     // seems i need to user recursive somewhere ...
//     std::vector<serverConfig> server_configs = parseServerconfig("./config/correct_config_exmaple");

//     print_server_configs(server_configs);

//     if (OUTSIDE == true)
//         return 1;
// }