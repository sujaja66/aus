#pragma once

#include "../RouterRecord.h"
#include "../utils/Utility.h"
#include "../dataStructures/myArray.h"
#include "../dataStructures/TreeNode.h"
#include <string>
#include <chrono>

using namespace std;
using namespace std::chrono;

class Filter
{
private:
    Utility util;

public:
    Filter() {};
    ~Filter();

    myArray<RouterRecord> matchWithAddress(myArray<RouterRecord> records, string &ip, uint32_t prefix);
    myArray<RouterRecord> matchWithAddress(myArray<RouterRecord> records, string &ip);
    myArray<RouterRecord> matchWithAddress(myArray<RouterRecord> records, int ip, int prefix);
    myArray<RouterRecord> matchNextHop(myArray<RouterRecord> records, string &nextHop);
    myArray<RouterRecord> matchLifetime(myArray<RouterRecord> records, chrono::seconds maxSeconds, chrono::minutes maxMinutes, chrono::hours maxHours, chrono::seconds minSeconds, chrono::minutes minMinutes, chrono::hours minHours);

    void searchByIP(TreeNode<RouterRecord> *startNode, int ip, int prefix);
    myArray<RouterRecord> searchByPrefix(TreeNode<RouterRecord> *startNode, int prefix);
    void displayPrefixSearchResults(TreeNode<RouterRecord> *startNode, int prefix);
    void searchByNextHop(TreeNode<RouterRecord> *startNode, int nextHop);
    void searchByLifetime(TreeNode<RouterRecord> *startNode,
                          hours maxH, minutes maxM, seconds maxS,
                          hours minH, minutes minM, seconds minS);
};