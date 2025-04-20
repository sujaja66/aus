#pragma once

#include <stack>
#include <memory>

template <typename T>
class NodeIterator
{
private:
    using NodePtr = std::shared_ptr<TreeNode<T>>;
    NodePtr current_;
    std::stack<std::pair<NodePtr, size_t>> path_; // Stores (node, child_index) pairs

    // Initialize path for traversal
    void initialize()
    {
        if (current_)
        {
            // Start at root with no children visited
            path_.push({current_, 0});
            find_next_valid_node();
        }
    }

    // Find the next valid node in a depth-first traversal
    void find_next_valid_node()
    {
        while (!path_.empty())
        {
            auto &[node, child_index] = path_.top();

            // If we've processed all children, go back up
            if (child_index >= node->getChilds().size())
            {
                path_.pop();
                if (!path_.empty())
                {
                    // Move to next child of parent
                    path_.top().second++;
                }
                continue;
            }

            // Move to the next child
            current_ = node->getChilds()[child_index];
            // Prepare to visit its first child next
            path_.push({current_, 0});
            return;
        }

        // If we get here, we've traversed the entire tree
        current_ = nullptr;
    }

public:
    // Constructor
    NodeIterator(NodePtr root = nullptr) : current_(root)
    {
        initialize();
    }

    // Create end Nodeiterator
    static NodeIterator end()
    {
        return NodeIterator(nullptr);
    }

    // Comparison operators
    bool operator!=(const NodeIterator &other) const
    {
        return current_ != other.current_;
    }

    bool operator==(const NodeIterator &other) const
    {
        return current_ == other.current_;
    }

    // Dereference operator
    T &operator*()
    {
        if (!current_)
        {
            throw std::runtime_error("Attempting to dereference null Nodeiterator");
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

    NodePtr node() const
    {
        return current_;
    }
};
