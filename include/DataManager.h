#pragma once

#include <iostream>
#include <string>
#include <chrono>

#include "./dataStructures/Tree.h"
#include "./utils/Utility.h"
#include "./utils/Filter.h"

using namespace std;
using namespace std::chrono;

class DataManager
{
private:
    myArray<RouterRecord> records;
    Tree<RouterRecord> tree;
    Utility util;
    Filter filter;

public:
    DataManager();
    ~DataManager();

    void read(string &filepath);
    void createTree();
    void printTree();
    void printTreeNode(std::shared_ptr<TreeNode<RouterRecord>> node, int level);
    void searchByIPTree(int ip, int prefix);
    void searchByIP(int ip, int prefix);
    void searchByPrefixTree(int prefix);
    void filterByIPFromNode(int ip, int prefix);
    void searchByPrefix(int prefix);
    void filterByPrefixFromNode(int prefix);
    myArray<RouterRecord> searchByPrefix(std::shared_ptr<TreeNode<RouterRecord>> node, int prefix);
    void filterByNextHopFromNode(int nextHop);
    void filterByLifetimeFromNode(hours maxH, minutes maxM, seconds maxS, hours minH, minutes minM, seconds minS);
    void printChildInfo(int childIndex);
    void searchByNextHopTree(int nextHop);
    void searchByNextHop(int nextHop);
    void searchByLifetimeTree(hours maxH, minutes maxM, seconds maxS, hours minH, minutes minM, seconds minS);
    void searchByLifetime(hours maxH, minutes maxM, seconds maxS, hours minH, minutes minM, seconds minS);

    void printTreePreOrder();
    void printTreeCureentNode();
    void printCurrentNode();
    void moveUp();
    int childCount();
    void moveDown(size_t childIndex);
};
