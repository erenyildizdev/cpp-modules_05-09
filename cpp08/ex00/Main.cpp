#include <iostream>
#include <vector>
#include <list>
#include "EasyFind.hpp"

int main() {
    std::vector<int> vec;
    for (int i = 0; i < 10; ++i)
        vec.push_back(i * 2);

    try {
        std::vector<int>::iterator it = easyfind(vec, 6);
        std::cout << "Found in vector: " << *it << std::endl;
    } catch (std::exception& e) {
        std::cerr << "Vector: " << e.what() << std::endl;
    }

    std::list<int> lst;
    for (int i = 0; i < 6; ++i)
        lst.push_back(i * 3);

    try {
        std::list<int>::iterator it = easyfind(lst, 9);
        std::cout << "Found in list: " << *it << std::endl;
    } catch (std::exception& e) {
        std::cerr << "List: " << e.what() << std::endl;
    }

    return 0;
}
