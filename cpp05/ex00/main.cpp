#include "Bureaucrat.hpp"

int main() {
    try {
        Bureaucrat b1("Alice", 2);
        std::cout << b1 << std::endl;

        b1.incrementGrade();
        std::cout << "After increment: " << b1 << std::endl;

        b1.incrementGrade();
    } catch (std::exception &e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }

    std::cout << "--------------------------------" << std::endl;

    try {
        Bureaucrat b2("Bob", 149);
        std::cout << b2 << std::endl;

        b2.decrementGrade();
        std::cout << "After decrement: " << b2 << std::endl;

        b2.decrementGrade();
    } catch (std::exception &e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }

    std::cout << "--------------------------------" << std::endl;

    try {
        Bureaucrat b3("Charlie", 151);
    } catch (std::exception &e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }

    std::cout << "--------------------------------" << std::endl;
    
    try {
        Bureaucrat jane("Jane", 5);
        std::cout << jane << std::endl;

        while (jane.getGrade() > 1) {
            jane.incrementGrade();
            std::cout << "After increment: " << jane << std::endl;
        }

        jane.incrementGrade();
    } 
    catch (std::exception &e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }

    return 0;
}
