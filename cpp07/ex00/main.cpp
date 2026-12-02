#include <iostream>
#include <string>
#include "WhatEver.hpp"

struct Point {
	int x;

	bool operator<(const Point& other) const {
		return x < other.x;
	}

	bool operator>(const Point& other) const {
		return x > other.x;
	}
};

std::ostream& operator<<(std::ostream& os, const Point& p) {
	os << "Point(" << p.x << ")";
	return os;
}

int main() {
	Point p1 = {5};
	Point p2 = {10};

	std::cout << "Before swap: p1 = " << p1 << ", p2 = " << p2 << std::endl;
	::swap(p1, p2);
	std::cout << "After swap:  p1 = " << p1 << ", p2 = " << p2 << std::endl;

	std::cout << "min(p1, p2) = " << ::min(p1, p2) << std::endl;
	std::cout << "max(p1, p2) = " << ::max(p1, p2) << std::endl;

	return 0;
}
