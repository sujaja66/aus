#pragma once

template <typename T>
class TreeNode
{
private:
    using NodePtr = std::shared_ptr<TreeNode<T>>;
    NodePtr root_;
    TreeNode lastChild_ = nullptr;

public:
    TreeNode() : root_(std::make_shared<TreeNode<T>>(T())) {};
    NodePtr getRoot() const { return root_; };

    NodePtr addChild(const std::vector<T> &nodes)
    {
        if (lastChild_ == nullptr)
        {
            lastChild_ = root_;
        }

        if (lastChild_->isLeaf())
        {
            lastChild_ = lastChild_->getParent();
        }

        size_t i = nodes.size() - 1;
        while (i > 0 && lastChild_ != root_)
        {
            if (lastChild_->getData() == nodes[i])
            {
                break;
            }
            lastChild_ = lastChild_->getParent();
            i--;
        }

        NodePtr current = lastChild_;
        for (size_t j = i + 1; j < nodes.size(); ++j)
        {
            NodePtr child = current->findChild(nodes[j]);

            if (!child)
            {
                current->addChild(nodes[j]);
                child = current->getChilds().back();
            }

            current = child;
        }

        lastChild_ = current;
        return current;
    }

    Iterator<T> begin()
    {
        return Iterator<T>(root_);
    }

    Iterator<T> end()
    {
        return Iterator<T>::end();
    }
};
