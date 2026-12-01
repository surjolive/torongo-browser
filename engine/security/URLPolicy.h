#pragma once

#include <string>

namespace torongo::engine {

class URLPolicy {
public:
    [[nodiscard]] bool isNavigationAllowed(const std::string &url) const;
    [[nodiscard]] bool isHttps(const std::string &url) const;
    [[nodiscard]] bool containsCredentials(const std::string &url) const;
};

} // namespace torongo::engine
