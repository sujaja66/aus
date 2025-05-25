#include "../include/utils/Utility.h"

#include <iostream>
#include <string>
#include <sstream>
#include <fstream>

Utility::Utility()
{
}

Utility::~Utility()
{
}

uint32_t Utility::getIPAdd(string &ip)
{
    return strToIP(ip);
}

uint32_t Utility::getPrefix(string &prefix)
{
    if (prefix == "")
    {
        return 32;
    }
    try
    {
        int tryPrefix = stoi(prefix);
        if (tryPrefix < 0 || tryPrefix > 32)
        {
            std::cerr << "Error: Invalid prefix length. Defaulting to 32." << std::endl;
            return 32;
        }
        return tryPrefix;
    }
    catch (exception &e)
    {
        std::cerr << "Error: Exception occurred while converting prefix: " << e.what() << std::endl;
        std::cerr << "Defaulting to 32." << std::endl;
        return 32;
    }
}

uint32_t Utility::getNextHop(string &nextHop)
{
    string nextHopStr = nextHop.erase(0, 4);
    return strToIP(nextHopStr);
}

chrono::seconds Utility::getSeconds(string &time)
{
    string field;
    stringstream ss(time);
    for (int i = 0; i <= 2; i++)
    {
        getline(ss, field, ':');
    }
    return chrono::seconds(stoi(field));
}

chrono::minutes Utility::getMinutes(string &time)
{
    string field;
    stringstream ss(time);
    for (int i = 0; i <= 1; i++)
    {
        getline(ss, field, ':');
    }
    return chrono::minutes(stoi(field));
}

chrono::hours Utility::getHours(string &time)
{
    string field;
    stringstream ss(time);
    getline(ss, field, ':');
    return chrono::hours(stoi(field));
}

uint32_t Utility::getNetwork(uint32_t ip, uint32_t prefix)
{
    auto maskLambda = [](uint32_t prefix)
    { return 0xFFFFFFFF << (32 - prefix); };
    return ip & maskLambda(prefix);
}

uint32_t Utility::strToIP(string &ip)
{
    myArray<string> octets;
    string octet;
    stringstream ss(ip);
    while (getline(ss, octet, '.'))
    {
        octets.push_back(octet);
    }
    return (stoi(octets[0]) << 24) + (stoi(octets[1]) << 16) + (stoi(octets[2]) << 8) + stoi(octets[3]);
}

bool Utility::isIP(string &ip)
{
    myArray<string> octets;
    string octet;
    stringstream ss(ip);
    while (getline(ss, octet, '.'))
    {
        octets.push_back(octet);
    }
    if (octets.size() != 4)
    {
        return false;
    }
    for (string octet : octets)
    {
        if (stoi(octet) < 0 || stoi(octet) > 255)
        {
            return false;
        }
    }
    return true;
}

bool Utility::isPrefix(string &prefix)
{
    try
    {
        int tryPrefix = stoi(prefix);
        if (tryPrefix < 0 || tryPrefix > 32)
        {
            return false;
        }
        return true;
    }
    catch (const std::invalid_argument &e)
    {
        return false;
    }
    catch (const std::out_of_range &e)
    {
        return false;
    }
}

int Utility::getOctet(const uint32_t &ip, int index)
{
    if (index < 0 || index >= 4)
    {
        std::cerr << "Error: Index out of range." << std::endl;
        return -1;
    }

    int shift = 24 - (index * 8);
    return (ip >> shift) & 0xFF;
}

myArray<RouterRecord> Utility::readFromFile(string &filePath)
{
    myArray<RouterRecord> records;
    Utility util = Utility();

    ifstream file(filePath);
    if (!file)
    {
        std::cerr << "Error: Could not open the file." << std::endl;
        return myArray<RouterRecord>();
    }

    cout << "File opened successfully." << endl;

    int count = 0;
    string line;
    while (getline(file, line))
    {
        myArray<string> fields;
        string field;
        stringstream ss(line);
        while (getline(ss, field, ','))
        {
            fields.push_back(field);
        }
        if (fields.size() == 6)
        {
            try
            {
                records.push_back(RouterRecord(
                    util.getIPAdd(fields[2]),
                    util.getPrefix(fields[3]),
                    util.getNextHop(fields[5]),
                    util.getSeconds(fields[1]),
                    util.getMinutes(fields[1]),
                    util.getHours(fields[1])));
            }
            catch (const std::exception &e)
            {
                std::cerr << "Error: Exception occurred while processing record at line: " << count << ". " << e.what() << std::endl;
            }
        }
        else
        {
            std::cerr << "Error: Incorrect number of fields in the record at line: " << count << std::endl;
        }
        count++;
    }

    cout << "Records read: " << records.size() << endl;

    file.close();

    return records;
}

bool Utility::compareOctets(int ip1, int ip2, int prefix)
{
    if (prefix < 0 || prefix > 8)
    {
        std::cerr << "Error: Invalid prefix length." << std::endl;
        return false;
    }
    if (prefix == 0)
    {
        return true;
    }

    return ((ip1 >> (8 - prefix)) == (ip2 >> (8 - prefix)));
}

string Utility::IPintToString(uint32_t ip)
{
    stringstream ss;
    ss << ((ip >> 24) & 0xFF) << "."
       << ((ip >> 16) & 0xFF) << "."
       << ((ip >> 8) & 0xFF) << "."
       << (ip & 0xFF);
    return ss.str();
}
