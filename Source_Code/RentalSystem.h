#ifndef RENTAL_SYSTEM_H
#define RENTAL_SYSTEM_H

#include<iostream>
#include<string>
#include"Records.h"
#include"BST.h"
#include"Equipment_List.h"
#include"Queue.h"
#include"ReturnStack.h"

class RentalSystem{
    private:
    LinkedList inventory;
    BST equipmentTree;
    Queue rentalQueue;
    ReturnStack returnHistory;
    public:







};


#endif
