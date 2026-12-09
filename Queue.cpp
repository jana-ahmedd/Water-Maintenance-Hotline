#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;

int reportID[MAX];
string location[MAX];

int front = -1;
int rear = -1;

bool isEmpty() {
	return front == -1;
}

bool isFull() {
	return rear == MAX - 1;
}

void enqueue() {
	if (isFull()) {
		cout << "Queue is full!\n";
		return;
	}
	int id;
	string loc;

	cout << "Enter report ID: ";
	cin >> id;
	cout << "Enter location: ";
	cin >> loc;

	if (isEmpty()) {
		front = 0;
	}

	rear++;

	reportID[rear] = id;
	location[rear] = loc;

	cout << "Report added successfully!\n";
}

void dequeue() {
	if (isEmpty()) {
		cout << "Queue is empty! No reports to process.\n";
		return;
	}
	cout << "Processing Report ID: " << reportID[front] << endl;
	if (front == rear) {
		front = -1;
		rear = -1;
	}
	else {
		front++;
	}
	cout << "Report processed successfully!\n";
}
void showFront() {
	if (isEmpty()) {
		cout << "Queue is empty!\n";
		return;
	}

	cout << "Report ID: " << reportID[front] << endl;
	cout << "Location: " << location[front] << endl;
}

int getSize() {
	if (isEmpty()) {
		return 0;
	}
	return rear - front + 1;
}

void displayQueue() {
	if (isEmpty()) {
		cout << "Queue is empty!\n";
		return;
	}
	cout << "\nPending Leak Reports: \n";
	
	for (int i = front; i <= rear; i++) {
		cout << "Report ID: " << reportID[i] << " | Location: " << location[i] << endl;
	}
}