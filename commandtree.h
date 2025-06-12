#ifndef COMMANDTREE_H
#define COMMANDTREE_H

#include <vector>
#include <string>
#include <cstdint>
#include <memory>
#include <stdexcept>

class CommandTree
{
public:
    class Node
    {
    public:
        virtual std::string name() const = 0;
        virtual std::uint64_t opcode() const = 0;
        virtual size_t childrenCount() const = 0;
        virtual std::weak_ptr<Node> child(size_t index) const = 0;
        virtual void addChild(std::weak_ptr<Node> node) = 0;
    };

    class Group : public Node
    {
    private:
        std::vector<std::shared_ptr<Node>> m_nodes;
        std::string m_name;
    public:
        Group(std::string name) : m_name(name)
        {}

        virtual std::string name() const override {
            return m_name;
        }

        virtual std::uint64_t opcode() const override {
            return -1;
        }

        virtual size_t childrenCount() const override {
            return m_nodes.size();
        }

        virtual std::weak_ptr<Node> child(size_t index) const {
            return m_nodes[index];
        }

        virtual void addChild(std::weak_ptr<Node> node) {
            m_nodes.push_back(node.lock());
        }
    };

    class Leaf : public Node
    {
    private:
        std::string m_name;
        std::uint64_t m_opcode;
    public:
        Leaf(std::string name, std::uint64_t opcode)
            : m_name(name), m_opcode(opcode)
        {}

        virtual std::string name() const override {
            return m_name;
        }

        virtual std::uint64_t opcode() const override {
            return m_opcode;
        }

        virtual size_t childrenCount() const override {
            return 0;
        }

        virtual std::weak_ptr<Node> child(size_t index) const override {
            return std::weak_ptr<Node>();
        }

        virtual void addChild(std::weak_ptr<Node> node) override {
            throw std::runtime_error("you cannot add child into leaf node");
        }
    };
private:
    std::shared_ptr<Node> m_root;
public:
    CommandTree()
        : m_root(new Group("<root>"))
    {}

    std::weak_ptr<Node> root() const {
        return m_root;
    }

    std::weak_ptr<Group> addGroup(std::string name) {
        std::shared_ptr<Group> node(new Group(name));
        m_root->addChild(node);
        return node;
    }
};

#endif // COMMANDTREE_H
