#include "Intern.hpp"
#include "Bureaucrat.hpp"

int main() {
    Intern  someRandomIntern;
    AForm*  form;

    form = someRandomIntern.makeForm("robotomy request", "Bender");

    if (form) {
        Bureaucrat b("Eren", 1);
        b.signForm(*form);
        b.executeForm(*form);
        delete form;
    }

    someRandomIntern.makeForm("unknown form", "Ghost");

    return 0;
}
