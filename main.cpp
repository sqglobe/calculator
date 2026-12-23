#include <iostream>

int main()
{
    int lhs, rhs;
    char op;
    while (std::cin >> lhs >> op >> rhs)
    {
        switch (op)
        {
        case '+':
            std::cout << "=" << lhs + rhs << '\n';
            break;
        case '*':
            std::cout << "=" << lhs * rhs << '\n';
            break;
        case '-':
            std::cout << "=" << lhs - rhs << '\n';
            break;
        case '/':
            if (rhs == 0)
            {
                std::cout << "Divider can't be 0\n";
            }
            else
            {
                std::cout << "=" << lhs / rhs << '\n';
            }
            break;
        default:
            std::cout << "wrong operator\n";
        }
    }

    std::cout << "program finished\n";

    return 0;
}