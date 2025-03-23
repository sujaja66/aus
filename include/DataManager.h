#pragma once

#include <iostream>
#include <string>

using namespace std;

class DataManager
{
public:
    DataManager();
    ~DataManager();

    int run(string &filepath);
};
