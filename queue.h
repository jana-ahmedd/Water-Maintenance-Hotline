#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <string>
#include "linked_list.h"
#include "stack.h"
#include "bst.h"
using namespace std;

const int MAX = 100;
int reportID[MAX];
string queuelocation[MAX];
string queueDescription[MAX];

int front = -1;
int rear = -1;

bool queueisEmpty() {
    return front == -1;
}

bool queueisFull() {
    return rear == MAX - 1;
}

bool reportIdExists(int id) {
    if (queueisEmpty()) return false;

    for (int i = front; i <= rear; i++) {
        if (reportID[i] == id) return true;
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
    string descr;

    cout << "Enter report ID: ";
    if (!(cin >> id)) {
        cout << "Invalid input! ID must be a number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    cin.ignore();

    if (id <= 0) {
        cout << "Invalid Report ID!" << endl;
        return;
    }

    if (reportIdExists(id)) {
        cout << "Report Id already Exists \n";
        return;
    }

    cout << "Enter location: ";
    getline(cin, loc);

    if (loc.empty()) {
        cout << "Location cant be empty \n";
        return;
    }

    if (!checkLocation(id, loc)) {
        cout << "Location doesn't match ID" << endl;
        return;
    }

    treeNode* existing = searchNode(root, id);
    if (existing != NULL && existing->data.status != "Fixed") {
        cout << "Incident already exists \n";
        return;
    }

    cout << "Enter description: " << endl;
    getline(cin, descr);

    if (descr.empty()) {
        cout << "Description cant be empty \n";
        return;
    }

    if (queueisEmpty()) front = 0;
    rear++;

    reportID[rear] = id;
    queuelocation[rear] = loc;
    queueDescription[rear] = descr;

    Incident inc;
    inc.id = id;
    inc.location = loc;
    inc.description = descr;
    inc.status = "Pending";

    if (existing != NULL) existing->data = inc;
    else root = insertNode(root, inc);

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
    string loc = queuelocation[front];

    cout << "Processing Report ID: " << reportID[front] << endl;
    cout << "Location: " << queuelocation[front] << endl;
    cout << "Description: " << queueDescription[front] << endl;

    push(id, loc);
    updateSegment(id, "Fixed");
    updateIncidentStatus(id, "Fixed");

    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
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
    cout << "Location: " << queuelocation[front] << endl;
    cout << "Description: " << queueDescription[front] << endl;
}

int getSize() {
    if (queueisEmpty()) return 0;
    return rear - front + 1;
}

void displayQueue() {
    if (queueisEmpty()) {
        cout << "Queue is empty!\n";
        return;
    }

    cout << "Pending Leak Reports: \n";
    for (int i = front; i <= rear; i++) {
        cout << "Report ID: " << reportID[i]
             << " | Location: " << queuelocation[i]
             << " | Description: " << queueDescription[i] << endl;
    }
}

#endif
