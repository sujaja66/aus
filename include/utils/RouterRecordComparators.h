#pragma once
#include "../dataStructures/myArray.h"
#include "../RouterRecord.h"

#include <iostream>
#include <iomanip>
#include <functional>
#include <chrono>

class RouterRecordComparators
{
public:
    static auto comparePrefix()
    {
        return [](const RouterRecord &a, const RouterRecord &b) -> int
        {
            uint32_t prefixA = a.getPrefix();
            uint32_t prefixB = b.getPrefix();

            auto createMask = [](uint32_t prefix) -> uint32_t
            {
                if (prefix == 0)
                    return 0;
                return 0xFFFFFFFF << (32 - prefix);
            };

            uint32_t networkA = a.getIpAdd() & createMask(prefixA);
            uint32_t networkB = b.getIpAdd() & createMask(prefixB);

            if (networkA < networkB)
                return -1;
            if (networkA > networkB)
                return 1;

            if (prefixA < prefixB)
                return -1;
            if (prefixA > prefixB)
                return 1;

            return 0;
        };
    }

    static auto compareTime()
    {
        return [](const RouterRecord &a, const RouterRecord &b) -> int
        {
            auto lifetimeA = a.getLifetime().count();
            auto lifetimeB = b.getLifetime().count();

            if (lifetimeA < lifetimeB)
                return -1;
            if (lifetimeA > lifetimeB)
                return 1;

            return 0;
        };
    }
};

class SortingResultsDisplay
{
private:
    static std::string formatIP(uint32_t ip)
    {
        return std::to_string((ip >> 24) & 0xFF) + "." +
               std::to_string((ip >> 16) & 0xFF) + "." +
               std::to_string((ip >> 8) & 0xFF) + "." +
               std::to_string(ip & 0xFF);
    }

public:
    static void displayPrefixSorted(const myArray<RouterRecord> &records)
    {
        std::cout << "\n=== Records sorted by Prefix ===" << std::endl;
        std::cout << "Format: Network/Prefix [NextHop] (Lifetime)" << std::endl;
        std::cout << "Sorted by: Network address, then prefix length" << std::endl;
        std::cout << "----------------------------------------" << std::endl;

        for (size_t i = 0; i < records.size(); i++)
        {
            const auto &record = records[i];

            uint32_t prefix = record.getPrefix();
            uint32_t mask = (prefix == 0) ? 0 : (0xFFFFFFFF << (32 - prefix));
            uint32_t network = record.getIpAdd() & mask;

            std::cout << std::setw(3) << (i + 1) << ". "
                      << formatIP(network) << "/" << prefix
                      << " [" << formatIP(record.getNextHop()) << "]"
                      << " (" << record.getLifetime().count() << "s)"
                      << std::endl;
        }
    }

    static void displayTimeSorted(const myArray<RouterRecord> &records)
    {
        std::cout << "\n=== Records sorted by Lifetime ===" << std::endl;
        std::cout << "Format: IP/Prefix [NextHop] (Lifetime)" << std::endl;
        std::cout << "Sorted by: Lifetime (ascending)" << std::endl;
        std::cout << "----------------------------------------" << std::endl;

        for (size_t i = 0; i < records.size(); i++)
        {
            const auto &record = records[i];

            std::cout << std::setw(3) << (i + 1) << ". "
                      << formatIP(record.getIpAdd()) << "/" << record.getPrefix()
                      << " [" << formatIP(record.getNextHop()) << "]"
                      << " (" << record.getLifetime().count() << "s)"
                      << std::endl;
        }
    }
};