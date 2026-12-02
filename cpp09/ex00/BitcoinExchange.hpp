#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>

class BitcoinExchange {
public:
    static std::map<std::string, float> loadDatabase(const std::string& filename);
    static bool isValidDate(const std::string& date);
    static bool isValidValue(const std::string& value);
    static float getExchangeRate(const std::map<std::string, float>& db, const std::string& date);
};

#endif
