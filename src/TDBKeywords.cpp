// src/TDBKeywords.cpp
#include "TDBKeywords.h"
#include <algorithm>
#include <regex>

namespace TDB {

const std::unordered_set<std::string> KEYWORDS = {
    "ELEMENT", "SPECIES", "PHASE", "CONSTITUENT", "FUNCTION", "PARAMETER",
    "TYPE_DEFINITION", "DEFINE_SYSTEM_DEFAULT", "DEFAULT_COMMAND", "DATABASE_INFO",
    "TEMPERATURE_LIMITS", "ASSESSSED_SYSTEMS", "REFERENCE_FILE", "LIST_OF_REFERENCES",
    "ADD_REFERENCES", "VERSION_DATE", "ZEROVOLUME_SPECIES", "DIFFUSION"
};

const std::unordered_set<std::string> PARAMETER_TYPES = {
    "G", "L", "TC", "NT", "BMAGN", "GD", "THETA", "V0", "VA", "VC", "VK", "VISC",
    "ELRS", "THCD", "SIGM", "XI", "MQ", "MF", "DQ", "DF", "VS"
};

std::vector<std::string> expand_keyword(const std::unordered_set<std::string>& pool, const std::string& candidate) {
    std::vector<std::string> matches;
    std::string pattern = "^";
    for (char c : candidate) {
        if (c == '_') {
            pattern += "[^_\\s]*_";
        } else {
            pattern += std::regex_replace(std::string(1, c), std::regex(R"([.^$|()\[\]{}*+?\\])"), R"(\$&)" );
        }
    }
    pattern += "[^\\s]*$";
    std::regex re(pattern);
    for (const auto& kw : pool) {
        if (std::regex_match(kw, re)) {
            matches.push_back(kw);
        }
    }
    if (matches.empty()) {
        throw std::invalid_argument("expand_keyword: No matches for candidate '" + candidate + "'");
    }
    return matches;
}

} // namespace TDB
