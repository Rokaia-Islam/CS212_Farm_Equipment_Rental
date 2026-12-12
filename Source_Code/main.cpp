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
        cout << "[Error] Please enter a whole number.\n";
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
        cout << "[Error] Please enter a number.\n";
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
        cout << "\n============ DISPLAY MENU ============\n"
                "1. Sorted by daily rate    5. Return history\n"
                "2. Available equipment     6. BST inorder\n"
                "3. Rented equipment        7. BST preorder\n"
                "4. Pending requests        8. System summary \n"
                "9. Inventory  \n"

                "0. Back to main menu\n";

        choice = readInt("Enter your choice: ");
        cout << "--------------------------------------------------------\n";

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
        case 9:
            rs.displayInventory();
            break;
        case 0:
            break;

        default:
            cout << "[Error] Invalid choice (0-8).\n";
        }

    } while (choice != 0);
}

void runMainMenu(RentalSystem &rs)
{
    int choice;

    do
    {
        cout << "\n=========== FARM EQUIPMENT RENTAL SYSTEM ===========\n"
             << "1.Add equipment\n"
             << "2.Update equipment\n"
             << "3.Delete equipment\n"
             << "4.Submit rental request\n"
             << "5.Process next request\n"
             << "6.Return equipment\n"
             << "7.Undo last return\n"
             << "8.Search by ID\n"
             << "9.Search by type\n"
             << "10.Display options...\n"
             << "0.Exit\n";
        choice = readInt("Enter your choice: ");
        cout << "--------------------------------------------------------\n";
        switch (choice)
        {
        case 1:
        {
            Equipment e{};
            e.id = readInt("Equipment ID: ");
            e.name = readLine("Name: ");
            e.type = readLine("Type: ");
            e.dailyRate = readDouble("Daily rate: ");
            if (rs.addEquipment(e))
                cout << "Equipment added successfully.\n";
            break;
        }

        case 2:
        {
            int id = readInt("ID of equipment to update: ");
            string name = readLine("New name: ");
            string type = readLine("New type: ");
            double rate = readDouble("New daily rate: ");
            if (rs.updateEquipment(id, name, type, rate))
            {
                cout << "Equipment updated successfully.\n";
            }
            break;
        }

        case 3:
        {
            if (rs.deleteEquipment(readInt("ID of equipment to delete: ")))
                cout << "Equipment deleted successfully.\n";
            break;
        }

        case 4:
        {
            RentalRequest req;
            req.requestId = readInt("Request ID: ");
            req.customerName = readLine("Customer name: ");
            req.equipmentId = readInt("Equipment ID: ");
            req.days = readInt("Number of Days: ");
            if (rs.submitRequest(req))
                cout << "Request submitted and added to the queue.\n";
            break;
        }

        case 5:
        {
            RentalRequest done;
            double cost = 0;
            if (rs.processNextRequest(done, cost))
                cout << "Request #" << done.requestId << " processed. "
                     << done.customerName << " rented equipment with ID " << done.equipmentId << " for "
                     << done.days << " day(s). Total cost: $" << cost << "\n";
            break;
        }

        case 6:
        {
            ReturnRecord rec;
            if (rs.returnEquipment(readInt("ID of equipment to return: "), rec))
                cout << "Equipment " << rec.equipmentId << " returned by " << rec.customerName
                     << ". Days: " << rec.days << ", Total: $" << rec.totalCost << "\n";

            break;
        }

        case 7:
        {
            if (rs.undoLastReturn())
                cout << "Last return was undone. Equipment is rented again.\n";
            break;
        }

        case 8:
        {
            rs.searchByid(readInt("Enter ID to search: "));
            break;
        }

        case 9:
        {
            int found = rs.searchBytype(readLine("Enter type to search: "));
            if (found > 0)
                cout << found << " item(s) found.\n";
            break;
        }

        case 10:
        {
            runDisplayMenu(rs);
            break;
        }

        case 0:
        {
            cout << "Goodbye!\n";
            break;
        }

        default:
        {
            cout << "[Error] Invalid choice(0-10).\n";
        }
        }
    } while (choice != 0);
}

int main()
{
    RentalSystem rs;
    runMainMenu(rs);
    return 0;
}
