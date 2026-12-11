#ifndef RETURNSTACK_H
#define RETURNSTACK_H
#include "Records.h"
#include <iostream>
#include <string>
using namespace std;

class ReturnStack
{
private:
	static const int CAPACITY = 50;
	ReturnRecord returns[CAPACITY];
	int top;

public:
	ReturnStack();
	bool isEmpty() const;
	bool isFull() const;
	int size() const;
	bool push(const ReturnRecord &newRecord);
	bool pop(ReturnRecord &removedRecord);
	bool peek(ReturnRecord &latestRecord) const;
	void display() const;
	void clear();
};
#endif
