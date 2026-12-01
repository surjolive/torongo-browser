#include "HTMLParser.h"

#include <cctype>
#include <sstream>
#include <unordered_set>

namespace torongo::engine {

namespace {

std::string lower(std::string value)
{
    for (char &character : value)
        character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
    return value;
}

std::string trim(const std::string &value)
{
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
        return {};
    const auto last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

std::string decodeEntities(std::string value)
{
    const std::string from[] = {"&amp;", "&lt;", "&gt;", "&quot;", "&#39;"};
    const std::string to[] = {"&", "<", ">", "\"", "'"};
    for (std::size_t index = 0; index < 5; ++index) {
        std::size_t position;
        while ((position = value.find(from[index])) != std::string::npos)
            value.replace(position, from[index].size(), to[index]);
    }
    return value;
}

void parseAttributes(Node &node, const std::string &attributeText)
{
    std::size_t position = 0;
    while (position < attributeText.size()) {
        while (position < attributeText.size() && std::isspace(static_cast<unsigned char>(attributeText[position])))
            ++position;
        if (position >= attributeText.size())
            break;

        const std::size_t nameStart = position;
        while (position < attributeText.size()
               && !std::isspace(static_cast<unsigned char>(attributeText[position]))
               && attributeText[position] != '=')
            ++position;
        std::string name = lower(attributeText.substr(nameStart, position - nameStart));
        while (position < attributeText.size() && std::isspace(static_cast<unsigned char>(attributeText[position])))
            ++position;

        std::string value;
        if (position < attributeText.size() && attributeText[position] == '=') {
            ++position;
            while (position < attributeText.size() && std::isspace(static_cast<unsigned char>(attributeText[position])))
                ++position;
            if (position < attributeText.size() && (attributeText[position] == '\"' || attributeText[position] == '\'')) {
                const char quote = attributeText[position++];
                const std::size_t valueStart = position;
                position = attributeText.find(quote, position);
                if (position == std::string::npos)
                    position = attributeText.size();
                value = attributeText.substr(valueStart, position - valueStart);
                if (position < attributeText.size())
                    ++position;
            } else {
                const std::size_t valueStart = position;
                while (position < attributeText.size() && !std::isspace(static_cast<unsigned char>(attributeText[position])))
                    ++position;
                value = attributeText.substr(valueStart, position - valueStart);
            }
        }
        if (!name.empty())
            node.setAttribute(name, decodeEntities(value));
    }
}

} // namespace

std::unique_ptr<Node> HTMLParser::parse(const std::string &html) const
{
    auto document = std::make_unique<Node>(Node::Type::Document, "#document");
    std::vector<Node *> stack;
    stack.push_back(document.get());

    static const std::unordered_set<std::string> voidElements{
        "area", "base", "br", "col", "embed", "hr", "img", "input",
        "link", "meta", "param", "source", "track", "wbr"};

    std::size_t position = 0;
    while (position < html.size()) {
        const std::size_t tagStart = html.find('<', position);
        if (tagStart == std::string::npos) {
            const std::string text = decodeEntities(html.substr(position));
            if (!text.empty())
                stack.back()->appendChild(std::make_unique<Node>(Node::Type::Text, text));
            break;
        }

        if (tagStart > position) {
            const std::string text = decodeEntities(html.substr(position, tagStart - position));
            if (!trim(text).empty())
                stack.back()->appendChild(std::make_unique<Node>(Node::Type::Text, text));
        }

        if (html.compare(tagStart, 4, "<!--") == 0) {
            const std::size_t commentEnd = html.find("-->", tagStart + 4);
            position = commentEnd == std::string::npos ? html.size() : commentEnd + 3;
            continue;
        }

        const std::size_t tagEnd = html.find('>', tagStart + 1);
        if (tagEnd == std::string::npos)
            break;

        std::string raw = trim(html.substr(tagStart + 1, tagEnd - tagStart - 1));
        position = tagEnd + 1;
        if (raw.empty() || raw[0] == '!')
            continue;

        if (raw[0] == '/') {
            const std::string closingName = lower(trim(raw.substr(1)));
            for (std::size_t index = stack.size(); index > 0; --index) {
                if (stack[index - 1]->name() == closingName) {
                    stack.resize(index - 1);
                    break;
                }
            }
            continue;
        }

        const bool selfClosing = !raw.empty() && raw.back() == '/';
        if (selfClosing)
            raw.pop_back();

        std::size_t nameEnd = 0;
        while (nameEnd < raw.size() && !std::isspace(static_cast<unsigned char>(raw[nameEnd])))
            ++nameEnd;
        const std::string name = lower(trim(raw.substr(0, nameEnd)));
        if (name.empty())
            continue;

        auto element = std::make_unique<Node>(Node::Type::Element, name);
        parseAttributes(*element, raw.substr(nameEnd));
        Node &elementRef = stack.back()->appendChild(std::move(element));

        if (!selfClosing && voidElements.find(name) == voidElements.end())
            stack.push_back(&elementRef);
    }

    return document;
}

} // namespace torongo::engine
