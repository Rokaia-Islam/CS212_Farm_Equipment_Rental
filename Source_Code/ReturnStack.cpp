#include "ReturnStack.h"
using namespace std;
ReturnStack::ReturnStack()
{
	top = -1;
}
bool ReturnStack::isEmpty() const
{
	return top == -1;
}
bool ReturnStack::isFull() const
{
	return top == CAPACITY - 1;
}
int ReturnStack::size() const
{
	return top + 1;
}
bool ReturnStack::push(const ReturnRecord &newRecord)
{
	if (isFull())
		return false;
	returns[++top] = newRecord;
	return true;
}
bool ReturnStack::pop(ReturnRecord &removedRecord)
{
	if (isEmpty())
		return false;
	removedRecord = returns[top--];
	return true;
}
bool ReturnStack::peek(ReturnRecord &LatestRecord) const
{
	if (isEmpty())
		return false;
	LatestRecord = returns[top];
	return true;
}
void ReturnStack::display() const
{
	if (isEmpty())
	{
		cout << "Return Stack is empty\n";
		return;
	}
	for (int i = top; i >= 0; i--)
	{
		cout << "Equipment ID: " << returns[i].equipmentId
			 << " | Customer Name: " << returns[i].customerName
			 << " | Days: " << returns[i].days
			 << " | Total: $" << returns[i].totalCost
			 << endl;
	}
}
void ReturnStack::clear()
{
	top = -1;
}
