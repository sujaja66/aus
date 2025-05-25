#pragma once
#include <memory>
#include "TreeNode.h"
#include "myArray.h"
#include "NodeIterator.h"
#include "RouterRecord.h"

template <typename Value>
class Tree
{
private:
    std::unique_ptr<TreeNode<Value>> root_;
    TreeNode<Value> *current_;
    TreeNode<Value> *lastChild_;
    size_t size = 1;

public:
    Tree()
    {
        root_ = std::make_unique<TreeNode<Value>>();
        current_ = root_.get();
    };

    TreeNode<Value> *getRoot()
    {
        return root_.get();
    };

    TreeNode<Value> *addRecord(const RouterRecord &record, const myArray<int> &octets)
    {
        TreeNode<Value> *current = root_.get();

        for (size_t i = 0; i < octets.size(); i++)
        {
            int octet = octets[i];
            TreeNode<Value> *child = current->findChild(octet);

            if (!child)
            {
                current->addChild(record, octet);
                child = current->findChild(octet);
                size++;
            }

            current = child;
        }

        lastChild_ = current;
        return current;
    };

    void setCurent(TreeNode<Value> *node)
    {
        current_ = node;
    }

    TreeNode<Value> *getCurent()
    {
        return current_;
    };

    bool isEmpty()
    {
        return root_ == nullptr;
    };

    size_t getSize()
    {
        return size;
    };

    NodeIterator<Value> begin()
    {
        return NodeIterator<Value>(root_.get());
    };

    NodeIterator<Value> end()
    {
        return NodeIterator<Value>::end();
    };
};  