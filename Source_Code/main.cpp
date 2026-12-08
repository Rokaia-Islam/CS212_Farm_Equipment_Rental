#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include "RentalSystem.h"
using namespace std;

int readInt(const string &prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof())
            exit(0);
        cout << "[Error] please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string &prompt)
{
    double value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof())
            exit(0);
        cout << "[Error] please enter number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readLine(const string &prompt)
{
    string text;
    cout << prompt;
    if (!getline(cin, text))
        exit(0);
    return text;
}

void runDisplayMenu(RentalSystem &rs)
{
    int choice;
    do
    {
        cout << "\n============ DISPLAY MENU============\n"
                "1. Sorted by daily rate    5.Return history \n"
                "2. Available equipment     6.BST inorder\n"
                "3. Rented equipment        7.BST preorder\n"
                "4.  Pending requests       8.System summary \n"
                "0. Sorted by daily rate     \n";

        choice = readInt("Enter your choice: ");
        switch (choice)
        {
        case 1:
            rs.displaySortedByRate();
            break;
        case 2:
            rs.displayAvailable();
            break;
        case 3:
            rs.displayRented();
            break;
        case 4:
            rs.displayPendingRequest();
            break;
        case 5:
            rs.displayReturnHistory();
            break;
        case 6:
            rs.displayInorder();
            break;
        case 7:
            rs.displayPreorder();
            break;
        case 8:
            rs.displaySummary();
            break;
        case 0:
            break;

        default:
            cout << "[Error] Invalid choice (0-8).\n";
        }

    } while (choice != 0);
}