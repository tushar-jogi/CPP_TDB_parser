// src/ChemicalFormulaParser.cpp
#include "ChemicalFormulaParser.h"
#include <regex>
#include <cctype>
#include <sstream>
#include <stdexcept>

ChemicalFormulaResult ChemicalFormulaParser::parse(const std::string& formula) {
    ChemicalFormulaResult result;
    std::regex element_pattern("([A-Z][a-z]?)([0-9]*\\.?[0-9]*(?:/[0-9]+)?)");
    std::regex charge_pattern("/([+-]?[0-9]+)");
    std::smatch match;
    std::string::const_iterator it = formula.begin();
    std::string::const_iterator end = formula.end();

    // First, find all element-amount pairs
    while (std::regex_search(it, end, match, element_pattern)) {
        std::string symbol = match[1];
        std::string amount_str = match[2];
        double amount = 1.0;

        if (!amount_str.empty()){
          if (amount_str.find('/') != std::string::npos){
            auto slash_pos = amount_str.find('/');
            double numerator = std::stod(amount_str.substr(0, slash_pos));
            double denominator = std::stod(amount_str.substr(slash_pos + 1));
            amount = numerator / denominator;
          } else {
            amount = std::stod(amount_str);
          }
        }

        result.elements.push_back({symbol, amount});
        it = match.suffix().first;
    }

    // Find charge, if any
    std::smatch charge_match;
    if (std::regex_search(formula, charge_match, charge_pattern)) {
        result.charge = std::stoi(charge_match[1]);
    } else {
        result.charge = 0;
    }

    return result;
}

