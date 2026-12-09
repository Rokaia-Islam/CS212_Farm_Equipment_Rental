
#include"Queue.h"
using namespace std;

 Queue::Queue() {
	front = NULL;
	rear = NULL;
	count = 0;
}

Queue::~Queue() {
	clear();
}
void Queue::Enqueue(struct RentalRequest val) {
	struct reqNode* temp = new reqNode;
	temp->data = val;
	temp->next = NULL;
	if (rear == NULL) {
		front = temp;
		rear = temp;

	}
	else {
		rear->next = temp;
		rear = temp;
	}
	count++;
}
bool Queue::Dequeue(struct RentalRequest& val) {
	if (front == NULL) {
		return false;
	}
	struct reqNode* temp = front;
	val = front->data;
	front = front->next;
	if (front == NULL) {
		rear = NULL;
	}
	delete temp;
	count--;
	return true;
}
bool Queue::Front( struct RentalRequest &val) const{
	if (front == NULL) {
		return false;
	}
	val = front->data;
	return true;
}
bool Queue::isEmpty()const {
	return front == nullptr;
}
int Queue::size()const {
	return count;

}
void Queue::Display()const {
	struct reqNode* temp = front;
	if (front == NULL) {
		cout << "Queue is empty" << endl;
		return;
	}
	int position=1;
	while (temp != NULL) {
	int position=1;
		cout <<position<< ". Request #" << temp->data.requestId
             << " | Customer: " << temp->data.customerName
             << " | Equipment ID: " <<temp->data.equipmentId
             << " | Days: " << temp->data.days << "\n\n";
		temp = temp->next;
		position++;
    }
}
bool Queue::contains(int id) const {
	struct reqNode* temp = front;
	while (temp != NULL) {
		if (temp->data.requestId == id)
			return true;
		temp = temp->next;
	}
	return false;

}
void Queue::clear() {
	struct RentalRequest maro;
	while (Dequeue(maro)) {

	}
}
