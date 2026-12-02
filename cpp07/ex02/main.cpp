#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include "Array.hpp"

#define MAX_VAL 10

void printSeparator() {
    std::cout << "----------------------------------------" << std::endl;
}

int main() {
    std::srand(std::time(NULL));

    Array<int> emptyArray;
    std::cout << "emptyArray.size(): " << emptyArray.size() << std::endl;

    Array<int> numbers(MAX_VAL);
    std::cout << "numbers.size(): " << numbers.size() << std::endl;

    std::cout << "Assigning values to numbers array..." << std::endl;
    for (int i = 0; i < MAX_VAL; i++) {
        numbers[i] = std::rand() % 100;
    }

    std::cout << "Values in numbers array:" << std::endl;
    for (int i = 0; i < MAX_VAL; i++) {
        std::cout << numbers[i] << " ";
    }
    std::cout << std::endl;

    printSeparator();

    Array<int> copyArray(numbers);
    std::cout << "Copy constructed array:" << std::endl;
    for (int i = 0; i < MAX_VAL; i++) {
        std::cout << copyArray[i] << " ";
    }
    std::cout << std::endl;

    Array<int> assignedArray;
    assignedArray = numbers;
    std::cout << "Assigned array:" << std::endl;
    for (int i = 0; i < MAX_VAL; i++) {
        std::cout << assignedArray[i] << " ";
    }
    std::cout << std::endl;

    printSeparator();

    copyArray[0] = 999;
    std::cout << "copyArray[0] = 999" << std::endl;
    std::cout << "numbers[0]: " << numbers[0] << " (should be unchanged)" << std::endl;

    printSeparator();

    try {
        std::cout << "Accessing numbers[-1]..." << std::endl;
        std::cout << numbers[-1] << std::endl;
    } catch (std::exception& e) {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }

    try {
        std::cout << "Accessing numbers[MAX_VAL]..." << std::endl;
        std::cout << numbers[MAX_VAL] << std::endl;
    } catch (std::exception& e) {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }

    printSeparator();

    Array<std::string> words(3);
    words[0] = "hello";
    words[1] = "template";
    words[2] = "world";

    std::cout << "String array:" << std::endl;
    for (size_t i = 0; i < words.size(); i++) {
        std::cout << words[i] << " ";
    }
    std::cout << std::endl;

    printSeparator();

    std::cout << "All tests completed." << std::endl;
    return 0;
}
