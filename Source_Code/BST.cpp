#include <iostream>
#include "BST.h"
using namespace std;

BST::BST() { root = NULL; }
node *BST::getNode(const Equipment &e)
{

    node *newNode = new node;
    newNode->item = e;
    newNode->item.isRented = false;
    newNode->item.rentedBy = "";
    newNode->left = newNode->right = NULL;
    return newNode;
}

//----------REQUIRED_FUNCTIONS--------//
node *BST::insert(node *r, const Equipment &e, bool &inserted)
{
    if (r == NULL)
    {
        r = getNode(e);
        inserted = true;
        return r;
    }

    if (e.id == r->item.id)
    {
        inserted = false;
        return r;
    }

    if (e.id < r->item.id)
    {
        r->left = insert(r->left, e, inserted);
    }
    else if (e.id > r->item.id)
    {
        r->right = insert(r->right, e, inserted);
    }

    return r;
}

bool BST::insertEquipment(const Equipment &e)
{

    if (e.id <= 0 || e.dailyRate < 0)
    {
        return false;
    }
    bool inserted = false;
    root = insert(root, e, inserted);
    return inserted;
}

node *BST::search(node *r, int id) const
{
    if (r == NULL)
    {
        return NULL;
    }

    if (id == r->item.id)
    {
        return r;
    }

    if (id < r->item.id)
    {
        return search(r->left, id);
    }
    else
    {
        return search(r->right, id);
    }
}

Equipment *BST::findEquipment(int id) const
{
    node *found = search(root, id);
    if (found == nullptr)
    {
        return nullptr;
    }
    return &found->item;
}

node *BST::findMin(node *r) const
{
    if (r == NULL)
    {
        return NULL;
    }
    if (r->left == NULL)
    {
        return r;
    }

    return findMin(r->left);
}
node *BST::findMax(node *r) const
{
    if (r == NULL)
    {
        return NULL;
    }
    if (r->right == NULL)
    {
        return r;
    }

    return findMax(r->right);
}
node *BST::remove(node *r, int id, bool &removed)
{
    if (r == NULL)
    {
        removed = false;
        return NULL;
    }

    if (id > r->item.id)
    {
        r->right = remove(r->right, id, removed);
    }
    else if (id < r->item.id)
    {
        r->left = remove(r->left, id, removed);
    }
    else
    {

        if (r->item.isRented)
        {
            removed = false;
            return r;
        }

        if (r->left == NULL && r->right == NULL)
        {
            delete r;
            removed = true;
            return NULL;
        }

        if (r->left == NULL)
        {
            node *temp = r->right;
            delete r;
            removed = true;
            return temp;
        }
        if (r->right == NULL)
        {
            node *temp = r->left;
            delete r;
            removed = true;
            return temp;
        }
        else
        {
            node *successor = findMin(r->right);
            r->item = successor->item;
            successor->item.isRented = false;
            bool dummy;
            r->right = remove(r->right, successor->item.id, dummy);
            removed = true;
        }
    }
    return r;
}

bool BST::removeEquipment(int id)
{
    if (isempty())
    {
        return false;
    }
    bool removed = false;
    root = remove(root, id, removed);
    return removed;
}

void BST::printEquipment(const Equipment &e) const
{
    cout << "ID: " << e.id
         << "\n |Name: " << e.name
         << "\n |Type: " << e.type
         << "\n |Rate: $" << e.dailyRate
         << "\n |Status: ";

    if (e.isRented)
    {
        cout << "Rented by " << e.rentedBy;
    }
    else
    {
        cout << "Available";
    }
    cout << "\n";
}

void BST::inorder(node *r) const
{
    if (r == NULL)
    {
        return;
    }
    inorder(r->left);
    printEquipment(r->item);
    inorder(r->right);
}
void BST::preorder(node *r) const
{
    if (r == NULL)
    {
        return;
    }
    printEquipment(r->item);
    preorder(r->left);
    preorder(r->right);
}
void BST::postorder(node *r) const
{
    if (r == NULL)
    {
        return;
    }
    postorder(r->left);
    postorder(r->right);
    printEquipment(r->item);
}

bool BST::isempty() const
{
    return root == NULL;
}

int BST::countNodes(node *r) const
{
    if (r == NULL)
    {
        return 0;
    }
    return 1 + countNodes(r->right) + countNodes(r->left);
}

int BST::height(node *r) const
{
    if (r == NULL)
    {
        return -1;
    }

    int leftHeight = height(r->left);
    int rightHeight = height(r->right);

    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

void BST::displayStatus() const
{
    if (isempty())
    {
        cout << "Catalog Status: Empty (0 equipment items)" << endl;
        return;
    }

    cout << "Catalog Status: Active"
         << "\n |Total Equipment: " << countNodes(root)
         << "\n |Tree Height: " << height(root) << endl;
}

bool BST::rentEquipment(int id, const string &customer)
{
    if (isempty())
    {
        return false;
    }

    if (customer.empty())
    {
        return false;
    }

    node *target = search(root, id);
    if (target == NULL)
    {
        return false;
    }

    if (target->item.isRented)
    {
        return false;
    }

    target->item.isRented = true;
    target->item.rentedBy = customer;
    return true;
}

bool BST::returnEquipment(int id)
{
    if (isempty())
    {
        return false;
    }

    node *target = search(root, id);
    if (target == NULL)
    {
        return false;
    }

    if (!target->item.isRented)
    {
        return false;
    }

    target->item.isRented = false;
    target->item.rentedBy = "";
    return true;
}

bool BST::updateEquipment(int id, const string &newName, const string &newType, double newRate)
{
    if (isempty())
    {
        return false;
    }

    if (newRate <= 0 || newName.empty() || newType.empty())
    {
        return false;
    }

    node *target = search(root, id);
    if (target == NULL)
    {
        return false;
    }

    target->item.name = newName;
    target->item.type = newType;
    target->item.dailyRate = newRate;
    return true;
}

void BST::destroyTree(node *r)
{
    if (r == NULL)
    {
        return;
    }
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

BST::~BST()
{
    destroyTree(root);
    root = NULL;
}
