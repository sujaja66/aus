#pragma once
#include <memory>
#include "TreeNode.h"
#include "myArray.h"

template <typename T>
class Tree
{
private:
    using NodePtr = std::shared_ptr<TreeNode<T>>;
    NodePtr root_;
    NodePtr current_ = root_;
    NodePtr lastChild_ = nullptr;
    size_t size = 1;

public:
    Tree() : root_(std::make_shared<TreeNode<T>>(0, nullptr, T(), 0)) {};

    NodePtr getRoot() const { return root_; };

    NodePtr addRecord(const RouterRecord &record, const myArray<int> &octets)
    {
        NodePtr current = root_;

        for (size_t i = 0; i < octets.size(); i++)
        {
            NodePtr child = current->findChild(octets[i]);

            if (!child)
            {
                if (i < octets.size() - 1)
                {
                    current->addChild(T(), octets[i]);
                }
                else
                {
                    current->addChild(record, octets[i]);
                }
                child = current->getChilds().back();
                size++;
            }

            current = child;
        }

        lastChild_ = current;
        return current;
    }

    void setCurent(NodePtr node)
    {
        current_ = node;
    }

    NodePtr getCurent() const
    {
        return current_;
    }



    template <typename U>
    class Iterator
    {
    public:
        static Iterator<U> end()
        {
            return Iterator<U>(nullptr);
        }
    };

    Iterator<T> begin()
    {
        return Iterator<T>(root_);
    }

    Iterator<T> end()
    {
        return Iterator<T>::end();
    }

    bool isEmpty() const
    {
        return root_->getChilds().empty();
    }

    size_t getSize() const
    {
        return size;
    }

};