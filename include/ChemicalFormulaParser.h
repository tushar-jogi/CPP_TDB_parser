// include/ChemicalFormulaParser.h
#ifndef CHEMICAL_FORMULA_PARSER_H
#define CHEMICAL_FORMULA_PARSER_H

#include <string>
#include <vector>
#include <utility>

struct ElementAmount {
    std::string symbol;
    double amount;
};

struct ChemicalFormulaResult {
    std::vector<ElementAmount> elements;
    int charge;
};

class ChemicalFormulaParser {
public:
    static ChemicalFormulaResult parse(const std::string& formula);
};

#endif // CHEMICAL_FORMULA_PARSER_H

