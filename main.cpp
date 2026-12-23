#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

class Parser
{
    std::istringstream input_;

    bool consume(char expected)
    {
        input_ >> std::ws;
        if (input_.peek() != expected)
            return false;

        input_.get();
        return true;
    }

    double factor()
    {
        if (consume('('))
        {
            double result = expression();
            if (!consume(')'))
                throw std::runtime_error("Missing ')'");
            return result;
        }

        double value;
        if (!(input_ >> value))
            throw std::runtime_error("Expected a number");

        return value;
    }

    double term()
    {
        double result = factor();

        while (true)
        {
            if (consume('*'))
            {
                result *= factor();
            }
            else if (consume('/'))
            {
                double rhs = factor();
                if (rhs == 0)
                    throw std::runtime_error("Division by zero");
                result /= rhs;
            }
            else
            {
                return result;
            }
        }
    }

    double expression()
    {
        double result = term();

        while (true)
        {
            if (consume('+'))
            {
                result += term();
            }
            else if (consume('-'))
            {
                result -= term();
            }
            else
            {
                return result;
            }
        }
    }

public:
    explicit Parser(const std::string &text)
        : input_(text) {}

    double evaluate()
    {
        double result = expression();

        input_ >> std::ws;
        if (input_.peek() !=
            std::char_traits<char>::eof())
            throw std::runtime_error("Unexpected input");

        return result;
    }
};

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