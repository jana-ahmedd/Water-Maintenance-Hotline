#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <iostream>
#include <string>
using namespace std;

bool reportIdExists(int id);

struct Node {
    int id;
    string location;
    string condition;
    Node* next;
};

Node* head = NULL;

bool idExists(int id) {
    Node* temp = head;
    while (temp != NULL) {
        if (temp->id == id) return true;
        temp = temp->next;
    }
    return false;
}

bool checkLocation(int id, string loc) {
    Node* temp = head;
    while (temp != NULL) {
        if (temp->id == id) return temp->location == loc;
        temp = temp->next;
    }
    return false;
}

void addSegment() {
    Node* newNode = new Node();

    cout << "Enter segment ID: " << endl;
    if (!(cin >> newNode->id)) {
        cout << "Invalid input! ID must be a number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        delete newNode;
        return;
    }

    if (newNode->id <= 0) {
        cout << "Invalid Segment ID!" << endl;
        delete newNode;
        return;
    }

    if (idExists(newNode->id)) {
        cout << "Segment ID already exists!" << endl;
        delete newNode;
        return;
    }

    cout << "Enter segment location: " << endl;
    cin.ignore();
    getline(cin, newNode->location);
    if (newNode->location.empty()) {
        cout << "Location cant be empty \n";
        delete newNode;
        return;
    }

    cout << "Enter segment condition : " << endl;
    getline(cin, newNode->condition);
    if (newNode->condition.empty()) {
        cout << "condition cant be empty \n";
        delete newNode;
        return;
    }

    newNode->next = NULL;
    if (head == NULL) {
        head = newNode;
    } else {
        Node* temp = head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newNode;
    }
    cout << "Segment added successfully!" << endl;
}

void deleteSegment() {
    cout << "Enter segment ID to delete: " << endl;
    int id;
    if (!(cin >> id)) {
        cout << "Invalid input! ID must be a number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    Node* temp = head;
    Node* prev = NULL;

    if (head == NULL) {
        cout << "No segments to delete!" << endl;
        return;
    }

    if (reportIdExists(id)) {
        cout << "can't delete it's still pending \n";
        return;
    }

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Segment ID not found!" << endl;
        return;
    }

    if (prev == NULL) head = temp->next;
    else prev->next = temp->next;

    delete temp;
    cout << "Segment deleted successfully!" << endl;
}

void searchSegment() {
    cout << "Enter segment ID to search: " << endl;
    int id;
    if (!(cin >> id)) {
        cout << "Invalid input! ID must be a number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    Node* temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            cout << "Segment ID: " << temp->id << endl;
            cout << "Segment Location: " << temp->location << endl;
            cout << "Segment Condition: " << temp->condition << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Segment ID not found!" << endl;
}

void updateSegment(int id, string newCondition) {
    Node* temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            temp->condition = newCondition;
            cout << "Segment condition updated successfully!" << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Segment ID not found!" << endl;
}

void traverseList() {
    Node* temp = head;
    if (head == NULL) {
        cout << "List is empty " << endl;
        return;
    }

    while (temp != NULL) {
        cout << "======PipeLine Records======" << endl;
        cout << endl;
        cout << "Segment ID: " << temp->id << endl;
        cout << "Segment Location: " << temp->location << endl;
        cout << "Segment Condition: " << temp->condition << endl;
        cout << "------------------------------" << endl;
        temp = temp->next;
    }
}

#endif
