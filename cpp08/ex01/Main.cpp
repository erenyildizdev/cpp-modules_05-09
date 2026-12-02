#include <iostream>
#include "Span.hpp"
#include <cstdlib>
#include <ctime>
#include <vector>
#include <fstream>

int main() {
    Span sp = Span(5);

    sp.addNumber(6);
    sp.addNumber(5);
    sp.addNumber(17);
    sp.addNumber(9);
    sp.addNumber(11);

    std::cout << "Shortest span: " << sp.shortestSpan() << std::endl;
    std::cout << "Longest span: " << sp.longestSpan() << std::endl;

    Span bigSpan(10000);
    std::vector<int> large;
    std::ofstream outfile("random_numbers.txt");

    if (!outfile) {
        std::cerr << "Dosya açılamadı!" << std::endl;
        return 1;
    }

    std::srand(std::time(NULL));

    for (int i = 0; i < 10000; ++i) {
        int num = std::rand();
        large.push_back(num);
        outfile << num << std::endl;
    }

    outfile.close();

    bigSpan.addRange(large.begin(), large.end());
    std::cout << "Big Shortest: " << bigSpan.shortestSpan() << std::endl;
    std::cout << "Big Longest : " << bigSpan.longestSpan() << std::endl;
    std::cout << "Big Span OK, size = 10000" << std::endl;

    return 0;
}
