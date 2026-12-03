#include "ReturnStack.h"
int main() {
	ReturnStack myStack;
	ReturnRecord item1 = { 101,"Ahmed" };
	ReturnRecord item2 = { 102, "Ali" };
	myStack.push(item1);
	myStack.push(item2);
	myStack.display();
	return 0;
}
