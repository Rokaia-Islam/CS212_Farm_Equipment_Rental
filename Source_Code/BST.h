#ifndef BST_H
#define BST_H
#include<iostream>
#include"Records.h"
using namespace std;

struct node{
    Equipment item;
    node *left,*right;
};

class BST {
    void destroyTree(node* r);
    public:
    node* root;
    BST();
    ~BST();
    node* getNode(const Equipment& e);

    //DOCTOR REQUIRED FUNCTIONS
    node* insert(node* r,const Equipment& e,bool& inserted);
    bool insertEquipment(const Equipment& e);//wrapper function
    node* search(node* r,int id) const;
    Equipment* findEquipment(int id) const;
    node* findMax(node* r) const;
    node* findMin(node* r) const;
    node* remove(node* r,int id,bool& removed);
    bool removeEquipment(int id);//wrapper function
    bool isempty() const;
    void printEquipment(const Equipment & e) const;
    void inorder(node* r) const;
    void preorder(node* r) const;
    void postorder(node* r) const;
    int countNodes(node* r) const;
    int height(node* r) const ;
    void displayStatus() const;
    bool rentEquipment(int id ,const string & customer);
    bool returnEquipment(int id);
    bool updateEquipment(int id ,const string &newName,const string & newType,double newRate );
    void displayAvailable(node*r) const;
    void displayRented(node* r) const;
    
    



};




#endif
