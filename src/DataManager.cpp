#include "../include/DataManager.h"
#include "../include/Utility.h"
#include "../include/Filter.h"
#include "../include/RouterRecord.h"

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

DataManager::DataManager()
{
}

DataManager::~DataManager()
{
}

int DataManager::run(string &filePath)
{
    vector<RouterRecord> records;
    Utility util = Utility();

    ifstream file(filePath);
    if (!file)
    {
        std::cerr << "Error: Could not open the file." << std::endl;
        return 1;
    }

    cout << "File opened successfully." << endl;

    string line;
    while (getline(file, line))
    {
        vector<string> fields;
        string field;
        stringstream ss(line);
        while (getline(ss, field, ','))
        {
            fields.push_back(field);
        }
        if (fields.size() == 6)
        {
            records.push_back(RouterRecord(
                util.getIPAdd(fields[2]),
                util.getPrefix(fields[3]),
                util.getNextHop(fields[5]),
                util.getSeconds(fields[1]),
                util.getMinutes(fields[1]),
                util.getHours(fields[1])));
        }
        else
        {
            std::cerr << "Error: Incorrect number of fields in the record." << std::endl;
        }
    }

    cout << "Records read: " << records.size() << endl;

    file.close();


    // todo: while and pick option menu

    Filter filter;
    std::string ipAddress = "";

    cout << "Enter IP address: ";
    cin >> ipAddress;

    while (!util.isIP(ipAddress))
    {
        cout << "Invalid IP address. Please try again." << endl;
        cout << "Enter IP address: ";
        cin >> ipAddress;
    }

    vector<RouterRecord> matchIp = filter.matchWithAddress(records, ipAddress);
    cout << "Matched IP: " << matchIp.size() << endl;

    cout << "Press Enter to exit...";

    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    return 0;
}