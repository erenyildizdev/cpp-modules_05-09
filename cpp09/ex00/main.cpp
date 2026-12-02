#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <sstream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Error: could not open file." << std::endl;
        return 1;
    }

    std::ifstream input(argv[1]);
    if (!input.is_open()) {
        std::cerr << "Error: could not open file." << std::endl;
        return 1;
    }

    std::map<std::string, float> db = BitcoinExchange::loadDatabase("data.csv");
    std::string line;
    std::getline(input, line);

    while (std::getline(input, line)) {
        std::string date, valueStr;
        std::istringstream ss(line);
        if (!std::getline(ss, date, '|') || !std::getline(ss, valueStr)) {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        date = date.substr(0, date.find_last_not_of(" \t") + 1);
        valueStr = valueStr.substr(valueStr.find_first_not_of(" \t"));

        if (!BitcoinExchange::isValidDate(date)) {
            std::cerr << "Error: bad input => " << date << std::endl;
            continue;
        }

        if (!BitcoinExchange::isValidValue(valueStr)) {
            std::cerr << "Error: invalid value => " << valueStr << std::endl;
            continue;
        }

        std::stringstream vs(valueStr);
        float value;
        vs >> value;

        if (vs.fail()) {
            std::cerr << "Error: failed to convert value => " << valueStr << std::endl;
            continue;
        }

        try {
            float rate = BitcoinExchange::getExchangeRate(db, date);
            std::cout << date << " => " << value << " = " << (value * rate) << std::endl;
        } catch (std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }

    return 0;
}
