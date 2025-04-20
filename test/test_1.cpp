#include "../src/utils/Utility.cpp"


#include <iostream>
#include <vector>
#include <cstdint>
#include <string>

using namespace std;

Utility util;

string ip_addresses[] = {
    "84.48.24.192",
    "180.112.93.195",
    "147.150.30.117",
    "89.51.55.142",
    "12.52.175.220",
    "146.68.142.88",
    "209.159.104.38",
    "128.86.189.165",
    "88.191.98.136",
    "249.75.50.27",
};

uint32_t ip_addressesINT[] = {
    1412438208,
    3027262915,
    2476088949,
    1496528782,
    204779484,
    2453966424,
    3516885030,
    2153168293,
    1488937608,
    4182454811,
};

uint32_t networks[10][3] = {
    {1412438208, 11, 1411383296},
    {3027262915, 30, 3027262912},
    {2476088949, 27, 2476088928},
    {1496528782, 20, 1496526848},
    {204779484, 25, 204779392},
    {2453966424, 8, 2449473536},
    {3516885030, 22, 3516884992},
    {2153168293, 16, 2153119744},
    {1488937608, 16, 1488912384},
    {4182454811, 28, 4182454800},
};

vector<string> random_times = {
    "677:39:53",
    "338:45:37",
    "379:47:22",
    "302:10:59",
    "697:19:36",
    "870:20:55",
    "914:27:57",
    "545:44:06",
    "405:59:23",
    "801:47:59",
};

vector<string> invalid_ips = {
    "168.159.-26.150",
    "43.124.-96.360",
    "57.265.10.258",
    "-33.-36.384.62",
    "277.-33.183.292",
    "184.399.-63.149",
    "99.9.313.293",
    "43.-85.257.-49",
    "-43.309.111.154",
    "74.-70.310.267",
};

vector<int> hours = {677, 338, 379, 302, 697, 870, 914, 545, 405, 801};
vector<int> minutes = {39, 45, 47, 10, 19, 20, 27, 44, 59, 47};
vector<int> seconds = {53, 37, 22, 59, 36, 55, 57, 6, 23, 59};

bool test1()
{
    for (int i = 0; i < 10; ++i)
    {
        if (util.strToIP(ip_addresses[i]) != ip_addressesINT[i])
        {
            return false;
        }
    }
    return true;
}

bool test2()
{
    for (int i = 0; i < 10; ++i)
    {
        if (util.getNetwork(networks[i][0], networks[i][1]) != networks[i][2])
        {
            return false;
        }
    }
    return true;
}

bool test3()
{
    for (int i = 0; i < 10; ++i)
    {
        if (util.getHours(random_times[i]) != chrono::hours(hours[i]))
        {
            return false;
        }
        if (util.getMinutes(random_times[i]) != chrono::minutes(minutes[i]))
        {
            return false;
        }
        if (util.getSeconds(random_times[i]) != chrono::seconds(seconds[i]))
        {
            return false;
        }
    }
    return true;
}

bool test4()
{
    for (int i = 0; i < 10; ++i)
    {
        if (!util.isIP(ip_addresses[i]))
        {
            return false;
        }
    }
    for (int i = 0; i < 10; ++i)
    {
        if (util.isIP(invalid_ips[i]))
        {
            return false;
        }
    }
    return true;
}

int main()
{
    util = Utility();

    bool (*tests[])() = {test1, test2, test3, test4};
    int passedCount = 0;
    auto runTests = [](bool (*tests[])(), int testCount, int &passedCount)
    {
        for (int i = 0; i < testCount; ++i)
        {
            cout << "Test " << (i + 1) << ": ";
            if (tests[i]())
            {
                cout << "\033[32mPassed\033[0m" << endl;
                ++passedCount;
            }
            else
            {
                cout << "\033[31mFailed\033[0m" << endl;
            }
        }
    };

    runTests(tests, 4, passedCount);
    cout << "Summary: " << passedCount << " out of 4 tests passed." << endl;
    return 0;
}