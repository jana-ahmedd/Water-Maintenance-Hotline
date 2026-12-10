#include <iostream>
#include <string>
using namespace std;


const int MAX = 100;

int reportID[MAX];
string location[MAX];

int front = -1;
int rear = -1;

bool queueisEmpty() {
    return front == -1;
}

bool queueisFull() {
    return rear == MAX - 1;
}

bool reportIdExists(int id) {
    if (queueisEmpty()) {
        return false;
    }
    for (int i = front;i <= rear;i++) {
        if (reportID[i] == id) {
            return true;
        }
     
    }
    return false;
}

void enqueue() {
    if (queueisFull()) {
        cout << "Queue is full!\n";
        return;
    }
    int id;
    string loc;

    cout << "Enter report ID: ";
    cin >> id;

    if (id <= 0) {
        cout << "Invalid Report ID!" << endl;
        return;
    } 

    if (reportIdExists(id)) {
        cout << "Report Id already Exists \n";
        return;
    }
    cout << "Enter location: ";
    cin.ignore();
    getline(cin, loc);
    if (loc.empty()) {
        cout << "Location cant be empty \n";
        return;
    }
    
    if (!checkLocation(id, loc)) {
        cout << "Location doesn't match ID" << endl;
        return;
    }

    if (queueisEmpty()) {
        front = 0;
    }
    rear++;

    reportID[rear] = id;
    location[rear] = loc;

    cout << "Report added successfully!\n";
}

void dequeue() {
    if (queueisEmpty()) {
        cout << "Queue is empty! No reports to process.\n";
        return;
    }
    if (stackisFull()) {
        cout << " Solved incidents history is full.\n";
        return;
    }
    int id = reportID[front];
    string loc = location[front];
    cout << "Processing Report ID: " << reportID[front] << endl;
    cout << "Location: " << location[front] << endl;

    push(id, loc);
    updateSegment(id, "Fixed");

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
    if (queueisEmpty()) {
        cout << "Queue is empty!\n";
        return;
    }

    cout << "Report ID: " << reportID[front] << endl;
    cout << "Location: " << location[front] << endl;
}

int getSize() {
    if (queueisEmpty()) {
        return 0;
    }
    return rear - front + 1;
}

void displayQueue() {
    if (queueisEmpty()) {
        cout << "Queue is empty!\n";
        return;
    }
    cout << "\nPending Leak Reports: \n";

    for (int i = front; i <= rear; i++) {
        cout << "Report ID: " << reportID[i] << " | Location: " << location[i] << endl;
    }
}

