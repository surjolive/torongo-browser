#include "dom/DOM.h"
#include "html/HTMLParser.h"
#include "css/CSSParser.h"
#include "security/URLPolicy.h"

#include <cstdlib>
#include <iostream>

int main()
{
    using namespace torongo::engine;

    HTMLParser parser;
    auto document = parser.parse("<html><body><h1>Hello &amp; Torongo</h1><p id='main'>Test</p></body></html>");
    if (document->elementsByTag("h1").size() != 1) {
        std::cerr << "h1 lookup failed\n";
        return EXIT_FAILURE;
    }
    if (document->elementsByTag("p").front()->attributes().at("id") != "main") {
        std::cerr << "p attribute failed\n";
        return EXIT_FAILURE;
    }
    if (document->textContent().find("Hello & Torongo") == std::string::npos) {
        std::cerr << "text content failed: " << document->textContent() << "\n";
        return EXIT_FAILURE;
    }

    CSSParser cssParser;
    const auto rules = cssParser.parse("h1 { color: cyan; font-size: 24px; } p { color: white; }");
    if (rules.size() != 2) {
        std::cerr << "CSS rule count failed: " << rules.size() << "\n";
        return EXIT_FAILURE;
    }
    if (rules[0].declarations.at("color") != "cyan") {
        std::cerr << "CSS declaration failed\n";
        return EXIT_FAILURE;
    }

    URLPolicy policy;
    if (!policy.isHttps("https://example.com"))
        return EXIT_FAILURE;
    if (!policy.isNavigationAllowed("torongo://newtab"))
        return EXIT_FAILURE;
    if (policy.isNavigationAllowed("javascript:alert(1)"))
        return EXIT_FAILURE;
    if (!policy.containsCredentials("https://user:pass@example.com"))
        return EXIT_FAILURE;

    std::cout << "Torongo engine foundation tests passed\n";
    return EXIT_SUCCESS;
}
