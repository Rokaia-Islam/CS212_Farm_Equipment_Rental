#ifndef RENTAL_SYSTEM_H
#define RENTAL_SYSTEM_H

#include <iostream>
#include <string>
#include "Records.h"
#include "BST.h"
#include "Equipment_List.h"
#include "Queue.h"
#include "ReturnStack.h"

class RentalSystem
{
private:
    LinkedList inventory;
    BST equipmentTree;
    Queue rentalQueue;
    ReturnStack returnHistory;

public:
//Validation 
    bool checkPositiveInt(int value, const string &fieldName) const;
    bool checkPositiveNumber(double value, const string &fieldName) const;
    bool checkNotEmpty(const string &value, const string &fieldName) const;
    bool checkEquipmentInfo(const string &name, const string &type, double rate) const;
    bool checkEquipmentExists(int id);

    // Catalog(always change BOTH list and tree)
    bool addEquipment(const Equipment &e);
    bool updateEquipment(int id, const string &newName, const string &newType, double newRate);
    bool deleteEquipment(int id);

    // Rent Workflow (Queue)
    double calculateCost(int id, int days) const;
    bool submitRequest(const RentalRequest &req);
    bool processNextRequest(RentalRequest &processed, double &cost);

    // Return workflow (Stack)
    bool returnEquipment(int id, ReturnRecord &result);
    bool undoLastReturn();

    // Search and sort
    bool searchByid(int id) const;
    int searchBytype(const std::string &type) const;
    void displaySortedByRate() const;
    
    // Display
    void displayAvailable() const;
    void displayRented() const;
    void displayPendingRequest() const;
    void displayReturnHistory() const;
    void displayInorder() const;
    void displayPreorder() const;
    void displaySummary() const;
    void displayInventory() const; 
};

#endif
