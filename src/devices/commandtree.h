/*
 * Copyright (c) 2025 Danila A. Kondratenko
 *
 * This file is part of K584 Studio.
 *
 * K584 Studio is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * K584 Studio is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with K584 Studio. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef COMMANDTREE_H
#define COMMANDTREE_H

#include <vector>
#include <string>
#include <memory>
#include <stdexcept>

#include "objectid.h"
#include "codeword.h"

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
        virtual CodeWord opcode() const = 0;
        virtual bool hasOpcode() const = 0;
        virtual int childrenCount() const = 0;
        virtual Node *child(int index) const = 0;
        virtual void addChild(std::unique_ptr<Node> &&node) = 0;
        virtual Node *parent() const = 0;

        virtual ~Node() = default;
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

        virtual CodeWord opcode() const override {
            return -1;
        }

        virtual bool hasOpcode() const override {
            return false;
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
        CodeWord m_opcode;
        Node *m_parent;
    public:
        Leaf(std::string name, CodeWord opcode, ObjID objectId, Node *parent=nullptr)
            : Node(objectId), m_name(name), m_opcode(opcode), m_parent(parent)
        {}

        virtual std::string name() const override {
            return m_name;
        }

        virtual CodeWord opcode() const override {
            return m_opcode;
        }

        virtual bool hasOpcode() const override {
            return true;
        }

        virtual int childrenCount() const override {
            return 0;
        }

        virtual Node *child(int) const override {
            throw std::runtime_error("you cannot access children into leaf node");
        }

        virtual void addChild(std::unique_ptr<Node> &&) override {
            throw std::runtime_error("you cannot add child into leaf node");
        }

        virtual Node *parent() const override {
            return m_parent;
        }
    };
private:
    std::unique_ptr<Node> m_root;
public:
    CommandTree(std::string name, ObjID objectId)
        : m_root(new Group(name, objectId))
    {}

    Node *root() const {
        return m_root.get();
    }
};

#endif // COMMANDTREE_H
