#include <iostream>
#include <string>
#include "Records.h"
using namespace std;

class LinkedList
{
private:
    struct Node
    {
        Equipment data;
        Node *next;
    };
    Node *head;

public:
    LinkedList()
    {
        head = nullptr;
    };

    bool isEmpty() const
    {
        return (head == nullptr);
    }

    int size() const
    {
        int counter = 0;
        Node *temp = head;
        while (temp != nullptr)
        {
            counter++;
            temp = temp->next;
        }
        return counter;
    }

    bool addEquipment(const Equipment &e)
    {
        if (findById(e.id) != nullptr)
        {
            return false;
        }

        Node *newnode = new Node;
        newnode->data = e;
        newnode->next = nullptr;

        if (isEmpty())
        {
            head = newnode;
        }
        else
        {
            Node *current = head;
            while (current->next != nullptr)
            {
                current = current->next;
            }
            current->next = newnode;
        }
        return true;
    }
    Equipment *findById(int id)
    {
        if (isEmpty())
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
    bool deleteById(int id)
    {
        if (isEmpty())
        {
            cout << "Inventory is empty";
            return false;
        }
        Equipment *target = findById(id);
        if (target == nullptr)
        {
            return false;
        }
        if (target->isRented)
        {
            cout << "Cannot delete a rented equipment\n";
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
        if (delptr == nullptr)
            return false;
        if (prev == nullptr)
        {
            head = delptr->next;
        }
        else
        {
            prev->next = delptr->next;
        }

        delete delptr;
        return true;
    }

    bool updateEquipment(int id, Equipment &e)
    {
        Equipment *found = findById(id);

        // Validation

        if (found == nullptr)
        {
            cout << "Equipment with Id :" << id << "not Found" << endl;
            return false;
        }
        if (e.dailyRate <= 0)
        {
            cout << "Daily rate must be positive" << endl;
            return false;
        }
        found->name = e.name;
        found->dailyRate = e.dailyRate;
        found->type = e.type;
        return true;
        // isRented is changed only by rentEquipment() and returnEquipment()
    }
    void displayEquipment() const
    {
        if (isEmpty())
        {
            cout << "Inventory is empty";
        }
        cout << "\n========== Equipment Inventory ==========\n";
        cout << "ID\tName\tType\tDaily_Rate\tStatus\tRented By\n";
        Node *current = head;
        while (current != nullptr)
        {
            cout << current->data.id << "\t"
                 << current->data.name << "\t"
                 << current->data.type << "\t"
                 << current->data.dailyRate << "\t"
                 << (current->data.isRented ? "Rented" : "Available") << "\t"
                 << current->data.rentedBy << "\t"
                 << endl;
            current = current->next;
            cout << "==========================================\n";
        }
    }

    int toArray(Equipment arr[], int maxSize) const;
};


  

  int main()
{
   

    return 0;
}


