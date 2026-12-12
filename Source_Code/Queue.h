#ifndef QUEUE_H
#define QUEUE_H
#include <iostream>
#include <string>
using namespace std;
#include "Records.h"

struct reqNode
{
	struct RentalRequest data;
	struct reqNode *next;
};

class Queue
{
	struct reqNode *front;
	struct reqNode *rear;
	int count;

public:
	Queue();
	~Queue();
	void Enqueue(struct RentalRequest val);
	bool Dequeue(struct RentalRequest &val);
	bool Front(struct RentalRequest &val) const;
	bool isEmpty() const;
	int size() const;
	void Display() const;
	bool contains(int id) const;
	void clear();
};

#endif
