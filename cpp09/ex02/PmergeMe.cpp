#include "PmergeMe.hpp"
#include <iostream>
#include <sstream>
#include <ctime>
#include <stdexcept>
#include <cstdlib>
#include <iomanip>
#include <algorithm>

void PmergeMe::validateInput(char **argv) {
    for (int i = 0; argv[i]; ++i) {
        std::string s(argv[i]);
        for (size_t j = 0; j < s.size(); ++j) {
            if (!isdigit(s[j]))
                throw std::runtime_error("Error");
        }
        int value = std::atoi(argv[i]);
        if (value < 0)
            throw std::runtime_error("Error");
    }
}

void PmergeMe::printSequence(const std::string &label, const std::vector<int>& seq) {
    std::cout << label;
    for (size_t i = 0; i < seq.size(); ++i)
        std::cout << seq[i] << " ";
    std::cout << std::endl;
}

void PmergeMe::printSequence(const std::string &label, const std::deque<int>& seq) {
    std::cout << label;
    for (size_t i = 0; i < seq.size(); ++i)
        std::cout << seq[i] << " ";
    std::cout << std::endl;
}

void mergeInsertSortVectorImpl(std::vector<int>& seq) {
    if (seq.size() <= 1)
        return;
    size_t mid = seq.size() / 2;
    std::vector<int> left(seq.begin(), seq.begin() + mid);
    std::vector<int> right(seq.begin() + mid, seq.end());
    mergeInsertSortVectorImpl(left);
    mergeInsertSortVectorImpl(right);
    std::merge(left.begin(), left.end(), right.begin(), right.end(), seq.begin());
}

void mergeInsertSortDequeImpl(std::deque<int>& seq) {
    if (seq.size() <= 1)
        return;
    size_t mid = seq.size() / 2;
    std::deque<int> left(seq.begin(), seq.begin() + mid);
    std::deque<int> right(seq.begin() + mid, seq.end());
    mergeInsertSortDequeImpl(left);
    mergeInsertSortDequeImpl(right);
    std::merge(left.begin(), left.end(), right.begin(), right.end(), seq.begin());
}

void PmergeMe::mergeInsertSortVector(std::vector<int>& seq) {
    mergeInsertSortVectorImpl(seq);
}

void PmergeMe::mergeInsertSortDeque(std::deque<int>& seq) {
    mergeInsertSortDequeImpl(seq);
}

void PmergeMe::run(char **argv) {
    validateInput(argv);

    std::vector<int> vec;
    std::deque<int> deq;
    for (int i = 0; argv[i]; ++i) {
        int value = std::atoi(argv[i]);
        vec.push_back(value);
        deq.push_back(value);
    }

    printSequence("Before: ", vec);

    clock_t start_vec = clock();
    mergeInsertSortVector(vec);
    clock_t end_vec = clock();

    clock_t start_deq = clock();
    mergeInsertSortDeque(deq);
    clock_t end_deq = clock();

    printSequence("After: ", vec);

    double time_vec = static_cast<double>(end_vec - start_vec) / CLOCKS_PER_SEC * 1e6;
    double time_deq = static_cast<double>(end_deq - start_deq) / CLOCKS_PER_SEC * 1e6;

    std::cout << "Time to process a range of " << vec.size() << " elements with std::vector : ";
    std::cout << std::fixed << std::setprecision(5) << time_vec << " us" << std::endl;

    std::cout << "Time to process a range of " << deq.size() << " elements with std::deque  : ";
    std::cout << std::fixed << std::setprecision(5) << time_deq << " us" << std::endl;
}
