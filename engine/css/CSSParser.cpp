#include "CSSParser.h"

#include <cctype>

namespace torongo::engine {

namespace {

std::string trim(const std::string &value)
{
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
        return {};
    const auto last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

std::string lower(std::string value)
{
    for (char &character : value)
        character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
    return value;
}

} // namespace

std::vector<CSSRule> CSSParser::parse(const std::string &css) const
{
    std::vector<CSSRule> rules;
    std::size_t position = 0;

    while (position < css.size()) {
        const std::size_t open = css.find('{', position);
        if (open == std::string::npos)
            break;
        const std::size_t close = css.find('}', open + 1);
        if (close == std::string::npos)
            break;

        CSSRule rule;
        rule.selector = trim(css.substr(position, open - position));
        const std::string declarations = css.substr(open + 1, close - open - 1);
        std::size_t declarationStart = 0;
        while (declarationStart < declarations.size()) {
            const std::size_t separator = declarations.find(';', declarationStart);
            const std::size_t end = separator == std::string::npos
                                      ? declarations.size()
                                      : separator;
            const std::string declaration = trim(declarations.substr(declarationStart, end - declarationStart));
            const std::size_t colon = declaration.find(':');
            if (colon != std::string::npos) {
                const std::string property = lower(trim(declaration.substr(0, colon)));
                const std::string value = trim(declaration.substr(colon + 1));
                if (!property.empty())
                    rule.declarations[property] = value;
            }
            if (separator == std::string::npos)
                break;
            declarationStart = separator + 1;
        }

        if (!rule.selector.empty())
            rules.push_back(std::move(rule));
        position = close + 1;
    }

    return rules;
}

} // namespace torongo::engine
