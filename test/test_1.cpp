#include <iostream>

using namespace std;

bool test1()
{
    return true;
}

bool test2()
{
    return false;
}

bool test3()
{
    return true;
}

bool test4()
{
    return false;
}

bool test5()
{
    return true;
}

int main()
{
    bool (*tests[])() = {test1, test2, test3, test4, test5};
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
                cout << "\033[31mFailed\033[0m"<< endl;
            }
        }
    };

    runTests(tests, 5, passedCount);
    cout << "Summary: " << passedCount << " out of 5 tests passed." << endl;
    return 0;
}