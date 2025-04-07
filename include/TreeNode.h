#pragma once

#include <vector>

template <typename T>
class TreeNode
{
private:
    using NodePtr = std::shared_ptr<MultiWayTreeNode<T>>;
    T data;
    TreeNode<T> *parent;
    std::vector<NodePtr> childs;

public:
    TreeNode(const T &data, TreeNode<T> *parent = nullptr)
        : data(data), parent(parent) {};
    ~TreeNode();

    void addChild(const T &data){
        childs.push_back(std::make_shared<TreeNode<T>>(data, this));
    };

    NodePtr findChild(const T &data){
        for (auto &child : childs)
        {
            if (child->data == data)
            {
                return child;
            }
        }
        return nullptr;
    };

    bool isLeaf() const {
        return childs.empty();
    };

    T getData() const {
        return data;
    };

    TreeNode<T> *getParent() const {
        return parent;
    };

    std::vector<NodePtr> getChilds() const {
        return childs;
    };
};