#include <iostream>
#include"BST.h"
using namespace std;


BST::BST(){root=NULL;}
node* BST::getNode(const Equipment& e){
   
    node* newNode=new node;
    newNode->item=e;
    newNode->item.isRented=false;
    newNode->item.rentedBy="";
    newNode->left=newNode->right=NULL;
    return newNode;
}

//----------REQUIRED_FUNCTIONS--------//
node* BST::insert(node* r,const Equipment& e,bool& inserted){
    if(r==NULL){
     r=getNode(e);
     inserted=true;
     return r;
    }

    if(e.id==r->item.id){
        cout<<"Error: Equipment with id"<<e.id<<"already exists."<<endl;
        inserted=false;
        return r;

    }

    if(e.id<r->item.id){
        r->left=insert(r->left,e,inserted);
    }
    else if(e.id>r->item.id){
        r->right=insert(r->right,e,inserted);
    }
    
    return r;
 
}

bool BST::insertEquipment(const Equipment& e){

    if(e.id<=0||e.dailyRate<0){
        cout<<"Error: Invalid Equipment ID or Negative dailyRate"<<endl;
        return false;
    }
    bool inserted=false;
    root=insert(root ,e,inserted);
    return inserted;


}

node* BST::search(node*r,int id) const{
    if(r==NULL){
        return NULL;
    }

    if(id==r->item.id){
        return r;
    }

    if(id<r->item.id){
        return search(r->left,id);
    }
    else{
        return search(r->right,id);
    }
}

node* BST::findEquipment(int id) const{
    return search(root,id);
}

node* BST::findMin(node* r) const{
    if(r==NULL){
        return NULL;
    }
    if (r->left==NULL){
        return r;
    }
    
    return findMin(r->left);
    

}
node* BST::findMax(node* r) const{
    if(r==NULL){
        return NULL;
    }
    if (r->right==NULL){
        return r;
    }
    
    return findMax(r->right);
    

}
node* BST::remove(node* r,int id,bool& removed){
    if(r==NULL){
        removed=false;
        cout<<"Error: Equipment with ID "<<id<<"not found"<<endl;
        return NULL;
    }

    if(id>r->item.id){
        r->right=remove(r->right,id,removed);
    }
    else if(id<r->item.id){
        r->left=remove(r->left,id,removed);
    }
    else{

        if(r->item.isRented){
            cout<<"Error: cannot delete this Equipment ID "<<id<<"because it is currently rented by "<<r->item.rentedBy<<endl;
            removed=false;
            return r;
        }
        
    

    if(r->left==NULL&&r->right==NULL){
        delete r;
        removed=true;
        return NULL;

    }

    if(r->left==NULL){
        node* temp=r->right;
        delete r;
        removed=true;
        return temp;
    }
    if(r->right==NULL){
        node* temp=r->left;
        delete r;
        removed=true;
        return temp;
    }
    else{
        node* successor=findMin(r->right);
        r->item=successor->item;
        successor->item.isRented=false;
        bool dummy;
        r->right=remove(r->right,successor->item.id,dummy);
        removed=true;
    }
}
    return r;
    
}

bool BST::removeEquipment(int id){
    if (isempty()){
        cout<<"Error: Equipment catalog is Empty"<<endl;
        return false;
    }
    bool removed=false;
    root=remove(root,id,removed);
    return removed;

}

void BST::printEquipment(const Equipment & e) const{
    cout<<"ID: "<<e.id
      <<"\n |Name: "<<e.name
      <<"\n |Type: "<<e.type
      <<"\n |Rate: $"<<e.dailyRate
      <<"\n |Status: ";

      if(e.isRented){
        cout<<"Rented by "<<e.rentedBy;
      }
      else{
        cout<<"Available";
      }
      cout<<"\n" ;


}

void BST::inorder(node* r) const{
    if(r==NULL){
        return;
    }
    inorder(r->left);
    printEquipment(r->item);
    inorder(r->right);
}
void BST::preorder(node* r) const{
    if(r==NULL){
        return;
    }
    printEquipment(r->item);
    preorder(r->left);
    preorder(r->right);
}
void BST::postorder(node* r) const{
    if(r==NULL){
        return;
    }
    postorder(r->left);
    postorder(r->right);
    printEquipment(r->item);
}

bool BST::isempty() const{
    return root==NULL;
}

int BST::countNodes(node* r) const{
    if (r ==NULL){
        return 0;
    }
    return 1 + countNodes(r->right)+countNodes(r->left);
}

int BST::height(node* r) const{
    if (r==NULL){
        return -1;
    }

    int leftHeight = height(r->left);
    int rightHeight =height(r->right);

    return 1 + (leftHeight > rightHeight? leftHeight:rightHeight);
}

void BST::displayStatus() const{
    if(isempty()){
        cout<<"Catalog Status: Empty (0 equipment items)"<<endl;
        return;
    }

    cout<<"Catalog Status: Active"
        <<"\n |Total Equipment: "<<countNodes(root)
        <<"\n |Tree Height: "<<height(root)<<endl;

}

bool BST::rentEquipment(int id, const string& customer){
    if(isempty()){
        cout<<"Error: Equipment Catalog is Empty."<<endl;
        return false;
    }

    if(customer.empty()){
        cout<<"Error: Customer name cannot be empty."<<endl;
        return false;
    }

    node* target=search(root,id);
    if(target == NULL){
        cout<<"Error: Equipment with ID "<<id<<" not found."<<endl;
        return false;
    }

    if(target->item.isRented){
        cout<<"Error: Equipment ID "<<id <<" is already rented by "
            <<target->item.rentedBy<<endl;
        return false;    
    }

    target->item.isRented=true;
    target->item.rentedBy = customer;
    return true;
}

bool BST::returnEquipment(int id){
    if(isempty()){
        cout<<"Error: Equipment Catalog is Empty."<<endl;
        return false;
    }

    node* target=search(root,id);
    if(target == NULL){
        cout<<"Error: Equipment with ID "<<id<<" not found."<<endl;
        return false;
    }

     if(!target->item.isRented){
        cout<<"Error: Equipment ID "<<id <<" is not currently rented."<<endl;
        return false;    
    }

    target->item.isRented=false;
    target->item.rentedBy ="";
    return true;
      
    }

bool BST::updateEquipment(int id ,const string &newName,const string & newType,double newRate ){
    if(isempty()){
        cout<<"Error: Equipment Catalog is Empty."<<endl;
        return false;
    }

    if (newRate<0){
        cout<<"Error: Daily rate cannot be negative"<<endl;
        return false;
    }

    node* target=search(root,id);
    if(target == NULL){
        cout<<"Error: Equipment with ID "<<id<<" not found."<<endl;
        return false;
    }

    target->item.name=newName;
    target->item.type=newType;
    target->item.dailyRate=newRate;
    return true;

 }

void BST::displayAvailable(node* r) const{
    if(r==NULL){
        return;
    }
    displayAvailable(r->left);
    if(!r->item.isRented){
        printEquipment(r->item);
    }
    displayAvailable(r->right);
}

void BST::displayRented(node* r) const{
    if(r==NULL){
        return;
    }
    displayRented(r->left);
    if(r->item.isRented){
        printEquipment(r->item);
    }
    displayRented(r->right);
}

void BST::destroyTree(node* r){
    if(r==NULL){
        return;
    }
    destroyTree(r->left);         
    destroyTree(r->right);    
    delete r;     
}

BST::~BST(){
    destroyTree(root);
    root=NULL;
}


