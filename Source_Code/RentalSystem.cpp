#include <iostream>
#include <string>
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
        cout << "[Error]" << fieldName << "must be greater then 0 \n";
        return false;
    }
    return true;
}
bool RentalSystem::checkPositiveNumber(double value, const string &fieldName) const
{
    if (value <= 0)
    {
        cout << "[Error]" << fieldName << "must be greater then 0 \n";
        return false;
    }
    return true;
}
bool RentalSystem::checkNotEmpty(const string &value,const string &fieldName) const{
    if(value.empty()){
        cout<<"[Error] "<<fieldName<<" cannot be empty.\n";
        return false;
    }
    return true;
}

bool RentalSystem::checkEquipmentInfo(const string &name,const string &type,double rate) const{
    return checkNotEmpty(name,"Name") &&
           checkNotEmpty(type,"Type") &&
           checkPositiveNumber(rate,"Daily rate");
           
}
bool RentalSystem::checkEquipmentExists(int id)
{
    if (inventory.findById(id) == nullptr || equipmentTree.findEquipment(id) == nullptr)
    {
        cout << "[Error] Equipment with ID" << id << "was not found \n";

        return false;
    }
    return true;
}
bool RentalSystem::addEquipment(const Equipment &input)

{
    // add to linkedlist
    if (!checkPositiveInt(input.id,"ID")||!checkEquipmentInfo(input.name,input.type,input.dailyRate))
    {
        return false;
    }
    if (input.name.empty())
    {
        cout << "[Error] Name cannot be empty \n";
    }
    if (input.type.empty())
    {
        cout << "[Error] Type cannot be Empty \n";
    }
    if (input.type.empty())
    {
        cout << "[Error] Type cannot be Empty \n";
    }
    if (input.dailyRate <= 0)
    {
        cout << "[Error] DailyRate must be greater then 0 \n";
    }
    if (!inventory.findById(input.id) || equipmentTree.findEquipment(input.id))
    {
        cout << "[Error] ID must be greater then 0 \n";

        return false;
    }
    // add to BST
    if (!equipmentTree.insertEquipment(input))
    {
        inventory.deleteById(e.id);
        return false;
    }
    return true;
}
bool RentalSystem::deleteEquipment(int id)
{
    if(!checkEquipmentExists(id)|| !checkPositiveInt(id ,"ID")){
        return false;
    }
    Equipment *foundList = inventory.findById(id);
    Equipment *foundTree =equipmentTree.findEquipment(id);
   
    // check if equipment is rented
    if (foundList->isRented||foundTree->isRented)
    {
        cout<<"[Error] Equipment with ID:"<<id<<" is currently rented and cannot be deleted.\n";
        return false;
    }

    Equipment backup = *foundList;

    if (!inventory.deleteById(id))
    {
        cout<<"[Error] Could not delete equipment from linked list.\n";
        return false;
    }
    // Delete from BST
    if (!equipmentTree.removeEquipment(id))
    {
        cout<<"[Error] Could not delete equipment from BST. Restoring list.\n";
        inventory.addEquipment(backup);
        return false;
    }
    return true;
}

bool RentalSystem::updateEquipment(int id,const string &newName, const string &newType,double newRate ){

    if(!checkPositiveInt(id,"ID") ||!checkEquipmentInfo(newName,newType,newRate)||!checkEquipmentExists(id)){
        return false;
    }    

    equipmentTree.updateEquipment(id,newName,newType,newRate);
    inventory.updateEquipment(id,newName,newType,newRate);
    return true;

}

double RentalSystem::calculateCost(int id, int days) const
{
    Equipment *e = equipmentTree.findEquipment(id);
    if (e == nullptr || days < 1)
    {
        return -1;
    }
    return e->dailyRate * days;
}

bool RentalSystem::submitRequest(const RentalRequest &req)
{
    if (req.requestId <= 0 || req.customerName.empty() || req.days < 1)
    {
        return false;
    }
    if (inventory.findById(req.equipmentId) == nullptr)
    {
        return false;
    }
    // update it
    Equipment *e = equipmentTree.findEquipment(req.equipmentId); // check if the req id not duplicate
    if (e == nullptr || e->isRented)
    {
        return false;
    }
    if (rentalQueue.contains(req.equipmentId) || rentalQueue.contains(req.requestId))
    {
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
    Equipment *e = inventory.findById(next.equipmentId);
    Equipment *treeEquipment = equipmentTree.findEquipment(next.equipmentId);
    if (e == nullptr && treeEquipment == nullptr)
    {
        rentalQueue.Dequeue(processed);
        return false;
    }
    if (e == nullptr || treeEquipment == nullptr)
    {
        return false;
    }
    if (e->isRented || treeEquipment->isRented)
    {
        return false;
    }
    if (!inventory.rentEquipment(next.equipmentId, next.customerName))
    {

        return false;
    }
    if (!equipmentTree.rentEquipment(next.equipmentId, next.customerName))
    {
        inventory.returnEquipment(next.equipmentId);
        return false;
    }
    cost = calculateCost(next.equipmentId, next.days);
    rentalQueue.Dequeue(processed);
    return true;
}

// update it

bool RentalSystem::returnEquipment(int id, ReturnRecord &result)
{
    if (returnHistory.isFull())
    {
        return false;
    }

    node *target = equipmentTree.search(equipmentTree.root, id);
    if (target == nullptr || !target->item.isRented)
    {
        return false;
    }

    string customer = target->item.rentedBy;
    if (!equipmentTree.returnEquipment(id))

    {
        return false;
    }
    if (!inventory.returnEquipment(id))
    {
        // rollback
        equipmentTree.rentEquipment(id, customer);
        return false;
    }
    result = {id, customer};
    returnHistory.push(result);
    return true;
}
// update it
bool RentalSystem::undoLastReturn()
{
    ReturnRecord last;
    if (!returnHistory.pop(last))
    {
        return false;
    }

    node *target = equipmentTree.search(equipmentTree.root, last.equipmentId);
    if (target == nullptr || target->item.isRented)
    {
        returnHistory.push(last);
        return false;
    }

    if (!equipmentTree.rentEquipment(last.equipmentId, last.customerName))
    {
        returnHistory.push(last);
        return false;
    }
    if (!inventory.rentEquipment(last.equipmentId, last.customerName))
    {
        equipmentTree.returnEquipment(last.equipmentId);
        returnHistory.push(last);

        return false;
    }
    return true;
}

void RentalSystem::displayReturnHistory() const
{
    returnHistory.display();
}
void RentalSystem::displayPendingRequest() const
{
    rentalQueue.Display();
}
