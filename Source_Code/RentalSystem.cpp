#include <iostream>
#include <string>
#include <cctype>
#include "Records.h"
#include "BST.h"
#include "Equipment_List.h"
#include "Queue.h"
#include "ReturnStack.h"
#include "RentalSystem.h"
using namespace std;

bool RentalSystem::checkPositiveInt(int value, const string &fieldName) const
{
    if (value <= 0)
    {
        cout << "[Error] " << fieldName << " must be greater than 0 \n";
        return false;
    }
    return true;
}
bool RentalSystem::checkPositiveNumber(double value, const string &fieldName) const
{
    if (value <= 0)
    {
        cout << "[Error] " << fieldName << " must be greater than 0 \n";
        return false;
    }
    return true;
}
bool RentalSystem::checkNotEmpty(const string &value, const string &fieldName) const
{
    if (value.empty())
    {
        cout << "[Error] " << fieldName << " cannot be empty.\n";
        return false;
    }
    return true;
}

bool RentalSystem::checkEquipmentInfo(const string &name, const string &type, double rate) const
{
    return checkNotEmpty(name, "Name") &&
           checkNotEmpty(type, "Type") &&
           checkPositiveNumber(rate, "Daily rate");
}
bool RentalSystem::checkEquipmentExists(int id)
{
    if (inventory.findById(id) == nullptr || equipmentTree.findEquipment(id) == nullptr)
    {
        cout << "[Error] Equipment with ID " << id << " was not found \n";

        return false;
    }
    return true;
}
bool RentalSystem::addEquipment(const Equipment &input)

{
    // add to linkedlist
    if (!checkPositiveInt(input.id, "ID") || !checkEquipmentInfo(input.name, input.type, input.dailyRate))
    {
        return false;
    }

    if (inventory.findById(input.id) != nullptr || equipmentTree.findEquipment(input.id) != nullptr)
    {
        cout << "[Error] Equipment with ID " << input.id << " already exists \n";
        return false;
    }
    Equipment e = input;
    e.isRented = false;
    e.rentedBy = "";
    e.rentedDays = 0;

    if (!inventory.addEquipment(e))
    {
        cout << "[Error] Could not add equipment to Linkedlist  \n";
        return false;
    }
    // add to BST
    if (!equipmentTree.insertEquipment(e))
    {
        cout << "[Error] Could not add equipment to BST . Undoing list insert \n";
        inventory.deleteById(e.id);
        return false;
    }
    return true;
}
bool RentalSystem::deleteEquipment(int id)
{
    if (!checkPositiveInt(id, "ID") || !checkEquipmentExists(id))
    {
        return false;
    }
    Equipment *foundList = inventory.findById(id);
    Equipment *foundTree = equipmentTree.findEquipment(id);

    // check if equipment is rented
    if (foundList->isRented || foundTree->isRented)
    {
        cout << "[Error] Equipment with ID:" << id << " is currently rented and cannot be deleted.\n";
        return false;
    }

    Equipment backup = *foundList;

    if (!inventory.deleteById(id))
    {
        cout << "[Error] Could not delete equipment from linked list.\n";
        return false;
    }
    // Delete from BST
    if (!equipmentTree.removeEquipment(id))
    {
        cout << "[Error] Could not delete equipment from BST. Restoring list.\n";
        inventory.addEquipment(backup);
        return false;
    }
    return true;
}

bool RentalSystem::updateEquipment(int id, const string &newName, const string &newType, double newRate)
{

    if (!checkPositiveInt(id, "ID") || !checkEquipmentInfo(newName, newType, newRate) || !checkEquipmentExists(id))
    {
        return false;
    }

    equipmentTree.updateEquipment(id, newName, newType, newRate);
    inventory.updateEquipment(id, newName, newType, newRate);
    return true;
}

double RentalSystem::calculateCost(int id, int days) const
{
    Equipment *e = equipmentTree.findEquipment(id);
    if (e == nullptr)
    {
        cout << "[Error] Equipment with ID " << id << " was not found.\n";
        return -1;
    }
    if (days < 1)
    {
        return -1;
    }
    return e->dailyRate * days;
}

bool RentalSystem::submitRequest(const RentalRequest &req)
{
    if (!checkPositiveInt(req.requestId, "Request ID") ||
        !checkNotEmpty(req.customerName, "Customer name") ||
        !checkPositiveInt(req.days, "Number of days") ||
        !checkEquipmentExists(req.equipmentId))
    {
        return false;
    }

    if (rentalQueue.contains(req.requestId))
    {
        cout << "[Error] Request ID " << req.requestId << " is already in the queue.\n";
        return false;
    }

    rentalQueue.Enqueue(req);
    return true;
}
bool RentalSystem::processNextRequest(RentalRequest &processed, double &cost)
{
    RentalRequest next;
    if (!rentalQueue.Front(next))
    {
        return false;
    }
    Equipment *listEquipment = inventory.findById(next.equipmentId);
    Equipment *treeEquipment = equipmentTree.findEquipment(next.equipmentId);
    if (listEquipment == nullptr && treeEquipment == nullptr)
    {
        cout << "[Error] Equipment with ID: " << next.equipmentId << " no longer exists.\n"
             << "Request #" << next.requestId << " was removed from the queue \n";
        rentalQueue.Dequeue(processed);
        return false;
    }
    if (listEquipment == nullptr || treeEquipment == nullptr)
    {
        cout << "[Error]  Linkedlist and Bst do not match for equipment:" << next.equipmentId << ".\n";
        return false;
    }
    if (listEquipment->isRented || treeEquipment->isRented)
    {

        cout << "[Error] Equipment with ID: " << next.equipmentId << " is already rented\n"
             << "Request #" << next.requestId << " must wait . \n";

        return false;
    }
    if (!inventory.rentEquipment(next.equipmentId, next.customerName))
    {
        cout << "[Error] Could not rent equipment in the Linkedlist . \n";

        return false;
    }
    if (!equipmentTree.rentEquipment(next.equipmentId, next.customerName))
    {
        cout << "[Error] Could not rent equipment to BST . Undoing list rent \n";
        inventory.returnEquipment(next.equipmentId);
        return false;
    }

    listEquipment->rentedDays = next.days;
    treeEquipment->rentedDays = next.days;

    cost = calculateCost(next.equipmentId, next.days);
    rentalQueue.Dequeue(processed);
    return true;
}

// update it

bool RentalSystem::returnEquipment(int id, ReturnRecord &result)
{
    if (returnHistory.isFull())
    {
        cout << "[Error] Return history is full (max 50 records).\n";
        return false;
    }

    if (!checkEquipmentExists(id))
    {
        return false;
    }

    Equipment *t = equipmentTree.findEquipment(id);
    Equipment *e = inventory.findById(id);
    if (!t->isRented || !e->isRented)
    {
        cout << "[Error] Equipment with ID " << id << " is not rented, so it cannot be returned.\n";
        return false;
    }

    string customer = t->rentedBy;
    int days = t->rentedDays;
    double cost = t->dailyRate * days;

    equipmentTree.returnEquipment(id);
    inventory.returnEquipment(id);
    t->rentedDays = 0;
    e->rentedDays = 0;

    result.equipmentId = id;
    result.customerName = customer;
    result.days = days;
    result.totalCost = cost;
    returnHistory.push(result);
    return true;
}

bool RentalSystem::undoLastReturn()
{
    ReturnRecord last;
    if (!returnHistory.pop(last))
    {
        cout << "[Error] Nothing to undo. Return history is empty.\n";
        return false;
    }

    Equipment *t = equipmentTree.findEquipment(last.equipmentId);
    Equipment *e = inventory.findById(last.equipmentId);

    if (t == nullptr || e == nullptr)
    {
        cout << "[Error] Equipment with ID " << last.equipmentId << " no longer exists. The record was discarded.\n";
        return false;
    }

    if (t->isRented || e->isRented)
    {
        cout << "[Error] Equipment with ID " << last.equipmentId
             << " was rented again by someone else. cannot undo.\n";
        returnHistory.push(last);
        return false;
    }

    equipmentTree.rentEquipment(last.equipmentId, last.customerName);
    inventory.rentEquipment(last.equipmentId, last.customerName);

    t->rentedDays = last.days;
    e->rentedDays = last.days;
    return true;
}
//======display=====
void RentalSystem::displayInorder() const
{

    if (equipmentTree.isempty())
    {
        cout << "Catalog is empty." << endl;
        return;
    }

    cout << "=== BST Inorder Traversal (Sorted by ID) ===" << endl;
    equipmentTree.inorder(equipmentTree.root);
}

void RentalSystem::displayPreorder() const
{
    if (equipmentTree.isempty())
    {
        cout << "Catalog is empty." << endl;
        return;
    }

    cout << "=== BST Preorder Traversal (Root-First Order) ===" << endl;
    equipmentTree.preorder(equipmentTree.root);
}

void RentalSystem::displayPendingRequest() const
{
    if (rentalQueue.isEmpty())
    {
        cout << "No pending rental requests." << endl;
        return;
    }

    cout << "=== Pending Rental Requests (Total: " << rentalQueue.size() << ") ===" << endl;

    RentalRequest nextReq;
    if (rentalQueue.Front(nextReq))
    {
        cout << "[Next in line] Request #" << nextReq.requestId
             << " | Customer: " << nextReq.customerName
             << " | Equipment ID: " << nextReq.equipmentId
             << " | Days: " << nextReq.days << "\n\n";
    }

    rentalQueue.Display();
}

void RentalSystem::displayReturnHistory() const
{
    if (returnHistory.isEmpty())
    {
        cout << "Return history is empty." << endl;
        return;
    }

    cout << "=== Return History (Total: " << returnHistory.size() << ") ===\n"
         << endl;
    returnHistory.display();
}

void RentalSystem::displaySummary() const
{

    cout << "================ SYSTEM SUMMARY ================\n";

    // bst
    cout << "BST Catalog :" << equipmentTree.countNodes(equipmentTree.root) << " items";
    if (equipmentTree.isempty())
    {
        cout << " (Empty)";
    }
    else
        cout << " (Height: " << equipmentTree.height(equipmentTree.root) << ")";
    cout << "\n";

    // list
    cout << "Linked List : " << inventory.size() << " items"
         << (inventory.isEmpty() ? " (Empty)" : "") << "\n";

    cout << "Pending Queue : " << rentalQueue.size() << " requests"
         << (rentalQueue.isEmpty() ? " (Empty)" : "") << "\n";

    cout << "Return Stack : " << returnHistory.size() << " records"
         << (returnHistory.isEmpty() ? " (Empty)" : "") << "\n";

    cout << "==================================================\n";
}
void RentalSystem::displayAvailable() const
{
    if (inventory.isEmpty())
    {
        cout << "Inventory is empty." << endl;
        return;
    }
    cout << "Available Equipment : " << inventory.countAvailable() << "\n";
    inventory.displayAvailable();
}
void RentalSystem::displayRented() const
{
    if (inventory.isEmpty())
    {
        cout << "Inventory is empty." << endl;
        return;
    }
    cout << "Rented Equipment : " << inventory.countRented() << "\n";
    inventory.displayRented();
}

// searching and sorting part
std::string toLower(std::string s)
{
    for (std::size_t i = 0; i < s.length(); i++)
    {
       std::tolower(static_cast<unsigned char>(s[i]));
    }
    return s;
}

bool RentalSystem::searchByid(int id) const
{
    if (!checkPositiveInt(id, "ID"))
    {
        return false;
    }
    node *found = equipmentTree.search(equipmentTree.root, id);
    if (found == nullptr)
    {
        cout << "Equipment with ID " << id << " not found.\n";
        return false;
    }

    cout << "\n ====Equipment Found==== \n";
    equipmentTree.printEquipment(found->item);
    return true;
}

int RentalSystem::searchBytype(const string &type) const
{
    if (!checkNotEmpty(type, "Type"))
    {
        return 0;
    }
    int total = inventory.size();
    if (total == 0)
    {
        cout << "Catalog is empty. \n";
        return 0;
    }

    Equipment *arr = new Equipment[total];
    int copied = inventory.copytoArray(arr, total);

    string targetType = toLower(type);
    int matches = 0;

    cout << "\n ====Equipment Matching Type: " << type << " ====\n";
    for (int i = 0; i < copied; i++)
    {
        if (toLower(arr[i].type) == targetType)
        {
            equipmentTree.printEquipment(arr[i]);
            matches++;
        }
    }

    if (matches == 0)
    {
        cout << "No Equipment found of type \"" << type << "\".\n";
    }

    delete[] arr;
    return matches;
}

void RentalSystem::displaySortedByRate() const
{
    int total = inventory.size();
    if (total == 0)
    {
        cout << "Catalog is Empty.\n";
        return;
    }
    Equipment *arr = new Equipment[total];
    int copied = inventory.copytoArray(arr, total);

    for (int i = 0; i < copied - 1; i++)
    {
        bool swapped = false;
        for (int j = 0; j < copied - i - 1; j++)
        {
            if (arr[j].dailyRate > arr[j + 1].dailyRate)
            {
                Equipment temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped)
        {
            break;
        }
    }
    cout << "\n ====Equipment Sorted by Daily Rate Ascendingly==== \n";
    for (int i = 0; i < copied; i++)
    {
        equipmentTree.printEquipment(arr[i]);
    }
    delete[] arr;
}



