#pragma once

#include <string>
#include <unordered_map>
#include <vector>

namespace torongo::engine {

struct CSSRule {
    std::string selector;
    std::unordered_map<std::string, std::string> declarations;
};

class CSSParser {
public:
    [[nodiscard]] std::vector<CSSRule> parse(const std::string &css) const;
};

} // namespace torongo::engine
