#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace torongo::engine {

class Node {
public:
    enum class Type { Document, Element, Text };

    explicit Node(Type type, std::string name = {});

    [[nodiscard]] Type type() const;
    [[nodiscard]] const std::string &name() const;
    [[nodiscard]] const std::string &text() const;
    [[nodiscard]] const std::vector<std::unique_ptr<Node>> &children() const;
    [[nodiscard]] Node *parent() const;
    [[nodiscard]] const std::unordered_map<std::string, std::string> &attributes() const;

    void setText(std::string value);
    void setAttribute(std::string name, std::string value);
    Node &appendChild(std::unique_ptr<Node> child);
    [[nodiscard]] std::string textContent() const;
    [[nodiscard]] std::vector<Node *> elementsByTag(const std::string &tag) const;

private:
    Type m_type;
    std::string m_name;
    std::string m_text;
    Node *m_parent = nullptr;
    std::vector<std::unique_ptr<Node>> m_children;
    std::unordered_map<std::string, std::string> m_attributes;
};

} // namespace torongo::engine
