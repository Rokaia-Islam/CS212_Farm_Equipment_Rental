#include <iostream>
#include <string>
#include "Records.h"
#include "BST.h"
#include "Equipment_List.h"
#include "Queue.h"
#include "ReturnStack.h"
#include "RentalSystem.h"
using namespace std;

bool RentalSystem::addEquipment(const Equipment &e)

{
    // add to linkedlist
    if (!inventory.addEquipment(e))
    {
        return false;
    }
    // add to BST
    if (!equipmentTree.insertEquipment(e))
    {
        inventory.deleteById(e.id);
        return false;
    }
    return true;
}
bool RentalSystem::deleteEquipment(int id)
{
    Equipment *foundList = inventory.findById(id);
    Equipment *foundTree =equipmentTree.findEquipment(id);
    // Check if equipment exists in LinkedList and BST
    if (foundList == nullptr||foundTree==nullptr)
    {
        return false;
    }
    // check if equipment is rented
    if (foundList->isRented||foundTree->isRented)
    {
        return false;
    }

    Equipment backup = *foundList;

    if (!inventory.deleteById(id))
    {
        return false;
    }
    // Delete from BST
    if (!equipmentTree.removeEquipment(id))
    {
        
        inventory.addEquipment(backup);
        return false;
    }
    return true;
}

bool RentalSystem::updateEquipment(int id,const string &newName, const string &newType,double newRate ){

    if(!equipmentTree.updateEquipment(id,newName,newType,newRate)){
        return false;
    }

    return inventory.updateEquipment(id,newName,newType,newRate);

}
