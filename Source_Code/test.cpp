#include <iostream>
#include <string>
#include "Records.h"
#include "BST.h"
#include "Equipment_List.h"
#include "Queue.h"
#include "ReturnStack.h"
#include "RentalSystem.h"
using namespace std;
bool RentalSystem::returnEquipment(int id, ReturnRecord &result)
{
    if (returnHistory.isFull())
    {
        return false;
    }

    auto *target = equipmentTree.search(equipmentTree.root, id);
    if (target == nullptr || !target->item.isRented)
    {
        return false;
    }

    // Save customer name before returnEquipment() clears it
    std::string customer = target->item.rentedBy;

    // Mark as available in both BST and LinkedList
    equipmentTree.returnEquipment(id);
    inventory.returnEquipment(id);

    // Push return record onto the stack
    result = {id, customer};
    returnHistory.push(result);
    return true;
}

bool RentalSystem::undoLastReturn()
{
    ReturnRecord last;
    if (!returnHistory.pop(last))
    {
        return false;
    }

    auto *target = equipmentTree.search(equipmentTree.root, last.equipmentId);
    // Cannot undo if item was deleted or already rented to someone else
    if (target == nullptr || target->item.isRented)
    {
        returnHistory.push(last); // Put it back on the stack
        return false;
    }

    // Re-rent the item to the original customer in both structures
    equipmentTree.rentEquipment(last.equipmentId, last.customerName);
    inventory.rentEquipment(last.equipmentId, last.customerName);
    return true;
}

void RentalSystem::displayReturnHistory() const
{
    returnHistory.display();
}