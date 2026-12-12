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
        if (line.find("server") != std::string::npos) // if we find our text in line
        {
            std::cout << "found it!\n";
            break; // no need to read the other lines
        }
    }

    std::cout << "end !\n";
}