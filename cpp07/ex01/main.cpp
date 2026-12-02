#include <iostream>
#include "Iter.hpp"

void printInt(const int& x) {
	std::cout << x << " ";
}

void increment(int& x) {
	x += 1;
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
	size_t size = sizeof(arr) / sizeof(arr[0]);

	std::cout << "Original array: ";
	iter(arr, size, printInt);
	std::cout << std::endl;

	iter(arr, size, increment);

	std::cout << "After increment: ";
	iter(arr, size, printInt);
	std::cout << std::endl;

    iter(arr, size, increment);

    std::cout << "After increment: ";
	iter(arr, size, printInt);
	std::cout << std::endl;

	return 0;
}
