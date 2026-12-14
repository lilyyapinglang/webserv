#include "../includes/Config.hpp"

#include <iostream>
#include <fstream>
#include <sstream>

int main(int ac, char **av)
{
    // read file

    // find all server block
    //  create a list of server objects;

    // Source - https://stackoverflow.com/a/31503406
    // Posted by mock_blatt, modified by community. See post 'Timeline' for change history
    // Retrieved 2026-12-12, License - CC BY-SA 3.0

    std::ifstream file("./config/correct_config_exmaple");
    std::string line;           // this is the string that we'll be storing the line in
    while (getline(file, line)) // read a line of text from file into our line variable
    {
        size_t pos;
        if ((pos = line.find("server")) != std::string::npos) // if we find our text in line
        {
            std::cout << "found it!\n";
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

            break; // no need to read the other lines
        }
    }

    std::cout << "end !\n";
}