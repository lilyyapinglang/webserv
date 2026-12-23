#include "../includes/Interface.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdio>
#include <algorithm>
#include "../includes/Config.hpp"

#include "../includes/Response.hpp"

/*
You need at least the GET, POST, and DELETE methods.
*/

// Function to split a string into tokens based on a
// delimiter
void splitString(std::string &input, char delimiter,
                 std::string arr[], int &index)
{
    // Creating an input string stream from the input string
    std::istringstream stream(input);

    // Temporary string to store each token
    std::string token;

    // Read tokens from the string stream separated by the
    // delimiter
    while (getline(stream, token, delimiter))
    {
        // Add the token to the array
        arr[index++] = token;
    }
}

/*
get example asks for the resource at example.com/contact

GET /contact HTTP/1.1
Host: example.com
User-Agent: curl/8.6.0
Accept: */
/*

*/

std::string read_file2str(std::string filePath)
{
    // Open the file using ifstream
    std::ifstream file(filePath.c_str(), std::ifstream::in);

    // confirm file opening
    if (!file.is_open())
    {
        // print error message and return
        std::cerr << "Failed to open file: " << filePath << std::endl;

        return "";
    }

    // Read the file line by line into a string
    std::string line;
    while (getline(file, line))
    {
        std::cout << line << std::endl;
    }

    // Close the file
    file.close();
    return line;
}
