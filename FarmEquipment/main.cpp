
#include <iostream>
#include <string>
#include "Records.h"
#include "Equipment_List.h"
using namespace std;

// Create equipment easily
Equipment createEquipment(int id, string name, string type, double rate)
{
     Equipment e;
     e.id = id;
     e.name = name;
     e.type = type;
     e.dailyRate = rate;
     e.isRented = false;
     e.rentedBy = "";

     return e;
}

// Test result counter
int passed = 0;
int failed = 0;

void test(string testName, bool result)
{
     if (result)
     {
          cout << "[PASS] " << testName << endl;
          passed++;
     }
     else
     {
          cout << "[FAIL] " << testName << endl;
          failed++;
     }
}

int main()
{
     LinkedList list;

     cout << "\n========== LINKED LIST TESTING ==========\n";

     // =====================================
     // 1. EMPTY LIST TESTS
     // =====================================

     cout << "\n--- 1. Empty List Tests ---\n";

     test("New list is empty", list.isEmpty());
     test("Initial size is zero", list.size() == 0);
     test("Find in empty list",
          list.findById(1) == nullptr);

     test("Delete from empty list",
          !list.deleteById(1));

     // =====================================
     // 2. ADD EQUIPMENT TESTS
     // =====================================

     cout << "\n--- 2. Add Equipment Tests ---\n";

     Equipment e1 = createEquipment(1, "Tractor", "Heavy", 500);
     Equipment e2 = createEquipment(2, "Harvester", "Heavy", 700);
     Equipment e3 = createEquipment(3, "Plow", "Light", 200);

     test("Add first equipment", list.addEquipment(e1));
     test("Add second equipment", list.addEquipment(e2));
     test("Add third equipment", list.addEquipment(e3));

     test("Size after adding 3 items", list.size() == 3);
     test("List is not empty", !list.isEmpty());

     // Duplicate ID
     test("Reject duplicate ID",
          !list.addEquipment(e1));

     // Invalid ID
     Equipment invalid = createEquipment(0, "Test", "Heavy", 100);
     test("Reject ID zero", !list.addEquipment(invalid));

     // Negative ID
     invalid = createEquipment(-1, "Test", "Heavy", 100);
     test("Reject negative ID", !list.addEquipment(invalid));

     // Invalid daily rate
     invalid = createEquipment(4, "Test", "Heavy", 0);
     test("Reject zero daily rate", !list.addEquipment(invalid));

     invalid = createEquipment(4, "Test", "Heavy", -100);
     test("Reject negative daily rate", !list.addEquipment(invalid));

     // Empty name
     invalid = createEquipment(4, "", "Heavy", 100);
     test("Reject empty name", !list.addEquipment(invalid));

     // Empty type
     invalid = createEquipment(4, "Test", "", 100);
     test("Reject empty type", !list.addEquipment(invalid));

     test("Invalid additions don't change size",
          list.size() == 3);

     // =====================================
     // 3. FIND BY ID TESTS
     // =====================================

     cout << "\n--- 3. Find Equipment Tests ---\n";

     Equipment *found = list.findById(1);

     test("Find existing ID", found != nullptr);

     test("Correct equipment returned",
          found != nullptr && found->name == "Tractor");

     test("Find last equipment",
          list.findById(3) != nullptr);

     test("ID does not exist",
          list.findById(99) == nullptr);

     // =====================================
     // 4. UPDATE EQUIPMENT TESTS
     // =====================================

     cout << "\n--- 4. Update Equipment Tests ---\n";

     Equipment updated = createEquipment(
         1, "New Tractor", "Modern", 800);

     test("Update existing equipment",
          list.updateEquipment(1, updated));

     found = list.findById(1);

     test("Updated name correctly",
          found != nullptr && found->name == "New Tractor");

     test("Updated daily rate correctly",
          found != nullptr && found->dailyRate == 800);

     test("Updated type correctly",
          found != nullptr && found->type == "Modern");

     // ID mismatch
     updated = createEquipment(5, "Wrong", "Heavy", 100);

     test("Reject update with different ID",
          !list.updateEquipment(1, updated));

     // Invalid rate
     updated = createEquipment(1, "Wrong", "Heavy", -10);

     test("Reject update with invalid rate",
          !list.updateEquipment(1, updated));

     // Non-existing ID
     updated = createEquipment(99, "Test", "Heavy", 100);

     test("Reject update for missing ID",
          !list.updateEquipment(99, updated));

     // =====================================
     // 5. RENT EQUIPMENT TESTS
     // =====================================

     cout << "\n--- 5. Rent Equipment Tests ---\n";

     test("Rent available equipment",
          list.rentEquipment(1, "Amal"));

     found = list.findById(1);

     test("Equipment status becomes rented",
          found != nullptr && found->isRented);

     test("Customer name saved correctly",
          found != nullptr && found->rentedBy == "Amal");

     test("Cannot rent already rented equipment",
          !list.rentEquipment(1, "Sara"));

     test("Cannot rent missing equipment",
          !list.rentEquipment(99, "Sara"));

     test("Reject empty customer name",
          !list.rentEquipment(2, ""));

     test("Cannot delete rented equipment",
          !list.deleteById(1));

     // =====================================
     // 6. RETURN EQUIPMENT TESTS
     // =====================================

     cout << "\n--- 6. Return Equipment Tests ---\n";

     test("Return rented equipment",
          list.returnEquipment(1));

     found = list.findById(1);

     test("Status becomes available",
          found != nullptr && !found->isRented);

     test("Customer name cleared",
          found != nullptr && found->rentedBy.empty());

     test("Cannot return already available equipment",
          !list.returnEquipment(1));

     test("Cannot return missing equipment",
          !list.returnEquipment(99));

     // =====================================
     // 7. TO ARRAY TESTS
     // =====================================

     cout << "\n--- 7. ToArray Tests ---\n";

     Equipment arr[5];

     int copied = list.copytoArray(arr, 5);

     test("Copy all equipment",
          copied == 3);

     test("First copied item is correct",
          arr[0].id == 1);

     test("Second copied item is correct",
          arr[1].id == 2);

     test("Third copied item is correct",
          arr[2].id == 3);

     // Smaller array
     Equipment smallArr[2];

     copied = list.copytoArray(smallArr, 2);

     test("Copy into smaller array",
          copied == 2);

     test("Small array contains correct items",
          smallArr[0].id == 1 && smallArr[1].id == 2);

     // Invalid array
     test("Reject null array",
          list.copytoArray(nullptr, 5) == 0);

     test("Reject zero capacity",
          list.copytoArray(arr, 0) == 0);

     test("Reject negative capacity",
          list.copytoArray(arr, -1) == 0);

     // =====================================
     // 8. DELETE EQUIPMENT TESTS
     // =====================================

     cout << "\n--- 8. Delete Equipment Tests ---\n";

     // Delete first node
     test("Delete first node",
          list.deleteById(1));

     test("First node is now ID 2",
          list.findById(1) == nullptr &&
              list.findById(2) != nullptr);

     test("Size after deleting first node",
          list.size() == 2);

     // Delete last node
     test("Delete last node",
          list.deleteById(3));

     test("Last node removed",
          list.findById(3) == nullptr);

     test("Size after deleting last node",
          list.size() == 1);

     // Delete missing ID
     test("Reject deletion of missing ID",
          !list.deleteById(99));

     // Delete only remaining node
     test("Delete the only remaining node",
          list.deleteById(2));

     test("List becomes empty",
          list.isEmpty());

     test("Size becomes zero",
          list.size() == 0);

     // =====================================
     // 9. TAIL TESTS
     // =====================================

     cout << "\n--- 9. Head and Tail Tests ---\n";

     Equipment e4 = createEquipment(4, "Seeder", "Light", 300);
     Equipment e5 = createEquipment(5, "Sprayer", "Light", 150);

     test("Add after deleting all nodes",
          list.addEquipment(e4));

     test("Add another node after emptying list",
          list.addEquipment(e5));

     test("Correct size after re-adding",
          list.size() == 2);

     test("Delete current tail",
          list.deleteById(5));

     Equipment e6 = createEquipment(6, "Loader", "Heavy", 600);

     test("Add after deleting tail",
          list.addEquipment(e6));

     test("New tail is reachable",
          list.findById(6) != nullptr);

     test("Correct final size",
          list.size() == 2);

     // =====================================
     // 10. DISPLAY TEST
     // =====================================

     cout << "\n--- 10. Display Equipment ---\n";

     list.displayEquipment();

     // =====================================
     // FINAL RESULTS
     // =====================================

     cout << "\n========== TEST RESULTS ==========\n";

     cout << "Passed: " << passed << endl;
     cout << "Failed: " << failed << endl;

     cout << "Total: " << passed + failed << endl;

     if (failed == 0)
          cout << "\nALL TESTS PASSED SUCCESSFULLY!\n";
     else
          cout << "\nSOME TESTS FAILED. CHECK YOUR CODE.\n";

     cout << "==================================\n";

     return 0;
}
// g++ main.cpp Equipment_LinkedList.cpp -o test.exe
//.\test.exe