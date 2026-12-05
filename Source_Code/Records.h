#ifndef RECORDS_H
#define RECORDS_H
#include<string>
using namespace std;

struct Equipment {
	int id;
	string name;
	string type;
	double dailyrate;
	bool isrented;
	string rentedby;

};

struct RentalRequest{

	int RequestId;
	string customername;
	int equipmentid;
	int days;

};

#endif