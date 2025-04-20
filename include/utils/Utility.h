#pragma once

#include "../dataStructures/myArray.h"
#include "../RouterRecord.h"

#include <iostream>
#include <string>
#include <chrono>

using namespace std;

class Utility
{
public:
    Utility();
    ~Utility();
    uint32_t getIPAdd(string &ip);
    string IPintToString(uint32_t ip);
    uint32_t getPrefix(string &prefix);
    uint32_t getNextHop(string &nextHop);
    chrono::seconds getSeconds(string &time);
    chrono::minutes getMinutes(string &time);
    chrono::hours getHours(string &time);
    uint32_t getNetwork(uint32_t ip, uint32_t prefix);
    uint32_t strToIP(string &ip);
    bool isIP(string &ip);
    bool isPrefix(string &prefix);
    myArray<RouterRecord> readFromFile(string &filePath);
    int getOctet(const uint32_t &ip, int index);
    bool compareOctets(int octet1, int octet2, int prefix);


};