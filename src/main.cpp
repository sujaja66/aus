#include "../include/DataManager.h"
#include "../include/utils/Utility.h"
#include "../include/utils/Filter.h"
#include "../include/RouterRecord.h"

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <QApplication>
#include <QFileDialog>
#include <QString>
#include <limits>

using namespace std;

DataManager dataManager = DataManager();

class ConsoleOutput
{
public:
    static void runClearScreen()
    {
        system("clear");
    }

private:
    static Utility util;

    static void menu()
    {
        cout << "\n===== MAIN MENU =====\n";
        cout << "1. Enter searching mode\n";
        cout << "2. Enter tree navigation mode\n";
        cout << "3. Enter sorting mode\n";
        cout << "4. Print the entire tree\n";
        cout << "5. Clear the screen\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
    }

    static void searchMenu()
    {
        cout << "\n===== SEARCH MENU =====\n";
        cout << "1. Search by IP\n";
        cout << "2. Search by Prefix\n";
        cout << "3. Search by Next Hop\n";
        cout << "4. Search by Lifetime\n";
        cout << "5. Clear the screen\n";
        cout << "0. Back to main menu\n";
        cout << "Enter your choice: ";
    }

    static void printTreeMenu()
    {
        cout << "\n===== TREE NAVIGATION MENU =====\n";
        cout << "1. Print tree (post order)\n";
        cout << "2. Print tree (pre order)\n";
        cout << "3. Print subtree from current node\n";
        cout << "4. Print current node details\n";
        cout << "5. Move up to parent node\n";
        cout << "6. Move down to child node\n";
        cout << "7. Filter results from current node\n";
        cout << "8. Clear the screen\n";
        cout << "0. Back to main menu\n";
        cout << "Enter your choice: ";
    }

    static void sortingMenu()
    {
        cout << "\n===== SORTING MENU =====\n";
        cout << "1. Sort all records by Prefix (display only)\n";
        cout << "2. Sort all records by Lifetime (display only)\n";
        cout << "3. Sort current node records by Prefix (display only)\n";
        cout << "4. Sort current node records by Lifetime (display only)\n";
        cout << "5. Save sorted records by Prefix to file\n";
        cout << "6. Save sorted records by Lifetime to file\n";
        cout << "7. Save current node records by Prefix to file\n";
        cout << "8. Save current node records by Lifetime to file\n";
        cout << "9. Clear the screen\n";
        cout << "0. Back to main menu\n";
        cout << "Enter your choice: ";
    }

    static int readNumberInRange(int lower, int upper)
    {
        int number;
        bool valid = false;

        while (!valid)
        {
            cin >> number;
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Please enter a number between " << lower << " and " << upper << ": ";
                continue;
            }

            if (number >= lower && number <= upper)
            {
                valid = true;
            }
            else
            {
                cout << "Number out of range. Please enter a number between " << lower << " and " << upper << ": ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }

        return number;
    }

    static void searchDataStructureChoice(const string &searchType, void (*treeSearchMethod)(), void (*manualSearchMethod)())
    {
        runClearScreen();
        cout << "Choose data structure to search " << searchType << " in:\n";
        cout << "1. Using Tree\n";
        cout << "2. Manually using Array\n";
        cout << "0. Back to search menu\n";
        cout << "Enter your choice: ";

        int choice = readNumberInRange(0, 2);
        if (choice != 0)
        {
            switch (choice)
            {
            case 1:
                treeSearchMethod();
                break;
            case 2:
                manualSearchMethod();
                break;
            }
        }
    }

    static void searchByIP()
    {
        runClearScreen();
        cout << "Choose data structure to search in:\n";
        cout << "1. Using Tree\n";
        cout << "2. Manually using Array\n";
        cout << "0. Back to search menu\n";
        cout << "Enter your choice: ";

        int choice = readNumberInRange(0, 2);
        if (choice != 0)
        {
            switch (choice)
            {
            case 1:
                searchInTree();
                break;
            case 2:
                searchIPManually();
                break;
            }
        }
    }

    static void searchInTree()
    {
        runClearScreen();
        cout << "Enter IP address: ";
        string ip;
        cin >> ip;

        while (!util.isIP(ip))
        {
            cout << "Invalid IP address format.\n";
            cout << "Please enter a valid IP address: ";
            cin >> ip;
        }

        uint32_t ipInt = util.getIPAdd(ip);
        cout << "Enter prefix: ";
        int prefix = readNumberInRange(0, 32);

        dataManager.searchByIPTree(ipInt, prefix);
    }

    static void searchIPManually()
    {
        runClearScreen();
        cout << "Enter IP address: ";
        string ip;
        cin >> ip;

        while (!util.isIP(ip))
        {
            cout << "Invalid IP address format.\n";
            cout << "Please enter a valid IP address: ";
            cin >> ip;
        }

        uint32_t ipInt = util.getIPAdd(ip);
        cout << "Enter prefix: ";
        int prefix = readNumberInRange(0, 32);

        dataManager.searchByIP(ipInt, prefix);
    }

    static void searchByPrefix()
    {
        runClearScreen();
        cout << "Choose data structure to search in:\n";
        cout << "1. Using Tree\n";
        cout << "2. Manually using Array\n";
        cout << "0. Back to search menu\n";
        cout << "Enter your choice: ";

        int choice = readNumberInRange(0, 2);
        if (choice != 0)
        {
            switch (choice)
            {
            case 1:
                searchPrefixInTree();
                break;
            case 2:
                searchPrefixManually();
                break;
            }
        }
    }

    static void searchPrefixInTree()
    {
        runClearScreen();
        cout << "Enter prefix: ";
        string prefix;
        cin >> prefix;

        while (!util.isPrefix(prefix))
        {
            cout << "Invalid prefix format.\n";
            cout << "Please enter a valid prefix: ";
            cin >> prefix;
        }

        dataManager.searchByPrefixTree(stoi(prefix));
    }

    static void searchPrefixManually()
    {
        runClearScreen();
        cout << "Enter prefix: ";
        string prefix;
        cin >> prefix;

        while (!util.isPrefix(prefix))
        {
            cout << "Invalid prefix format.\n";
            cout << "Please enter a valid prefix: ";
            cin >> prefix;
        }

        dataManager.searchByPrefix(stoi(prefix));
    }

    static void searchByNextHop()
    {
        runClearScreen();
        cout << "Choose data structure to search in:\n";
        cout << "1. Using Tree\n";
        cout << "2. Using HashMap\n";
        cout << "3. Manually using Array\n";
        cout << "0. Back to search menu\n";
        cout << "Enter your choice: ";
        int choice = readNumberInRange(0, 3);
        if (choice != 0)
        {
            switch (choice)
            {
            case 1:
                searchNextHopInTree();
                break;
            case 2:
                searchNextHopInHashMap();
                break;
            case 3:
                searchNextHopManually();
                break;
            }
        }
    }

    static void searchNextHopInTree()
    {
        runClearScreen();
        cout << "Enter next hop IP address: ";
        string nextHop;
        cin >> nextHop;
        while (!util.isIP(nextHop))
        {
            cout << "Invalid IP address format.\n";
            cout << "Please enter a valid next hop IP address: ";
            cin >> nextHop;
        }
        dataManager.searchByNextHopTree(stoi(nextHop));
    }

    static void searchNextHopInHashMap()
    {
        runClearScreen();
        cout << "Enter next hop IP address: ";
        string nextHop;
        cin >> nextHop;
        while (!util.isIP(nextHop))
        {
            cout << "Invalid IP address format.\n";
            cout << "Please enter a valid next hop IP address: ";
            cin >> nextHop;
        }
        dataManager.searchNextHopHashMap(nextHop);
    }

    static void searchNextHopManually()
    {
        runClearScreen();
        cout << "Enter next hop IP address: ";
        string nextHop;
        cin >> nextHop;
        while (!util.isIP(nextHop))
        {
            cout << "Invalid IP address format.\n";
            cout << "Please enter a valid next hop IP address: ";
            cin >> nextHop;
        }
        dataManager.searchByNextHop(stoi(nextHop));
    }

    static void searchByLifetime()
    {
        runClearScreen();
        cout << "Choose data structure to search in:\n";
        cout << "1. Using Tree\n";
        cout << "2. Manually using Array\n";
        cout << "0. Back to search menu\n";
        cout << "Enter your choice: ";

        int choice = readNumberInRange(0, 2);
        if (choice != 0)
        {
            switch (choice)
            {
            case 1:
                searchLifetimeInTree();
                break;
            case 2:
                searchLifetimeManually();
                break;
            }
        }
    }

    static void collectLifetimeValues(int &minH, int &minM, int &minS, int &maxH, int &maxM, int &maxS)
    {
        cout << "Enter minimum hours: ";
        cin >> minH;
        while (minH < 0)
        {
            cout << "Lifetime cannot be negative.\n";
            cout << "Please enter a valid lifetime: ";
            cin >> minH;
        }

        cout << "Enter minimum minutes: ";
        cin >> minM;
        while (minM < 0)
        {
            cout << "Lifetime cannot be negative.\n";
            cout << "Please enter a valid lifetime: ";
            cin >> minM;
        }

        cout << "Enter minimum seconds: ";
        cin >> minS;
        while (minS < 0)
        {
            cout << "Lifetime cannot be negative.\n";
            cout << "Please enter a valid lifetime: ";
            cin >> minS;
        }

        int minLifetime = minH * 3600 + minM * 60 + minS;

        cout << "Enter maximum hours: ";
        cin >> maxH;
        while (maxH < 0)
        {
            cout << "Lifetime cannot be negative.\n";
            cout << "Please enter a valid lifetime: ";
            cin >> maxH;
        }

        cout << "Enter maximum minutes: ";
        cin >> maxM;
        while (maxM < 0)
        {
            cout << "Lifetime cannot be negative.\n";
            cout << "Please enter a valid lifetime: ";
            cin >> maxM;
        }

        cout << "Enter maximum seconds: ";
        cin >> maxS;
        while (maxS < 0)
        {
            cout << "Lifetime cannot be negative.\n";
            cout << "Please enter a valid lifetime: ";
            cin >> maxS;
        }

        int maxLifetime = maxH * 3600 + maxM * 60 + maxS;

        while (maxLifetime < minLifetime)
        {
            cout << "Maximum lifetime must be greater than or equal to minimum lifetime.\n";
            cout << "Current minimum lifetime: " << minH << "h " << minM << "m " << minS << "s (" << minLifetime << " seconds)\n";
            cout << "Please re-enter maximum lifetime values:\n";

            cout << "Enter maximum hours: ";
            cin >> maxH;
            cout << "Enter maximum minutes: ";
            cin >> maxM;
            cout << "Enter maximum seconds: ";
            cin >> maxS;

            maxLifetime = maxH * 3600 + maxM * 60 + maxS;
        }
    }

    static void searchLifetimeInTree()
    {
        runClearScreen();

        int minH, minM, minS, maxH, maxM, maxS;
        collectLifetimeValues(minH, minM, minS, maxH, maxM, maxS);

        dataManager.searchByLifetimeTree(hours(maxH), minutes(maxM), seconds(maxS), hours(minH), minutes(minM), seconds(minS));
    }

    static void searchLifetimeManually()
    {
        runClearScreen();

        int minH, minM, minS, maxH, maxM, maxS;
        collectLifetimeValues(minH, minM, minS, maxH, maxM, maxS);

        dataManager.searchByLifetime(hours(maxH), minutes(maxM), seconds(maxS), hours(minH), minutes(minM), seconds(minS));
    }

    static void filterFromCurrentNode()
    {
        runClearScreen();
        cout << "=== Filter from Current Node ===\n";
        cout << "1. Filter by IP\n";
        cout << "2. Filter by Prefix\n";
        cout << "3. Filter by Next Hop\n";
        cout << "4. Filter by Lifetime\n";
        cout << "0. Back\n";
        cout << "Enter your choice: ";

        int choice = readNumberInRange(0, 4);
        switch (choice)
        {
        case 1:
            filterByIPFromCurrentNode();
            break;
        case 2:
            filterByPrefixFromCurrentNode();
            break;
        case 3:
            filterByNextHopFromCurrentNode();
            break;
        case 4:
            filterByLifetimeFromCurrentNode();
            break;
        }
    }

    static void filterByIPFromCurrentNode()
    {
        runClearScreen();
        cout << "Enter IP address to filter by: ";
        string ip;
        cin >> ip;

        while (!util.isIP(ip))
        {
            cout << "Invalid IP address format.\n";
            cout << "Please enter a valid IP address: ";
            cin >> ip;
        }

        uint32_t ipInt = util.getIPAdd(ip);
        cout << "Enter prefix: ";
        int prefix = readNumberInRange(0, 32);

        dataManager.filterByIPFromNode(ipInt, prefix);
    }

    static void filterByPrefixFromCurrentNode()
    {
        runClearScreen();
        cout << "Enter prefix to filter by: ";
        string prefix;
        cin >> prefix;

        while (!util.isPrefix(prefix))
        {
            cout << "Invalid prefix format.\n";
            cout << "Please enter a valid prefix: ";
            cin >> prefix;
        }

        dataManager.filterByPrefixFromNode(stoi(prefix));
    }

    static void filterByNextHopFromCurrentNode()
    {
        runClearScreen();
        cout << "Enter next hop IP to filter by: ";
        string nextHop;
        cin >> nextHop;

        while (!util.isIP(nextHop))
        {
            cout << "Invalid IP address format.\n";
            cout << "Please enter a valid next hop IP address: ";
            cin >> nextHop;
        }

        dataManager.filterByNextHopFromNode(stoi(nextHop));
    }

    static void filterByLifetimeFromCurrentNode()
    {
        runClearScreen();

        int minH, minM, minS, maxH, maxM, maxS;
        collectLifetimeValues(minH, minM, minS, maxH, maxM, maxS);

        dataManager.filterByLifetimeFromNode(hours(maxH), minutes(maxM), seconds(maxS), hours(minH), minutes(minM), seconds(minS));
    }

    static void runMoveDown()
    {
        int maxChilds = dataManager.childCount();

        if (maxChilds == 0)
        {
            cout << "Current node has no children.\n";
            cout << "Press Enter to continue...";
            cin.ignore();
            cin.get();
            return;
        }

        cout << "Current node has " << maxChilds << " child(ren):\n";

        for (int i = 0; i < maxChilds; i++)
        {
            cout << "Child " << i << ": ";
            dataManager.printChildInfo(i);
            cout << "\n";
        }

        cout << "\nEnter child number (0-" << maxChilds - 1 << ") to navigate to: ";

        int choice = readNumberInRange(0, maxChilds - 1);
        dataManager.moveDown(choice);

        cout << "Moved to child " << choice << "\n";
        cout << "Press Enter to continue...";
        cin.ignore();
        cin.get();
    }

public:
    static void runMenu()
    {
        menu();
        int choice = readNumberInRange(0, 5);

        while (choice != 0)
        {
            switch (choice)
            {
            case 1:
                runSearchMenu();
                break;
            case 2:
                runPrintTreeMenu();
                break;
            case 3:
                runSortingMenu();
                break;
            case 4:
                dataManager.printTree();
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            case 5:
                runClearScreen();
                break;
            }

            menu();
            choice = readNumberInRange(0, 5);
        }

        cout << "Exiting program...\n";
    }

    static void runSearchMenu()
    {
        runClearScreen();
        searchMenu();
        int choice = readNumberInRange(0, 5);

        while (choice != 0)
        {
            switch (choice)
            {
            case 1:
                searchByIP();
                break;
            case 2:
                searchByPrefix();
                break;
            case 3:
                searchByNextHop();
                break;
            case 4:
                searchByLifetime();
                break;
            case 5:
                runClearScreen();
                break;
            }

            searchMenu();
            choice = readNumberInRange(0, 5);
        }
    }

    static void runPrintTreeMenu()
    {
        runClearScreen();
        printTreeMenu();
        int choice = readNumberInRange(0, 8);

        while (choice != 0)
        {
            switch (choice)
            {
            case 1:
                dataManager.printTree();
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            case 2:
                dataManager.printTreePreOrder();
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            case 3:
                dataManager.printTreeCureentNode();
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            case 4:
                dataManager.printCurrentNode();
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            case 5:
                dataManager.moveUp();
                cout << "Moved up to parent node.\n";
                cout << "Press Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            case 6:
                runMoveDown();
                break;
            case 7:
                filterFromCurrentNode();
                break;
            case 8:
                runClearScreen();
                break;
            }

            printTreeMenu();
            choice = readNumberInRange(0, 8);
        }
    }

    static void runSortingMenu()
    {
        runClearScreen();
        sortingMenu();
        int choice = readNumberInRange(0, 9);

        while (choice != 0)
        {
            switch (choice)
            {
            case 1:
                runClearScreen();
                dataManager.sortRecordsByPrefix();
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            case 2:
                runClearScreen();
                dataManager.sortRecordsByTime();
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            case 3:
                runClearScreen();
                dataManager.sortCurrentNodeByPrefix();
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            case 4:
                runClearScreen();
                dataManager.sortCurrentNodeByTime();
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            case 5:
            {
                runClearScreen();
                cout << "Enter base filename (without extension): ";
                string filename5;
                cin >> filename5;
                dataManager.saveSortedRecordsByPrefix("../data/" + filename5);
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            }
            case 6:
            {
                runClearScreen();
                cout << "Enter base filename (without extension): ";
                string filename6;
                cin >> filename6;
                dataManager.saveSortedRecordsByTime("../data/" + filename6);
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            }
            case 7:
            {
                runClearScreen();
                cout << "Enter base filename (without extension): ";
                string filename7;
                cin >> filename7;
                dataManager.saveSortedCurrentNodeByPrefix("../data/" + filename7);
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            }
            case 8:
            {
                runClearScreen();
                cout << "Enter base filename (without extension): ";
                string filename8;
                cin >> filename8;
                dataManager.saveSortedCurrentNodeByTime("../data/" + filename8);
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            }
            case 9:
                runClearScreen();
                break;
            }

            sortingMenu();
            choice = readNumberInRange(0, 9);
        }
    }
};


std::string openFileDialog()
{
    QString fileName = QFileDialog::getOpenFileName(
        nullptr,
        "Open File",
        "",
        "All Files (*.*)");

    return fileName.toStdString();
}


Utility ConsoleOutput::util = Utility();

int main(int argc, char *argv[])
{
    string filePath = "../data/RT.txt";

    // QApplication app(argc, argv);
    // string filePath = openFileDialog();

    ConsoleOutput::runClearScreen();

    if (filePath.empty())
    {
        cout << "No file selected" << endl;
        cout << "Using default file path: " << "../data/RT.txt" << endl;
        filePath = "../data/RT.txt";
    }

    cout << "Loading router data from: " << filePath << endl;
    dataManager.read(filePath);

    cout << "Building routing tree..." << endl;
    dataManager.createTree();

    cout << "Building hash map..." << endl;
    dataManager.createHashMap();

    cout << "Router application initialized successfully!" << endl;
    ConsoleOutput::runMenu();

    return 0;
}