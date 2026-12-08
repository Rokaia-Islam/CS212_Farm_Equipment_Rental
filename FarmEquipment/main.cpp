#include <iostream>
#include <string>
#include "Records.h"
#include "Equipment_List.h"
using namespace std;

static int passed = 0;
static int failed = 0;

void check(bool condition, const string &testName)
{
    if (condition)
    {
        cout << "[PASS] " << testName << "\n";
        passed++;
    }
    else
    {
        cout << "[FAIL] " << testName << "\n";
        failed++;
    }
}

// Builds an Equipment with every field set, so no member is left uninitialized.
Equipment makeEquipment(int id, const string &name, const string &type, double rate)
{
    Equipment e{};          // value-initialize: zeroes ints, doubles, and bools
    e.id = id;
    e.name = name;
    e.type = type;
    e.dailyRate = rate;
    e.isRented = false;
    e.rentedBy = "";
    e.rentedDays = 0;
    return e;
}

int main()
{
    cout << "===== LinkedList Test Suite =====\n\n";

    // ---------- 1. Empty list ----------
    cout << "--- Empty list ---\n";
    {
        LinkedList list;
        check(list.isEmpty(), "New list is empty");
        check(list.size() == 0, "New list size is 0");
        check(list.countAvailable() == 0, "Empty list has 0 available");
        check(list.countRented() == 0, "Empty list has 0 rented");
        check(list.findById(1) == nullptr, "findById on empty list returns nullptr");
        check(!list.deleteById(1), "deleteById on empty list returns false");
    }

    // ---------- 2. Adding equipment ----------
    cout << "\n--- addEquipment ---\n";
    LinkedList list;
    check(list.addEquipment(makeEquipment(1, "Camera", "Video", 25.0)),
          "Add valid item (id 1)");
    check(list.size() == 1, "Size is 1 after one add");
    check(!list.isEmpty(), "List is not empty after add");
    check(!list.addEquipment(makeEquipment(1, "Other", "Video", 10.0)),
          "Reject duplicate id");
    check(!list.addEquipment(makeEquipment(0, "Bad", "Video", 10.0)),
          "Reject id = 0");
    check(!list.addEquipment(makeEquipment(-5, "Bad", "Video", 10.0)),
          "Reject negative id");
    check(!list.addEquipment(makeEquipment(7, "Bad", "Video", 0.0)),
          "Reject dailyRate = 0");
    check(!list.addEquipment(makeEquipment(7, "Bad", "Video", -3.0)),
          "Reject negative dailyRate");
    check(!list.addEquipment(makeEquipment(7, "", "Video", 10.0)),
          "Reject empty name");
    check(!list.addEquipment(makeEquipment(7, "Bad", "", 10.0)),
          "Reject empty type");
    check(list.size() == 1, "Size still 1 after rejected adds");

    check(list.addEquipment(makeEquipment(2, "Tripod", "Accessory", 5.0)),
          "Add item id 2");
    check(list.addEquipment(makeEquipment(3, "Drone", "Aerial", 60.0)),
          "Add item id 3");
    check(list.size() == 3, "Size is 3");

    // ---------- 3. findById ----------
    cout << "\n--- findById ---\n";
    Equipment *found = list.findById(2);
    check(found != nullptr && found->name == "Tripod", "Find id 2 returns Tripod");
    check(list.findById(99) == nullptr, "Find non-existent id returns nullptr");
    check(list.findById(-1) == nullptr, "Find negative id returns nullptr");

    // ---------- 4. updateEquipment ----------
    cout << "\n--- updateEquipment ---\n";
    check(list.updateEquipment(1, "Pro Camera", "Video", 30.0),
          "Update existing item");
    found = list.findById(1);
    check(found != nullptr && found->name == "Pro Camera" && found->dailyRate == 30.0,
          "Update changed name and rate");
    check(!list.updateEquipment(99, "X", "Y", 10.0), "Update non-existent id fails");
    check(!list.updateEquipment(1, "", "Video", 10.0), "Update with empty name fails");
    check(!list.updateEquipment(1, "X", "Y", 0.0), "Update with rate 0 fails");
    check(!list.updateEquipment(0, "X", "Y", 10.0), "Update with id 0 fails");

    // ---------- 5. rentEquipment / returnEquipment ----------
    cout << "\n--- rent / return ---\n";
    check(list.rentEquipment(1, "Alice"), "Rent item 1 to Alice");
    found = list.findById(1);
    check(found != nullptr && found->isRented && found->rentedBy == "Alice",
          "Item 1 is marked rented by Alice");
    check(!list.rentEquipment(1, "Bob"), "Cannot rent an already-rented item");
    check(!list.rentEquipment(2, ""), "Cannot rent with empty customer name");
    check(!list.rentEquipment(99, "Bob"), "Cannot rent non-existent item");
    check(list.countRented() == 1, "countRented is 1");
    check(list.countAvailable() == 2, "countAvailable is 2");

    check(!list.deleteById(1), "Cannot delete a rented item");
    check(list.returnEquipment(1), "Return item 1");
    found = list.findById(1);
    check(found != nullptr && !found->isRented && found->rentedBy.empty(),
          "Item 1 is available and rentedBy cleared");
    check(!list.returnEquipment(1), "Cannot return an item that is not rented");
    cout<<passed<<endl;
    cout<<failed<<endl;

}