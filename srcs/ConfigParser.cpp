#include "../includes/Config.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <stack>
#include <string>
#include <unordered_map>

enum status
{
    OUTSIDE,
    IN_SERVER,
    IN_LOCATION
};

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

int try_to_add_server_directive(serverConfig curr_server, std::string directive, std::vector<std::string> values)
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
        curr_server.server_name = values;
    else if (directive == "root")
        curr_server.root = values[0];
    else if (directive == "index")
        curr_server.index = values;
    else if (directive == "client_max_body_size")
    {
        std::stringstream stream(values[0]);
        stream >> curr_server.client_max_body_size;
    }
    else if (directive == "error_page")
        curr_server.error_page[atoi(values[0].c_str())] = values[1];
    else if (directive == "error_page")
        curr_server.autoindex = ("on") ? true : false;
    else
        return -1;
    return 0;
}

int try_to_add_location_directive(locationConfig curr_location, std::string directive, std::vector<std::string> values)
{
    if (directive == "root")
        curr_location.root = values[0];
    else if (directive == "index")
        curr_location.index = values;
    else if (directive == "client_max_body_size")
    {
        std::stringstream stream(values[0]);
        stream >> curr_location.client_max_body_size;
    }
    else if (directive == "error_page")
        curr_location.error_page[atoi(values[0].c_str())] = values[1];
    else if (directive == "error_page")
        curr_location.autoindex = ("on") ? true : false;
    else if (directive == "allowed_methods")
        curr_location.allow_methods = values[0], split(' ');
    else if (directive == "upload_store")
        curr_location.upload_store = values[0];
    else if (directive == "cgi_pass")
        curr_location.cgi_pass = values[0];
    else if (directive == "redirect")
        curr_location.redirect[atoi(values[0].c_str())] = values[1];
    else
        return -1;
    return 0;
}

int main(int ac, char **av)
{
    // read file

    // find all server block
    //  create a list of server objects;
    // 1. check for closed bracket for server
    // if yes, try to parse each line ; if no, return configfile error ;
    // 2. try to check of each line in server block ends with; if yes,  split by spaces, save to ServerConfig structure, if no, return configerror;
    // 3. if a line starts with location, try to treat it as location block
    // check if there is path after location
    // then check open and close bracket like we did before for checking server brackets,
    // then check each line ends with ; and split each line in location part with space, as we did for server.
    // save to the a vectors of LocationConfigs,
    // finally i got a full serverconfig,
    // then i look to search another server block.
    // seems i need to user recursive somewhere ...
    std::ifstream file("./config/correct_config_exmaple");
    if (!file)
    {
        std::cout << "Unable to open file";
        return 1;
    }
    std::stack<char> s;
    std::vector<std::string> tokens;
    char ch;
    std::string searchServer = "server";
    std::string searchLocation = "location";
    // Read the file character by character
    std::string tmp;

    // std::unordered_map<std::string, std::vector<std::string>> data;
    std::vector<serverConfig> server_configs;
    std::vector<locationConfig> location_configs;
    std::vector<std::string> values;

    while (file.get(ch))
    {

        // skip spaces
        if (ft_isspace(ch))
            continue;
        // skip comments
        if (ch == '#')
        { // keep i++ until see \n
            std::cout << "Collecting comments..........." << std::endl;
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
            std::cout << "tokens: " << ch << std::endl;
            tokens.push_back(std::string() + ch);
            continue;
        }
        // collect words
        else
        { // Start recording characters into a temporary string until i hits whitespace, #, or one of those three symbols ({, }, ;).
          // Push that temporary string into your vector.
            tmp = "";
            tmp += ch;
            // std::cout << "1111 tmp is: " << tmp << std::endl;
            std::cout << "collecting tokens....." << std::endl;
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

    std::cout << "end !\n";

    // Iterating using iterators
    for (auto it = tokens.begin(); it != tokens.end(); ++it)
    {
        std::cout << *it << " ";
    }

    std::cout << std::endl;

    status collect_status = OUTSIDE;
    serverConfig current_server_config;
    locationConfig current_location_config;
    // iterate to collect serverconfig and location configs
    for (auto it = tokens.begin(); it != tokens.end(); ++it)
    {
        if (collect_status == OUTSIDE)
        // outside any block, only valid workd to expect is server
        // if anything else, throw error m
        // once see server, expect { and switch state to in_server
        {
            if (*it == searchServer)
            {
                it++;
                if (*it == "{")
                {
                    collect_status = IN_SERVER;
                    // createa a serverconfig obhect;
                }
                else
                    return -1;
            }
            else
                return -1;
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
                        collect_status = IN_LOCATION;
                        // createa a serverconfig obhect;
                        continue;
                    }
                    else
                        return -1;
                }
                else
                    return -1;
            }
            else if (*it == "}")
            {
                std::cout << "the server block just ended" << std::endl;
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
                    return -1; // unregnised directive, error
                }
                for (int j = 1; j < i; j++)
                {
                    std::string value = *(it + j);
                    // std::cout << "value is: " << value << std::endl;

                    values.push_back(value);
                    // single_server_config.data = data;
                    std::cout << "Server directive collected : " << new_directive << ": " << value << std::endl;
                }
                if (try_to_add_server_directive(current_server_config, new_directive, values) == -1)
                    return -1;
                it += i;
                // collect_status = IN_SERVER;
                continue;
            }
        }
        else if (collect_status == IN_LOCATION)
        {
            std::cout << "collect_status == IN_LOCATION " << std::endl;
            if (*it == "}")
            {
                // location block just eneded,
                //  save location config into current serverconfig
                std::cout << "location block just eneded, !!!" << std::endl;
                collect_status = IN_SERVER;
            }
            else
            { // read words until hit ;
                // save that directive to corrent locationconfig
                // read word until hit;
                std::cout << "collecting directives for location !!!" << std::endl;
                int i = 0;
                while (*(it + i) != ";")
                    i++;
                // std::cout << "try to collect for Server directive  : " << *it << std::endl;
                // i=2;
                std::string new_directive = *it;
                // check if new_directive exsit in server config definition;
                if (directives_allowed.find(new_directive) == directives_allowed.end())
                {
                    std::cout << new_directive << " location directive not allowed; " << std::endl;
                    return -1; // unregnised directive, error
                }
                for (int j = 1; j < i; j++)
                {
                    std::string value = *(it + j);
                    // std::cout << "value is: " << value << std::endl;

                    values.push_back(value);
                    // single_server_config.data = data;
                    std::cout << "location directive collected : " << new_directive << ": " << value << std::endl;
                }
                if (try_to_add_location_directive(current_location_config, new_directive, values) == -1)
                    return -1;
                it += i;
                collect_status = IN_LOCATION;
            }
        }
    }

    if (OUTSIDE == true)
        return 1;
}