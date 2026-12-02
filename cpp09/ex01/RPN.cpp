#include "RPN.hpp"
#include <sstream>
#include <iostream>
#include <cstdlib>

int RPN::evaluate(const std::string& expression) {
    std::stack<int> stack;
    std::istringstream ss(expression);
    std::string token;

    while (ss >> token) {
        if (token.length() == 1 && std::isdigit(token[0])) {
            stack.push(token[0] - '0');
        } else if (token == "+" || token == "-" || token == "*" || token == "/") {
            if (stack.size() < 2)
                throw std::runtime_error("Error: insufficient operands");
            int b = stack.top(); stack.pop();
            int a = stack.top(); stack.pop();

            if (token == "+")
                stack.push(a + b);
            else if (token == "-")
                stack.push(a - b);
            else if (token == "*")
                stack.push(a * b);
            else if (token == "/") {
                if (b == 0)
                    throw std::runtime_error("Error: division by zero");
                stack.push(a / b);
            }
        } else {
            throw std::runtime_error("Error: invalid token");
        }
    }

    if (stack.size() != 1)
        throw std::runtime_error("Error: malformed expression");

    return stack.top();
}
