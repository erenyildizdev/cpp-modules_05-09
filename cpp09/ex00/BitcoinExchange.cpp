#include "BitcoinExchange.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <cstdlib>

bool BitcoinExchange::isValidDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return false;
    return true;
}

bool BitcoinExchange::isValidValue(const std::string& val) {
    double v;
    std::istringstream ss(val);
    ss >> v;
    return !ss.fail() && v >= 0.0 && v <= 1000.0;
}

std::map<std::string, float> BitcoinExchange::loadDatabase(const std::string& filename) {
    std::ifstream file(filename.c_str());
    std::string line, date, rateStr;
    float rate;
    std::map<std::string, float> db;

    std::getline(file, line);
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::getline(ss, date, ',');
        std::getline(ss, rateStr);
        std::istringstream(rateStr) >> rate;
        db[date] = rate;
    }
    return db;
}

float BitcoinExchange::getExchangeRate(const std::map<std::string, float>& db, const std::string& date) {
    std::map<std::string, float>::const_iterator it = db.lower_bound(date);
    if (it == db.end() || it->first != date) {
        if (it == db.begin())
            throw std::runtime_error("No earlier date found.");
        --it;
    }
    return it->second;
}
