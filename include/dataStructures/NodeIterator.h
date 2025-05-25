#pragma once

#include <stack>
#include <memory>

template <typename Value>
class NodeIterator
{
private:
    TreeNode<Value> *current_;
    std::stack<std::pair<TreeNode<Value> *, size_t>> path_;

    void initialize()
    {
        if (current_)
        {
            path_.push({current_, 0});
            find_next_valid_node();
        }
    }

    void find_next_valid_node()
    {
        while (!path_.empty())
        {
            auto &[node, child_index] = path_.top();

            if (child_index >= node->getChilds().size())
            {
                path_.pop();
                if (!path_.empty())
                {
                    path_.top().second++;
                }
                continue;
            }

            current_ = node->getChilds()[child_index].get();
            path_.push({current_, 0});
            return;
        }

        current_ = nullptr;
    }

public:
    NodeIterator(TreeNode<Value> *root = nullptr) : current_(root)
    {
        initialize();
    }

    static NodeIterator end()
    {
        return NodeIterator(nullptr);
    }

    bool operator!=(const NodeIterator &other) const
    {
        return current_ != other.current_;
    }

    bool operator==(const NodeIterator &other) const
    {
        return current_ == other.current_;
    }

    Value &operator*()
    {
        if (!current_)
        {
            throw std::runtime_error("Attempting to dereference null NodeIterator");
        }
        return current_->getData();
    }

    NodeIterator &operator++()
    {
        if (!path_.empty())
        {
            path_.pop();
            if (!path_.empty())
            {
                path_.top().second++;
            }
            find_next_valid_node();
        }
        return *this;
    }

    NodeIterator operator++(int)
    {
        NodeIterator tmp = *this;
        ++(*this);
        return tmp;
    }

    TreeNode<Value> *node() const
    {
        return current_;
    }
};