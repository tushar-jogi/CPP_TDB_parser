// src/ExpressionParser.cpp
#include "ExpressionParser.h"
#include <sstream>
#include <regex>
#include <cctype>
#include <stdexcept>

namespace Expr {

static std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n");
    return str.substr(first, last - first + 1);
}

std::vector<ExpressionPiece> ExpressionParser::parse(const std::string& expr, bool function_mode) {
    std::vector<ExpressionPiece> pieces;

    std::string cleaned_expr = expr;
    cleaned_expr.erase(std::remove(cleaned_expr.begin(), cleaned_expr.end(), '\n'), cleaned_expr.end());

    double current_T_min = -1e10;

    if (function_mode) {
        std::istringstream iss(cleaned_expr);
        std::string tmin_token;
        iss >> tmin_token;
        try {
            current_T_min = std::stod(tmin_token);
            cleaned_expr = cleaned_expr.substr(tmin_token.length());
        } catch (...) {
            throw std::invalid_argument("FUNCTION expression must start with a valid T_min");
        }
    }

    std::regex segment_pattern(R"(([^;]+);([^YNyn]*)([YNyn]))");
    auto begin = std::sregex_iterator(cleaned_expr.begin(), cleaned_expr.end(), segment_pattern);
    auto end = std::sregex_iterator();

    for (std::sregex_iterator i = begin; i != end; ++i) {
        std::smatch match = *i;
        std::string expr_part = trim(match[1]);
        std::string Tmax_str = trim(match[2]);
        std::string flag = match[3];

        double T_max;
        if (!Tmax_str.empty()) {
            T_max = std::stod(Tmax_str);
        } else {
            T_max = 1e10;
        }

        pieces.push_back({expr_part, {current_T_min, T_max}});
        current_T_min = T_max;

        if (flag == "N" || flag == "n") {
            break;
        }
    }

    if (pieces.empty()) {
        std::string trimmed = trim(expr);
        if (!trimmed.empty()) {
            pieces.push_back({trimmed, {-1e10, 1e10}});
        } else {
            throw std::invalid_argument("Empty expression provided.");
        }
    }

    return pieces;
}

} // namespace Expr
