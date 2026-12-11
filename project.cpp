#include<iostream>
#include<string>
#include <iomanip>
#include<algorithm>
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
        if (temp->id == id) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}
bool checkLocation(int id, string loc) {
    Node* temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            return temp->location == loc;
        }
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
    }
    else {
        Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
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

    if (prev == NULL) {
        head = temp->next;
    }
    else {
        prev->next = temp->next;
    }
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
    }
    else {
        top++;
        solvedIncidents[top] = id;
        solvedLocations[top] = loc;
        cout << "Incident added to solved history successfully! \n";

    }
}
void pop() {
    if (stackisEmpty()) {
        cout << "Stack Underflow! \n";
    }
    else {
        cout << "Removed solved incident ID: " << solvedIncidents[top] << " | Location: " << solvedLocations[top] << endl;
        top--;
    }
}
void peek() {
    if (stackisEmpty()) {
        cout << "Stack is empty! No solved incidents \n";
    }
    else {
        cout << "Last solved incident ID:" << solvedIncidents[top] << " | Location: " << solvedLocations[top] << endl;
    }
}
void display() {
    if (stackisEmpty()) {
        cout << "No solved incidents \n";
    }
    else {
        cout << "\n ---Solved Incidents --- \n";
        for (int i = top; i >= 0; i--) {
            cout << "Incidents ID: " << solvedIncidents[i] << " | Location: " << solvedLocations[i] << endl;
        }
    }
}
struct Incident {
    int id;
    string location;
    string status;
    string description;

};

void printIncident(Incident inc) {
    cout << left << setw(6) << inc.id << setw(16) << inc.location << setw(13) << inc.status << inc.description << endl;
}

struct treeNode {
    Incident data;
    treeNode* left;
    treeNode* right;
};

treeNode* root = NULL;

treeNode* createNode(Incident inc) {
    treeNode* n = new treeNode;
    n->data = inc;
    n->left = NULL;
    n->right = NULL;
    return n;
}

treeNode* insertNode(treeNode* root, Incident inc) {
    if (root == NULL)
        return createNode(inc);

    if (inc.id < root->data.id)
        root->left = insertNode(root->left, inc);

    else if (inc.id > root->data.id)
        root->right = insertNode(root->right, inc);

    else
        return root;

    return root;
}

treeNode* searchNode(treeNode* root, int id) {
    if (root == NULL || root->data.id == id)
        return root;
    if (id < root->data.id)
        return searchNode(root->left, id);
    return searchNode(root->right, id);
}

void updateIncidentStatus(int id, string newstatus) {
    treeNode* temp = searchNode(root, id);
    if (temp != NULL) {
        temp->data.status = newstatus;
    }
}

treeNode* findMin(treeNode* root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

treeNode* deleteNode(treeNode* root, int id) {
    if (root == NULL)
        return NULL;
    if (id < root->data.id)
        root->left = deleteNode(root->left, id);
    else if (id > root->data.id)
        root->right = deleteNode(root->right, id);
    else {
        if (root->left == NULL) {
            treeNode* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == NULL) {
            treeNode* temp = root->left;
            delete root;
            return temp;
        }
        treeNode* succ = findMin(root->right);
        root->data = succ->data;
        root->right = deleteNode(root->right, succ->data.id);
    }
    return root;
}

void inorder(treeNode* root) {
    if (root == NULL) return;
    inorder(root->left);
    printIncident(root->data);
    inorder(root->right);
}

void preorder(treeNode* root) {
    if (root == NULL) return;
    printIncident(root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(treeNode* root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printIncident(root->data);
}

int countNodes(treeNode* root) {
    if (root == NULL) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int treeHeight(treeNode* root) {
    if (root == NULL) return 0;
    int l = treeHeight(root->left);
    int r = treeHeight(root->right);
    if (l > r) return l + 1;
    return r + 1;
}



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

    if (queueisEmpty()) {
        front = 0;
    }
    rear++;

    reportID[rear] = id;
    queuelocation[rear] = loc;
    queueDescription[rear] = descr;
    Incident inc;
    inc.id = id;
    inc.location = loc;
    inc.description = descr;
    inc.status = "Pending";

    if (existing != NULL) {
        existing->data = inc;
    }
    else {
        root = insertNode(root, inc);
    }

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
    string descr = queueDescription[front];
    cout << "Processing Report ID: " << reportID[front] << endl;
    cout << "Location: " << queuelocation[front] << endl;
    cout << "Description: " << queueDescription[front] << endl;

    push(id, loc);
    updateSegment(id, "Fixed");
    updateIncidentStatus(id, "Fixed");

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
    cout << "Location: " << queuelocation[front] << endl;
    cout << "Description: " << queueDescription[front] << endl;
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
    cout << "Pending Leak Reports: \n";

    for (int i = front; i <= rear; i++) {
        cout << "Report ID: " << reportID[i] << " | Location: " << queuelocation[i] << " | Description: " << queueDescription[i] << endl;
    }
}

struct Report {
    int id;
    string location;
    string problem;
};

int linearSearch(int id) {
    for (int i = front; i <= rear; i++) {
        if (reportID[i] == id) {
            return i;
        }
    }
    return -1;
}

void bubbleSort()
{
    if (queueisEmpty())
    {
        cout << "Queue is empty!\n";
        return;
    }
int n=getSize();
int ids[MAX];
string locs[MAX];
string descs[MAX];
for(int i=0;i<n;i++){
    ids[i]=reportID[front+i];
    locs[i]=queuelocation[front+i];
    descs[i]=queueDescription[front+i];
}
    for (int i = 0; i <n-1; i++)
    {
        for (int j = 0; j < n -1-i; j++)
        {
            if (ids[j] > ids[j + 1])
            {
                swap(ids[j], ids[j + 1]);
                swap(locs[j], locs[j + 1]);     
            swap(descs[j], descs[j + 1]);
        }
    }
}

    cout << "Reports sorted successfully in Ascending order!\n";
   for(int i=0;i<n;i++){
    cout<<"Report ID: " << ids[i] << " | Location: " << locs[i] << " | Description: " << descs[i] << endl;
   }
}


int main() {
    int choice;
    int id;
    int result;

    do {
        cout << "\n========== WATER MAINTENANCE SYSTEM ==========\n";
        cout << "1. Add Segment\n";
        cout << "2. Delete Segment\n";
        cout << "3. Search Segment\n";
        cout << "4. Display All Segments\n";
cout<<"----------------------------------------------\n";
        cout << "5. Add Leak Report (Enqueue)\n";
        cout << "6. Process Report (Dequeue)\n";
        cout << "7. Show First Report\n";
        cout << "8. Display All Reports\n";
        cout << "9. Display Queue Size\n";
        cout << "10. Linear Search Report\n";
        cout << "11. Bubble Sort Reports by ID\n";
cout<<"----------------------------------------------\n";
        cout << "12. Remove Last Solved Incident (Pop)\n";
        cout << "13. Show Last Solved Incident (Peek)\n";
        cout << "14. Display Solved Incidents\n";
        cout<<" 15. Display size : \n";
cout<<"----------------------------------------------\n";
        cout << "16. Search Incident\n";
        cout << "17. Display Inorder\n";
        cout << "18. Display Preorder\n";
        cout << "19. Display Postorder\n";
        cout << "20. Count Incidents\n";
        cout << "21. Delete Incident\n";

        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            choice=-1;
            continue;
        }

        switch (choice) {
        case 1:
            addSegment();
            break;

        case 2:
            deleteSegment();
            break;

        case 3:
            searchSegment();
            break;

        case 4:
            traverseList();
            break;

        case 5:
            enqueue();
            break;

        case 6:
            dequeue();
            break;

        case 7:
            showFront();
            break;

        case 8:
            displayQueue();
            break;

        case 9:
            cout << "Queue Size: " << getSize() << endl;
            break;

        case 10:
            if (queueisEmpty()) {
                cout << "Queue is empty!\n";
                break;
            }

            cout << "Enter Report ID to search: ";
            if (!(cin >> id)) {
                cout << "Invalid input! ID must be a number.\n";
                cin.clear();
                cin.ignore(1000, '\n');
                break;
            }

            result = linearSearch(id);
            cout << endl;

            if (result != -1) {
                cout << "Report found!\n";
                cout << "Report ID: " << reportID[result]<<" | "<<"Location: " << queuelocation[result] << endl;
                
            }
            else {
                cout << "Report not found!\n";
            }
            break;

        case 11:
            if (queueisEmpty()) {
                cout << "Queue is empty!\n";
            }
            else {
                bubbleSort();
            }
            break;
            
            case 12:
            pop();
            break;

        case 13:
            peek();
            break;

        case 14:
            display();
            break;

            case 15:
            cout << "Number of solved incidents: " << size() << endl;
            break;

        case 16: {
            cout << "Enter Incident ID to search: ";
            if (!(cin >> id)) {
                cout << "Invalid input! ID must be a number.\n";
                cin.clear();
                cin.ignore(1000, '\n');
                break;
            }

            treeNode* found = searchNode(root, id);

            if (found != NULL) {
                cout << "\nIncident Found:\n";
                printIncident(found->data);
            }
            else {
                cout << "Incident not found!\n";
            }
            break;
        }

        case 17:
            if (root == NULL)
                cout << "Tree is empty!\n";
            else {
                cout << "Inorder Traversal:\n";
                inorder(root);
            }
            break;

        case 18:
            if (root == NULL)
                cout << "Tree is empty!\n";
            else {
                cout << "Preorder Traversal:\n";
                preorder(root);
            }
            break;

        case 19:
            if (root == NULL)
                cout << "Tree is empty!\n";
            else {
                cout << "\nPostorder Traversal:\n";
                postorder(root);
            }
            break;

        case 20:
            cout << "Number of Incidents: "
                << countNodes(root) << endl;
            break;

        case 21:
            cout << "Tree Height: "
                << treeHeight(root) << endl;
            break;

        case 22:
            cout << "Enter Incident ID to delete: ";
            if (!(cin >> id)) {
                cout << "Invalid input! ID must be a number.\n";
                cin.clear();
                cin.ignore(1000, '\n');
                break;
            }

            if (searchNode(root, id) == NULL) {
                cout << "Incident not found!\n";
            }
            else if (searchNode(root, id)->data.status == "Pending") {
                cout << "Cannot delete! Incident is still Pending.\n";
            }
            else {
                root = deleteNode(root, id);
                cout << "Incident deleted successfully!\n";
            }
            break;

        case 0:
            cout << "Exiting Water Maintenance System...\n";
            break;

        default:
            cout << "Invalid Choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}