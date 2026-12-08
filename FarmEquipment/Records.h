#ifndef RECORDS_H
#define RECORDS_H
#include <string>
struct Equipment
{
    int id;
    std::string name;
    std::string type;
    double dailyRate; //  price for one day.
    bool isRented;    // rented 1, returned 0
    std::string rentedBy;
    int rentedDays; 
};

struct RentalRequest
{
    int requestId;
    std::string customerName;
    int equipmentId;
    int days;
};

struct ReturnRecord
{
    int equipmentId;
    std::string customerName;
    int days;
    double totalCost;
};

#endif