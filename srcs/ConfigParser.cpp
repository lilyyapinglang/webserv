#include "../includes/Config.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <stack>
#include <string>
#include <unordered_map>

enum status
{
    OUTSIDE = true,
    IN_SERVER = false,
    IN_LOCATION = false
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

    std::unordered_map<std::string, std::vector<std::string>> data;
    std::vector<serverConfig> server_configs;
    std::vector<locationConfig> location_configs;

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

    status collect_status = OUTSIDE;
    serverConfig single_server_config;
    // iterate to collect serverconfig and location configs
    for (auto it = tokens.begin(); it != tokens.end(); ++it)
    {
        if (collect_status == OUTSIDE)
        {
            if (*it == searchServer)
            {
                it++;
                if (*it == "{")
                    collect_status = IN_SERVER;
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
                if (ft_ispath(*it) && (*it++) == "{")
                    collect_status = IN_LOCATION;
                else
                    return -1;
            }
            else if (*it == "}")
            {
                // server block ended
                //  save ServerConfig object to vector,
                server_configs.push_back(single_server_config);
                collect_status = OUTSIDE;
            }
            else
            {
                // read word until hit;
                int i = 0;
                while (*it != ";")
                    i++;
                for (int j = 1; j < i; j++)
                {
                    data[*it].push_back(*(it + j));
                    single_server_config.data = data;
                }
                collect_status = IN_SERVER;
            }
        }
        else if (collect_status == IN_LOCATION)
        {
            if (*it == "}")
            {
                // location block eneded,
                //  save location config into current serverconfig
                collect_status = IN_SERVER;
            }
            else
            { // read words until hit ;
                // save that directive to corrent locationconfig
                collect_status = IN_LOCATION;
            }
        }
    }

    if (OUTSIDE == true)
        return 1;
}