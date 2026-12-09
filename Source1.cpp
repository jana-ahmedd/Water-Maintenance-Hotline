#include <iostream>
using namespace std;

const int MAX_COMPLAINTS = 100;

int solvedIncidents[MAX_COMPLAINTS];
int top = -1;

bool isEmpty() {
	return top == -1;
}
bool isFull() {
	return top == MAX_COMPLAINTS - 1;
}
int size() {
	return top + 1;
}
void push(int id) {
	if (isFull()) {
		cout << "Stack Overflow! \n";
	} 
	else {
		top++;
		solvedIncidents[top] = id;
		cout << "Incident added to solved history successfully! \n";
	}
}
void pop() {
	if (isEmpty()) {
		cout << "Stack Underflow! \n";
	}
	else {
		cout << "Removed solved incident ID: " << solvedIncidents[top] << endl; 
	top--;
	}
}
void peek() {
	if (isEmpty()) {
		cout << "Stack is empty! No solved incidents \n";
	}
	else {
		cout << "Last solved incident ID:" << solvedIncidents[top] << endl;
	}
}
void display() {
	if (isEmpty()) {
		cout << "No solved incidents yet. \n";
	}
	else {
		cout << "\n ---Solved Incidents (Top to Bottom) --- \n";
		for (int i = top; i >= 0; i--) {
			cout << "Incidents ID: " << solvedIncidents[i] << endl;
		}
	}
}

int main() {
	int choice;
	int id;

	do {
		cout << "\n==================================\n";
		cout << "        SOLVED INCIDENTS STACK\n";
		cout << "====================================\n";

		cout << "1. Add solved incident (Push)\n";
		cout << "2. Remove last solved incident (Pop)\n";
		cout << "3. Show last solved incident (Peek)\n";
		cout << "4. Display all solved incidents (Display)\n";
		cout << "5. Show number of solved incidents (Size)\n";
		cout << "6. Exit\n";
        
		cout << "Enter your choice: ";
		cin >> choice;

		switch (choice) {
		case 1: 
			cout << "Enter solved incident ID: ";
			cin >> id;
			push(id);
			break;

		case 2:
			pop();
			break;

		case 3:
			peek();
			break;

		case 4:
			display();
			break;

		case 5: 
			cout << "Number of solved incidents: " << size() << endl;
			break;

		case 6:
			cout << "Exiting Stack...\n";
			break;

		default:
			cout << "Invalid choice! Try again.\n";
		}
	} while (choice != 6);
	return 0;
}
