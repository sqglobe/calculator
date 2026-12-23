#include <iostream>

#include <stdexcept>
#include "parser.hpp"


int main()
{
    std::string input;
    while (std::getline(std::cin, input))
    {
        try
        {
            std::cout << Parser(input).evaluate() << '\n';
        }
        catch (const std::exception &e)
        {
            std::cerr << "Error: " << e.what() << '\n';
        }
    }

    std::cout << "program finished\n";

    return 0;
}