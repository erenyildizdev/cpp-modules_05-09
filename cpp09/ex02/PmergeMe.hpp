#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <deque>
#include <string>

class PmergeMe {
public:
    static void run(char **argv);

private:
    static void validateInput(char **argv);
    static void printSequence(const std::string &label, const std::vector<int>& seq);
    static void printSequence(const std::string &label, const std::deque<int>& seq);
    static void mergeInsertSortVector(std::vector<int>& seq);
    static void mergeInsertSortDeque(std::deque<int>& seq);
};

#endif
