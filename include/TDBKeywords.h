// include/TDBKeywords.h
#ifndef TDB_KEYWORDS_H
#define TDB_KEYWORDS_H

#include <string>
#include <vector>
#include <unordered_set>

namespace TDB {

extern const std::unordered_set<std::string> KEYWORDS;
extern const std::unordered_set<std::string> PARAMETER_TYPES;

std::vector<std::string> expand_keyword(const std::unordered_set<std::string>& pool, const std::string& candidate);

} // namespace TDB

#endif // TDB_KEYWORDS_H

