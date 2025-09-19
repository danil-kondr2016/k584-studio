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

/**
 * \brief Дерево команд.
 */
class CommandTree
{
    using ObjID = ObjectID::ObjectID;
public:
    /**
     * \brief Узел дерева команд.
     */
    class Node
    {
    private:
        /**
         * Идентификатор объекта.
         */
        ObjID m_objectId;
    public:
        /**
         * Конструктор узла дерева.
         *
         * \param objectID идентификатор декодера команд, связанного с деревом
         */
        Node(ObjID objectId)
            : m_objectId(objectId)
        {}

        /**
         * Получить идентификатор декодера команд.
         */
        ObjID objectId() const {
            return m_objectId;
        }

        /**
         * Название узла дерева.
         */
        virtual std::string name() const = 0;
        
        /**
         * Опкод узла дерева.
         */
        virtual CodeWord opcode() const = 0;
        
        /**
         * Наличие опкода узла дерева.
         *
         * \return true, если есть (узел является листом), false - если нет.
         */
        virtual bool hasOpcode() const = 0;
        
        /**
         * Количество потомков.
         */
        virtual int childrenCount() const = 0;
        
        /**
         * Получить потомка по номеру.
         *
         * \param index номер потомка
         */
        virtual Node *child(int index) const = 0;
        
        /**
         * Добавить потомка.
         *
         * \param node потомок
         */
        virtual void addChild(std::unique_ptr<Node> &&node) = 0;
        
        /**
         * Родитель узла дерева.
         *
         * \return nullptr если узел является корнем дерева
         */
        virtual Node *parent() const = 0;

        /**
         * Виртуальный деструктор по умолчанию.
         */
        virtual ~Node() = default;
    };

    /**
     * \brief Группа команд.
     */
    class Group : public Node
    {
    private:
        /**
         * Узлы-потомки.
         */
        std::vector<std::unique_ptr<Node>> m_nodes;
        
        /**
         * Название группы команд.
         */
        std::string m_name;
        
        /**
         * Родитель узла.
         */
        Node *m_parent;
    public:
        /**
         * Конструктор группы микрокоманд.
         *
         * \param name название узла
         * \param objectID идентификатор декодера команд, связанного с деревом
         * \param parent родитель
         */
        Group(std::string name, ObjID objectId, Node *parent=nullptr)
            : Node(objectId), m_name(name), m_parent(parent)
        {}

        /**
         * Название группы команд.
         */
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

    /**
     * \brief Микрокоманда в дереве команд.
     */
    class Leaf : public Node
    {
    private:
        /**
         * Мнемоника команды.
         */
        std::string m_name;
        
        /**
         * Опкод команды.
         */
        CodeWord m_opcode;
        
        /**
         * Родитель узла.
         */
        Node *m_parent;
    public:
        /**
         * Конструктор микрокоманды.
         *
         * \param name мнемоника
         * \param opcode опкод команды
         * \param objectID идентификатор декодера команд, связанного с деревом
         * \param parent родитель
         */
        Leaf(std::string name, CodeWord opcode, ObjID objectId, Node *parent=nullptr)
            : Node(objectId), m_name(name), m_opcode(opcode), m_parent(parent)
        {}
        
        /**
         * Мнемоника команды.
         */
        virtual std::string name() const override {
            return m_name;
        }

        /**
         * Опкод команды.
         */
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
    /**
     * Корень дерева.
     */
    std::unique_ptr<Node> m_root;
public:
    /**
     * Конструктор дерева микрокоманд.
     * 
     * \param name название дерева или название устройства
     * \param objectId идентификатор декодера команд, связанного с деревом
     */
    CommandTree(std::string name, ObjID objectId)
        : m_root(new Group(name, objectId))
    {}

    /**
     * Получить корень дерева.
     */
    Node *root() const {
        return m_root.get();
    }
};

#endif // COMMANDTREE_H
