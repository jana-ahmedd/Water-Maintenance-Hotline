#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <string>
using namespace std;

const int MAX_COMPLAINTS = 100;
int solvedIncidents[MAX_COMPLAINTS];
string solvedLocations[MAX_COMPLAINTS];
int top = -1;

bool stackisEmpty() {
    return top == -1;
}

bool stackisFull() {
    return top == MAX_COMPLAINTS - 1;
}

int size() {
    return top + 1;
}

void push(int id, string loc) {
    if (stackisFull()) {
        cout << "Stack Overflow! \n";
    } else {
        top++;
        solvedIncidents[top] = id;
        solvedLocations[top] = loc;
        cout << "Incident added to solved history successfully! \n";
    }
}

void pop() {
    if (stackisEmpty()) {
        cout << "Stack Underflow! \n";
    } else {
        cout << "Removed solved incident ID: " << solvedIncidents[top]
             << " | Location: " << solvedLocations[top] << endl;
        top--;
    }
}

void peek() {
    if (stackisEmpty()) {
        cout << "Stack is empty! No solved incidents \n";
    } else {
        cout << "Last solved incident ID:" << solvedIncidents[top]
             << " | Location: " << solvedLocations[top] << endl;
    }
}

void display() {
    if (stackisEmpty()) {
        cout << "No solved incidents \n";
    } else {
        cout << "\n ---Solved Incidents --- \n";
        for (int i = top; i >= 0; i--) {
            cout << "Incidents ID: " << solvedIncidents[i]
                 << " | Location: " << solvedLocations[i] << endl;
        }
    }
}

#endif
