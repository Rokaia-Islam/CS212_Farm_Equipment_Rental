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
        head = NULL;
    };

    bool isEmpty() const
    {
        return (head == NULL);
    }

    int size() const
    {
        int count = 0;
        Node *current = head;
        while (current != NULL)
        {
            count++;
            current = current->next;
        }
        return count;
    }

    bool addEquipment(const Equipment &e)
    {
        if (isEmpty())
        {
            Node *newnode = new Node;
            newnode->data = e;
            newnode->next = NULL;
            head = newnode;
        }
        else if (findById(e.id))
        {
            return false;
        }
        else
        {
            Node *newnode = new Node;
            newnode->data = e;
            newnode->next = NULL;
            Node *current = head;
            while (current->next != NULL)
            {
                current = current->next;
            }
            current->next = newnode;
            return true;
        }
    }
        Equipment *findById(int id)
    {
        if (isEmpty())
        {
            cout << "Inventory is empty";
            return NULL;
        }
        else if (findById(id) == NULL)
        {
            cout << "Equipment with Id " << id << "not found" << endl;
        }

        Node *postion = head;
        while (postion != NULL)
        {
            if (postion->data.id == id)
            {
                return &postion->data;
            }
            postion = postion->next;
        }
        return NULL;
    }
    bool deleteById(int id)
    { Node *temp;
      if(findById(id))
      {
          
      }
    }

    bool updateEquipment(int id, Equipment &e)
    {
        if (findById(id))
        {
            Equipment *found = findById(id);

            // Validation

            if (found == NULL)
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
            // isRented is changed only by rentEquipment() and returnEquipment()        }
        }
    }
    void displayEquipment() const
    {
        if (isEmpty())
        {
            cout << "Inventory is empty";
            return;
        }
        Node *current = head;
        while (current != NULL)
        {
            cout << "ID" << current->data.id << "\t"
                 << "Name" << current->data.name << "\t"
                 << "Type" << current->data.type << "\t"
                 << "IsRented" << current->data.isRented << "\t"
                 << "RentedBy" << current->data.rentedBy << "\t"
                 << "DailyRate" << current->data.dailyRate << "\t"
                 << endl;
            current = current->next;
        }
    }

    int toArray(Equipment arr[], int maxSize) const;
};

int main()
{
}
