#pragma once

#include "../dom/DOM.h"

#include <memory>
#include <string>

namespace torongo::engine {

class HTMLParser {
public:
    [[nodiscard]] std::unique_ptr<Node> parse(const std::string &html) const;
};

} // namespace torongo::engine
