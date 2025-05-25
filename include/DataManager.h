#pragma once

#include <chrono>
#include <iostream>
#include <string>

#include "./dataStructures/Tree.h"
#include "./utils/Filter.h"
#include "./utils/Utility.h"
#include "./utils/Sorter.h"
#include "./dataStructures/hashMap.h"

using namespace std;

class DataManager
{
private:
    myArray<RouterRecord> records;
    Tree<RouterRecord> tree;
    hashMap<uint32_t, myArray<RouterRecord>> table;
    Utility util;
    Filter filter;
    myArray<RouterRecord> getSequentialDataFromCurrentNode();
    myArray<RouterRecord> getSequentialDataFromNode(TreeNode<RouterRecord> *node);
    void saveRecordsToFile(const myArray<RouterRecord> &records, const string &filename, const string &sortType);
    string generateFileName(const string &baseFilename, const string &sortType);

public:
    DataManager();
    ~DataManager();

    void createTree();
    void printTree();
    void printTreePreOrder();
    void printTreeCurrentNode();
    void printTreeNode(TreeNode<RouterRecord> *node, int level);

    void createHashMap();
    void searchNextHopHashMap(uint32_t nextHop);
    void searchNextHopHashMap(string &nextHopStr);

    void moveUp();
    void moveDown(size_t childIndex);
    int childCount();

    void printChildInfo(int childIndex);

    void searchByIP(int ip, int prefix);
    void searchByIPTree(int ip, int prefix);

    void searchByPrefix(int prefix);
    void searchByPrefixTree(int prefix);
    myArray<RouterRecord> searchByPrefix(TreeNode<RouterRecord> *node, int prefix);

    void searchByNextHop(int nextHop);
    void searchByNextHopTree(int nextHop);

    void searchByLifetime(
        chrono::hours maxH, chrono::minutes maxM, chrono::seconds maxS,
        chrono::hours minH, chrono::minutes minM, chrono::seconds minS);

    void searchByLifetimeTree(
        chrono::hours maxH, chrono::minutes maxM, chrono::seconds maxS,
        chrono::hours minH, chrono::minutes minM, chrono::seconds minS);

    void filterByIPFromNode(int ip, int prefix);
    void filterByPrefixFromNode(int prefix);
    void filterByNextHopFromNode(int nextHop);

    void filterByLifetimeFromNode(
        chrono::hours maxH, chrono::minutes maxM, chrono::seconds maxS,
        chrono::hours minH, chrono::minutes minM, chrono::seconds minS);

    void read(string &filepath);

    void printTreeCureentNode();

    void printCurrentNode();

    void sortRecordsByPrefix();
    void sortRecordsByTime();
    void sortCurrentNodeByPrefix();
    void sortCurrentNodeByTime();

    void saveSortedRecordsByPrefix(const string &filename);
    void saveSortedRecordsByTime(const string &filename);
    void saveSortedCurrentNodeByPrefix(const string &filename);
    void saveSortedCurrentNodeByTime(const string &filename);
};