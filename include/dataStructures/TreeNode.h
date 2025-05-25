#pragma once
#include <memory>
#include "myArray.h"
#include "../RouterRecord.h"

template <typename Value>
class TreeNode
{
private:
    using NodePtr = std::unique_ptr<TreeNode<Value>>;
    size_t level;
    TreeNode<Value> *parent;
    myArray<NodePtr> childs;
    Value data;
    int octet;

public:
    TreeNode(size_t level = 0, TreeNode<Value> *parent = nullptr, const Value &data = Value(), int octet = -1)
        : level(level), parent(parent), data(data), octet(octet) {}

    ~TreeNode() = default;

    void addChild(const Value &data, int octet)
    {
        auto newChild = std::make_unique<TreeNode<Value>>(level + 1, this, data, octet);
        childs.push_back(std::move(newChild));
    }

    TreeNode<Value> *findChild(int octet)
    {
        for (auto &child : childs)
        {
            if (child->octet == octet)
            {
                return child.get();
            }
        }
        return nullptr;
    }

    bool isLeaf() const
    {
        return childs.empty();
    }

    Value getData() const
    {
        return data;
    }

    int getOctet() const
    {
        return octet;
    }

    int getLevel() const
    {
        return level;
    }

    TreeNode<Value> *getParent() const
    {
        return parent;
    }

    const myArray<NodePtr> &getChilds() const
    {
        return childs;
    }

    myArray<NodePtr> &getChilds()
    {
        return childs;
    }

    int childCount()
    {
        return childs.size();
    }
};