#include <iostream>
#include "MutantStack.hpp"
#include <list>

int main() {
    MutantStack<int> mstack;

    mstack.push(5);
    mstack.push(17);

    std::cout << "Top: " << mstack.top() << std::endl;

    mstack.pop();

    std::cout << "Size after pop: " << mstack.size() << std::endl;

    mstack.push(3);
    mstack.push(5);
    mstack.push(737);
    mstack.push(0);

    MutantStack<int>::iterator it = mstack.begin();
    MutantStack<int>::iterator ite = mstack.end();

    std::cout << "Stack content:" << std::endl;
    while (it != ite) {
        std::cout << *it << std::endl;
        ++it;
    }

    std::stack<int> s(mstack);


    std::list<int> l;
    l.push_back(5);
    l.push_back(17);
    l.pop_back();
    l.push_back(3);
    l.push_back(5);
    l.push_back(737);
    l.push_back(0);

    std::cout << "List content:" << std::endl;
    for (std::list<int>::iterator lit = l.begin(); lit != l.end(); ++lit)
        std::cout << *lit << std::endl;

    return 0;
}
