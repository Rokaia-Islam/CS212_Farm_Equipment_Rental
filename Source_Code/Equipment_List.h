#ifndef EQUIPMENT_LIST_H
#define EQUIPMENT_LIST_H
#include "Records.h"
#include <string>

class LinkedList
{
private:
    struct Node
    {
        Equipment data;
        Node *next;
    };

    Node *head;
    Node *tail;
    int count;

    bool isValid(const Equipment &e) const;

public:
    LinkedList();
    ~LinkedList();

    bool addEquipment(const Equipment &e);
    bool deleteById(int id);
    Equipment *findById(int id);
    void displayEquipment() const;
    bool updateEquipment(int id,
                         const std::string &newName,
                         const std::string &newType,
                         double newRate);
    bool isEmpty() const;
    int size() const;
    int copytoArray(Equipment arr[], int maxSize) const; // returns number copied
    bool rentEquipment(int id, const std::string &customerName);
    bool returnEquipment(int id);
    int countAvailable() const;
    int countRented() const;
    void displayAvailable() const;
    void displayRented() const;
};

#endif