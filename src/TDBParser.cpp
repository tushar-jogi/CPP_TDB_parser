// src/TDBParser.cpp
#include "TDBParser.h"
#include <sstream>
#include <algorithm>
#include <cctype>
#include <stdexcept>

static std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n");
    return str.substr(first, last - first + 1);
}

void TDBParser::parse(std::istream& input) {
    std::string line;
    std::string buffer;
    while (std::getline(input, line)) {
        auto comment_pos = line.find("$");
        if (comment_pos != std::string::npos) {
            line = line.substr(0, comment_pos);
        }
        line = trim(line);
        if (line.empty()) continue;

        buffer += " " + line;
        if (!buffer.empty() && buffer.back() == '!') {
            line.pop_back();
            parseLine(trim(buffer));
            buffer.clear();
        }
    }
}

void TDBParser::parseLine(const std::string& line) {
    std::istringstream iss(line);
    std::string keyword;
    iss >> keyword;

    std::vector<std::string> matches = TDB::expand_keyword(TDB::KEYWORDS, keyword);
    if (matches.empty()) return;

    std::string command = matches[0];
    std::string content = trim(line.substr(keyword.length()));

    if (command == "ELEMENT") {
        parseElement(content);
    } else if (command == "FUNCTION") {
        parseFunction(content);
    } else if (command == "SPECIES") {
        parseSpecies(content);
    } else if (command == "PHASE") {
        parsePhase(content);
    } else if (command == "CONSTITUENT") {
        parseConstituent(content);
    } else if (command == "PARAMETER") {
        parseParameter(content);
    }
}

void TDBParser::parseElement(const std::string& content) {
    std::istringstream iss(content);
    std::string sym, ref_phase;
    double mass, h, s;
    iss >> sym >> ref_phase >> mass >> h >> s;
    elements.push_back({sym, ref_phase, mass, h, s});
}

void TDBParser::parseFunction(const std::string& content) {
    std::istringstream iss(content);
    std::string name;
    iss >> name;
    std::string expr_str = trim(content.substr(name.length()));
    functions.push_back({name, Expr::ExpressionParser::parse(expr_str, true)});
}

void TDBParser::parseSpecies(const std::string& content) {
    std::istringstream iss(content);
    std::string name, formula;
    iss >> name >> formula;
    auto parsed = ChemicalFormulaParser::parse(formula);
    species.push_back({name, parsed.elements, parsed.charge});
}

void TDBParser::parsePhase(const std::string& content) {
    std::istringstream iss(content);
    std::string name, discard_percent;
    int n_subl;
    double ratio;
    iss >> name >> discard_percent >> n_subl;
    std::vector<double> ratios;
    for (int i = 0; i < n_subl; ++i) {
        iss >> ratio;
        ratios.push_back(ratio);
    }
    PhaseEntry phase{name, ratios};
    phases.push_back(phase);
}

void TDBParser::parseConstituent(const std::string& content) {
    size_t colon1 = content.find(":");
    size_t colon2 = content.rfind(":");
    if (colon1 == std::string::npos || colon2 == std::string::npos || colon2 <= colon1) return;
    std::string name = trim(content.substr(0, colon1));
    std::string inner = content.substr(colon1 + 1, colon2 - colon1 - 1);

    std::vector<std::vector<std::string>> constituents;
    std::stringstream ss(inner);
    std::string subl;
    while (std::getline(ss, subl, ':')) {
        std::vector<std::string> species;
        std::stringstream subs(subl);
        std::string sp;
        while (std::getline(subs, sp, ',')) {
            std::string clean_sp = trim(sp);
            clean_sp.erase(std::remove(clean_sp.begin(), clean_sp.end(), '%'), clean_sp.end());
            species.push_back(clean_sp);
        }
        constituents.push_back(species);
    }

    for (auto& phase : phases) {
        if (phase.name == name) {
            phase.constituents = constituents;
            break;
        }
    }
}

void TDBParser::parseParameter(const std::string& content) {
    size_t open = content.find('(');
    size_t close = content.find(')');
    if (open == std::string::npos || close == std::string::npos) return;

    std::string header = trim(content.substr(0, open));
    std::istringstream hss(header);
    std::string type;
    hss >> type;

    std::string meta = content.substr(open + 1, close - open - 1);
    std::istringstream mss(meta);
    std::string phase;
    getline(mss, phase, ',');
    std::string constituents_raw;
    getline(mss, constituents_raw, ';');
    std::string order_str;
    getline(mss, order_str);

    std::vector<std::vector<std::string>> constituents;
    std::stringstream ss(constituents_raw);
    std::string subl;
    while (std::getline(ss, subl, ':')) {
        std::vector<std::string> items;
        std::stringstream subs(subl);
        std::string item;
        while (std::getline(subs, item, ',')) {
            items.push_back(trim(item));
        }
        constituents.push_back(items);
    }

    std::string expr = trim(content.substr(close + 1));
    int order = order_str.empty() ? 0 : std::stoi(order_str);

    parameters.push_back({type, phase, constituents, order, Expr::ExpressionParser::parse(expr, true)});
}

const std::vector<ElementEntry>& TDBParser::getElements() const {
    return elements;
}

const std::vector<FunctionEntry>& TDBParser::getFunctions() const {
    return functions;
}

const std::vector<SpeciesEntry>& TDBParser::getSpecies() const {
    return species;
}

const std::vector<PhaseEntry>& TDBParser::getPhases() const {
    return phases;
}

const std::vector<ParameterEntry>& TDBParser::getParameters() const {
    return parameters;
}
