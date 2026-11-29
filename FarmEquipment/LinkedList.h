#ifndef LINKEDLIST_H
#define LINKEDLIST_H
#include "Records.h"

class LinkedList
{
private:
    struct Node
    {
        Equipment data;
        Node *next;
    };

public:
    LinkedList();
    ~LinkedList();

    bool addEquipment(const Equipment &e); // false if the ID already exists
    bool deleteById(int id);               // false if not found
    Equipment *findById(int id);           // pointer, or nullptr
    void displayEquipment() const;         // prints all equipment as a table
    void updateEquipment(int id);
    bool isEmpty() const; // check if list is empty
    int size() const;
    int toArray(Equipment arr[], int maxSize) const; // returns number copied
};

#endif