#ifndef SEARCH_SORT_H
#define SEARCH_SORT_H

#include <iostream>
#include <algorithm>
#include "queue.h"
using namespace std;

int linearSearch(int id) {
    for (int i = front; i <= rear; i++) {
        if (reportID[i] == id) return i;
    }
    return -1;
}

void bubbleSort() {
    if (queueisEmpty()) {
        cout << "Queue is empty!\n";
        return;
    }

    for (int i = front; i < rear; i++) {
        for (int j = front; j < rear - (i - front); j++) {
            if (reportID[j] > reportID[j + 1]) {
                swap(reportID[j], reportID[j + 1]);
                swap(queuelocation[j], queuelocation[j + 1]);
                swap(queueDescription[j], queueDescription[j + 1]);
            }
        }
    }
  for(int i=front;i<=rear;i++){
    cout<<"ID :"<<reportID[i]<<" | Location :"<<queuelocation[i]<<" | Description :"<<queueDescription[i]<<endl;
  }
}

#endif
