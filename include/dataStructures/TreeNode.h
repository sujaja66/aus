#pragma once
#include <memory>
#include "myArray.h"
#include "../RouterRecord.h"

template <typename T>
class TreeNode
{
private:
    using NodePtr = std::shared_ptr<TreeNode<T>>;
    size_t level;
    TreeNode<T> *parent;
    myArray<NodePtr> childs;
    T data;
    int octet; 

public:
    TreeNode(size_t level = 0, TreeNode<T> *parent = nullptr, const T &data = T(), int octet = -1)
        : level(level), parent(parent), data(data), octet(octet) {};
    ~TreeNode() = default;

    void addChild(const T &data, int octet)
    {
        childs.push_back(std::make_shared<TreeNode<T>>(level + 1, this, data, octet));
    };

    NodePtr findChild(int octet)
    {
        for (auto &child : childs)
        {
            if (child->getOctet() == octet)
            {
                return child;
            }
        }
        return nullptr;
    };

    bool isLeaf() const
    {
        return childs.empty();
    };

    T getData() const
    {
        return data;
    };

    int getOctet() const
    {
        return octet;
    };

    int getLevel() const
    {
        return level;
    };

    TreeNode<T> *getParent() const
    {
        return parent;
    };

    myArray<NodePtr> getChilds() const
    {
        return childs;
    };


    // todo
    int childCount(){
        return this->childs.size();
    }
};