#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include  "AForm.hpp"
#include <iostream>

int main() {
    std::cout << "===== Shrubbery Form Test =====" << std::endl;
    try {
        Bureaucrat b1("Gardener", 137);
        ShrubberyCreationForm shrub("Home");
        b1.signForm(shrub);
        b1.executeForm(shrub);
    } catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    std::cout << "\n===== Robotomy Form Test =====" << std::endl;
    try {
        Bureaucrat b2("DrillMaster", 45);
        RobotomyRequestForm robot("Bender");
        b2.signForm(robot);
        b2.executeForm(robot);
    } catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    std::cout << "\n===== Presidential Pardon Test =====" << std::endl;
    try {
        Bureaucrat b3("President", 1);
        PresidentialPardonForm pardon("Arthur Dent");
        b3.signForm(pardon);
        b3.executeForm(pardon);
    } catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    std::cout << "\n===== Too Low Grade Test =====" << std::endl;
    try {
        Bureaucrat intern("Intern", 150);
        ShrubberyCreationForm shrub2("Office");
        intern.signForm(shrub2);
        intern.executeForm(shrub2);
    } catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    std::cout << "\n===== Execute Without Sign Test =====" << std::endl;
    try {
        Bureaucrat b4("LazySigner", 1);
        RobotomyRequestForm r("TestSubject");
        b4.executeForm(r);
    } catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}
