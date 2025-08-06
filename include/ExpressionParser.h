// include/ExpressionParser.h
#ifndef EXPRESSION_PARSER_H
#define EXPRESSION_PARSER_H

#include <string>
#include <vector>
#include <utility>
#include <stdexcept>

namespace Expr {

struct Condition {
    double T_min;
    double T_max;
};

struct ExpressionPiece {
    std::string expression; // e.g., "298.15 + 0.1*T"
    Condition condition;    // validity interval [T_min, T_max)
};

class ExpressionParser {
public:
    static std::vector<ExpressionPiece> parse(const std::string& expr, bool function_mode);
};

} // namespace Expr

#endif // EXPRESSION_PARSER_H

