#include <iostream>
#include <string>
#include <iomanip>
#include "Records.h"
#include "Equipment_List.h"
using namespace std;

bool LinkedList::isValid(const Equipment &e) const
{

    if (e.id <= 0)
    {
        return false;
    }

    if (e.dailyRate <= 0 || e.name.empty() || e.type.empty())
    {
        return false;
    }

    return true;
}

LinkedList::LinkedList()
{
    head = nullptr;
    tail = nullptr;
    count = 0;
}
LinkedList::~LinkedList()
{
    while (head != nullptr)
    {
        Node *temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
    count = 0;
}
bool LinkedList::isEmpty() const
{
    return (head == nullptr);
}

int LinkedList::size() const
{
    return count;
}

bool LinkedList::addEquipment(const Equipment &e)
{

    // Validation
    if (!isValid(e))
    {
        return false;
    }
    if (findById(e.id) != nullptr)
    {
        return false;
    }
    Node *newnode = new Node;
    newnode->data = e;

    newnode->next = nullptr;

    if (isEmpty())
    {
        head = tail = newnode;
    }
    else
    {
        tail->next = newnode;
        tail = newnode;
    }
    count++;
    return true;
}
Equipment *LinkedList::findById(int id)
{
    if (isEmpty())
    {
        return nullptr;
    }
    if (id <= 0)
    {
        return nullptr;
    }
    Node *postion = head;
    while (postion != nullptr)
    {
        if (postion->data.id == id)
        {
            return &postion->data;
        }
        postion = postion->next;
    }
    return nullptr;
}
bool LinkedList::deleteById(int id)
{
    if (isEmpty())
    {
        return false;
    }
    if (id <= 0)
    {
        return false;
    }
    Node *prev, *delptr;
    delptr = head;
    prev = nullptr;
    while (delptr != nullptr && delptr->data.id != id)
    {
        prev = delptr;
        delptr = delptr->next;
    }
    if (delptr == nullptr || delptr->data.isRented)
        return false;
    if (prev == nullptr) // if delptr= first node
    {
        head = delptr->next;
    }
    else
    {
        prev->next = delptr->next;
    }
    if (delptr == tail) // if delptr= last node
    {
        tail = prev;
    }
    delete delptr;
    count--;
    return true;
}

bool LinkedList::updateEquipment(int id,
                                 const string &newName,
                                 const string &newType,
                                 double newRate)
{ // Validation

    if (id <= 0)
    {
        return false;
    }
    if (newName.empty() || newType.empty() || newRate <= 0)
    {
        return false;
    }

    Equipment *found = findById(id);
    if (found == nullptr)
    {
        return false;
    }

    found->name = newName;
    found->dailyRate = newRate;
    found->type = newType;
    return true;
    // isRented is changed only by rentEquipment() and returnEquipment()
}
bool LinkedList::rentEquipment(int id, const string &customerName)
{
    Equipment *found = findById(id);

    if (found == nullptr || found->isRented)
    {
        return false;
    }
    if (customerName.empty())
    {
        return false;
    }

    found->isRented = true;
    found->rentedBy = customerName;
    return true;
}
bool LinkedList::returnEquipment(int id)
{
    Equipment *found = findById(id);

    if (found == nullptr || !found->isRented)
    {
        return false;
    }

    found->isRented = false;
    found->rentedBy = "";
    return true;
}
void LinkedList::displayEquipment() const
{
    if (isEmpty())
    {
        cout << "Inventory is empty \n";
        return;
    }
    cout << "\n================== Equipment Inventory ==================\n";
    cout << "ID\tName\tType\tDaily_Rate\tStatus\tRented By\n";
    Node *current = head;
    while (current != nullptr)
    {
        cout << current->data.id << "\t"
             << current->data.name << "\t"
             << current->data.type << "\t"
             << fixed << setprecision(1) << current->data.dailyRate << "\t"
             << (current->data.isRented ? "Rented" : "Available") << "\t"
             << current->data.rentedBy << "\t"
             << endl;
        current = current->next;
    }
    cout << "=========================================================\n";
}

int LinkedList::copytoArray(Equipment arr[], int maxSize) const
{
    // Validation
    if (arr == nullptr || maxSize <= 0)
    {
        return 0;
    }
    int copied = 0;
    Node *current = head;
    while (current != nullptr && copied < maxSize)
    {
        arr[copied] = current->data;
        copied++;
        current = current->next;
    }
    if (current != nullptr)
    {
        cout << " Array is full...Some elements were not copied\n";
    }

    return copied;
}
int LinkedList::countAvailable() const
{
    Node *current = head;
    int Available = 0;
    while (current != nullptr)
    {
        if (current->data.isRented == false)
            Available++;
        current = current->next;
    }
    return Available;
}
int LinkedList::countRented() const
{
    Node *current = head;
    int Rented = 0;
    while (current != nullptr)
    {
        if (current->data.isRented == true)
            Rented++;
        current = current->next;
    }
    return Rented;
}
void LinkedList::displayAvailable() const
{
    Node *current = head;
    bool Available = false;
    while (current != nullptr)
    {
        if (current->data.isRented == false)
        {
            cout << "\n============= Available Equipment =============\n";
            cout << "Equipment ID  :" << current->data.id << "\n"
                 << "Name  :" << current->data.name << "\n"
                 << "Type  :" << current->data.type << "\n"
                 << "DailyRate  :" << fixed << setprecision(1) << current->data.dailyRate
                 <<"==================================================\n";

            Available = true;
        }

        current = current->next;
        if (!Available)
        {
            cout << "No available equipment found .\n ";
        }
    }
}
void LinkedList::displayRented() const
{
      Node *current = head;
    bool Rented = false;
    while (current != nullptr)
    {
        if (current->data.isRented == true)
        {
            cout << "\n============= Rented Equipment =============\n";
            cout << "Equipment ID  :" << current->data.id << "\n"
                 << "Name  :" << current->data.name << "\n"
                 << "Type  :" << current->data.type << "\n"
                 << "Rented By  :" <<  current->data.rentedBy<<"\n"
                 <<"==================================================\n";

            Rented = true;
        }

        current = current->next;
        if (!Rented)
        {
            cout << "No available equipment found .\n ";
        }
    }
}
