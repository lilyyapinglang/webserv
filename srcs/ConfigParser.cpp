#include "../includes/Config.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <stack>

enum location
{
    OUTSIDE = true,
    IN_SERVER = false,
    IN_LOCATION = false
};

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
    std::string searchWord1 = "server";
    std::string searchWord2 = "location";
    // Read the file character by character
    std::string tmp;
    while (file.get(ch))
    {
        std::cout << ch; // Or whatever
        if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r')
            continue;
        else if (ch == '#')
        { // keep i++ until see \n
        }
        else if (ch == '{' || ch == '}' || ch == ';')
        {
            tokens.push_back(dynamic_cast<std::string>(ch));
        }
        else
        { // Start recording characters into a temporary string until i hits whitespace, #, or one of those three symbols ({, }, ;).
          // Push that temporary string into your vector.
        }
    }
    std::cout << "end !\n";
}