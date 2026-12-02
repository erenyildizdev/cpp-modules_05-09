#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include "Identify.hpp"
#include <iostream>

int main() {
    Base* obj = generate();

    std::cout << "Pointer: ";
    identify(obj);

    std::cout << "Reference: ";
    identify(*obj);

    delete obj;
    return 0;
}
