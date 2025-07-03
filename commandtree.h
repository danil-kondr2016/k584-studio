#ifndef COMMANDTREE_H
#define COMMANDTREE_H

#include <vector>
#include <string>
#include <cstdint>
#include <memory>
#include <stdexcept>

#include "objectid.h"

class CommandTree
{
    using ObjID = ObjectID::ObjectID;
public:
    class Node
    {
    private:
        ObjID m_objectId;
    public:
        Node(ObjID objectId)
            : m_objectId(objectId)
        {}

        ObjID objectId() const {
            return m_objectId;
        }

        virtual std::string name() const = 0;
        virtual std::uint64_t opcode() const = 0;
        virtual int childrenCount() const = 0;
        virtual Node *child(int index) const = 0;
        virtual void addChild(std::unique_ptr<Node> &&node) = 0;
        virtual Node *parent() const = 0;
    };

    class Group : public Node
    {
    private:
        std::vector<std::unique_ptr<Node>> m_nodes;
        std::string m_name;
        Node *m_parent;
    public:
        Group(std::string name, ObjID objectId, Node *parent=nullptr)
            : Node(objectId), m_name(name), m_parent(parent)
        {}

        virtual std::string name() const override {
            return m_name;
        }

        virtual std::uint64_t opcode() const override {
            return -1;
        }

        virtual int childrenCount() const override {
            return m_nodes.size();
        }

        virtual Node *child(int index) const override {
            return index >= 0 && index < childrenCount() ? m_nodes[index].get() : nullptr;
        }

        virtual void addChild(std::unique_ptr<Node> &&node) override {
            m_nodes.push_back(std::move(node));
        }

        virtual Node *parent() const override {
            return m_parent;
        }
    };

    class Leaf : public Node
    {
    private:
        std::string m_name;
        std::uint64_t m_opcode;
        Node *m_parent;
    public:
        Leaf(std::string name, std::uint64_t opcode, ObjID objectId, Node *parent=nullptr)
            : Node(objectId), m_name(name), m_opcode(opcode), m_parent(parent)
        {}

        virtual std::string name() const override {
            return m_name;
        }

        virtual std::uint64_t opcode() const override {
            return m_opcode;
        }

        virtual int childrenCount() const override {
            return 0;
        }

        virtual Node *child(int index) const override {
            throw std::runtime_error("you cannot access children into leaf node");
        }

        virtual void addChild(std::unique_ptr<Node> &&node) override {
            throw std::runtime_error("you cannot add child into leaf node");
        }

        virtual Node *parent() const override {
            return m_parent;
        }
    };
private:
    ObjID m_objectId;
    std::unique_ptr<Node> m_root;
public:
    CommandTree(std::string name, ObjID objectId)
        : m_root(new Group(name, objectId)), m_objectId(objectId)
    {}

    Node *root() const {
        return m_root.get();
    }
};

#endif // COMMANDTREE_H
