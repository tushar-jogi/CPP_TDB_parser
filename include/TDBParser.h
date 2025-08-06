#ifndef TDB_PARSER_H
#define TDB_PARSER_H

#include <string>
#include <vector>
#include <istream>

#include "ChemicalFormulaParser.h"
#include "TDBKeywords.h"
#include "ExpressionParser.h"

struct ElementEntry {
    std::string symbol;
    std::string ref_phase;
    double mass;
    double H298;
    double S298;
};

struct SpeciesEntry {
    std::string name;
    std::vector<ElementAmount> composition;
    int charge;
};

struct PhaseEntry {
    std::string name;
    std::vector<double> site_ratios;
    std::vector<std::vector<std::string>> constituents;
};

struct ParameterEntry {
    std::string type;
    std::string phase;
    std::vector<std::vector<std::string>> constituents;
    int order;
    std::vector<Expr::ExpressionPiece> expression_pieces;
};

struct FunctionEntry {
    std::string name;
    std::vector<Expr::ExpressionPiece> expression_pieces;
};

class TDBParser {
public:
    void parse(std::istream& input);

    const std::vector<ElementEntry>& getElements() const;
    const std::vector<SpeciesEntry>& getSpecies() const;
    const std::vector<PhaseEntry>& getPhases() const;
    const std::vector<FunctionEntry>& getFunctions() const;
    const std::vector<ParameterEntry>& getParameters() const;

private:
    void parseLine(const std::string& line);
    void parseElement(const std::string& content);
    void parseFunction(const std::string& content);
    void parseSpecies(const std::string& content);
    void parsePhase(const std::string& content);
    void parseConstituent(const std::string& content);
    void parseParameter(const std::string& content);

    std::vector<ElementEntry> elements;
    std::vector<SpeciesEntry> species;
    std::vector<PhaseEntry> phases;
    std::vector<FunctionEntry> functions;
    std::vector<ParameterEntry> parameters;
};

#endif // TDB_PARSER_H

