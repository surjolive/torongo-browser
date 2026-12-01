#include "DOM.h"

#include <algorithm>

namespace torongo::engine {

Node::Node(Type type, std::string name)
    : m_type(type), m_name(type == Type::Text ? std::string{} : name),
      m_text(type == Type::Text ? std::move(name) : std::string{}) {}

Node::Type Node::type() const { return m_type; }
const std::string &Node::name() const { return m_name; }
const std::string &Node::text() const { return m_text; }
const std::vector<std::unique_ptr<Node>> &Node::children() const { return m_children; }
Node *Node::parent() const { return m_parent; }
const std::unordered_map<std::string, std::string> &Node::attributes() const { return m_attributes; }

void Node::setText(std::string value) { m_text = std::move(value); }

void Node::setAttribute(std::string name, std::string value)
{
    m_attributes[std::move(name)] = std::move(value);
}

Node &Node::appendChild(std::unique_ptr<Node> child)
{
    child->m_parent = this;
    Node *result = child.get();
    m_children.push_back(std::move(child));
    return *result;
}

std::string Node::textContent() const
{
    if (m_type == Type::Text)
        return m_text;

    std::string result;
    for (const auto &child : m_children)
        result += child->textContent();
    return result;
}

std::vector<Node *> Node::elementsByTag(const std::string &tag) const
{
    std::vector<Node *> result;
    for (const auto &child : m_children) {
        if (child->m_type == Type::Element && child->m_name == tag)
            result.push_back(child.get());
        auto nested = child->elementsByTag(tag);
        result.insert(result.end(), nested.begin(), nested.end());
    }
    return result;
}

} // namespace torongo::engine
