#ifndef RECORDS_H
#define RECORDS_H

struct Equipment
{
    int id;
    string name;
    string type;
    double dailyRate;
    bool isRented;   // rented, returned, waiting
    string rentedBy; // empty when available
};

struct RentalRequest
{
    int requestId;
    string customerName;
    int equipmentId;
    int days;
};

struct ReturnRecord
{
    int equipmentId;
    string customerName;
};

#endif