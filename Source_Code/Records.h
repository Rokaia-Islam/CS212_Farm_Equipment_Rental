#ifndef RECORDS_H
#define RECORDS_H
#include<string>
using namespace std;

struct Equipment{
    int id;
    string name;
    string type;
    double dailyRate;
    bool isRented;
    string rentedBy;
};

struct RentalRequest{
    int request_id;
    int equipment_id;
    int days;
    string customerName;
};

struct ReturnRecord{
    int  equipment_id;
    string customerName;
};



#endif




