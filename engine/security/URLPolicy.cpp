#include "URLPolicy.h"

#include <algorithm>
#include <cctype>

namespace torongo::engine {

namespace {

std::string schemeOf(const std::string &url)
{
    const std::size_t separator = url.find("://");
    if (separator == std::string::npos)
        return {};
    std::string scheme = url.substr(0, separator);
    std::transform(scheme.begin(), scheme.end(), scheme.begin(), [](unsigned char character) {
        return static_cast<char>(std::tolower(character));
    });
    return scheme;
}

} // namespace

bool URLPolicy::isNavigationAllowed(const std::string &url) const
{
    if (url.empty() || containsCredentials(url))
        return false;
    const std::string scheme = schemeOf(url);
    return scheme == "https" || scheme == "http" || scheme == "torongo";
}

bool URLPolicy::isHttps(const std::string &url) const
{
    return schemeOf(url) == "https";
}

bool URLPolicy::containsCredentials(const std::string &url) const
{
    const std::size_t separator = url.find("://");
    if (separator == std::string::npos)
        return false;
    const std::size_t authorityStart = separator + 3;
    const std::size_t authorityEnd = url.find_first_of("/", authorityStart);
    const std::string authority = url.substr(authorityStart,
                                                authorityEnd == std::string::npos
                                                    ? std::string::npos
                                                    : authorityEnd - authorityStart);
    return authority.find('@') != std::string::npos;
}

} // namespace torongo::engine
