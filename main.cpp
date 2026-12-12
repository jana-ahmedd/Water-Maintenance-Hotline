#include <iostream>
#include <string>
#include "linked_list.h"
#include "stack.h"
#include "bst.h"
#include "queue.h"
#include "search_sort.h"
using namespace std;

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
        cout << "----------------------------------------------\n";
        cout << "5. Add Leak Report (Enqueue)\n";
        cout << "6. Process Report (Dequeue)\n";
        cout << "7. Show First Report\n";
        cout << "8. Display All Reports\n";
        cout << "9. Display Queue Size\n";
        cout << "10. Linear Search Report\n";
        cout << "11. Bubble Sort Reports by ID\n";
        cout << "----------------------------------------------\n";
        cout << "12. Remove Last Solved Incident (Pop)\n";
        cout << "13. Show Last Solved Incident (Peek)\n";
        cout << "14. Display Solved Incidents\n";
        cout << "15. Display size \n";
        cout << "----------------------------------------------\n";
        cout << "16. Search Incident\n";
        cout << "17. Display Inorder\n";
        cout << "18. Display Preorder\n";
        cout << "19. Display Postorder\n";
        cout << "20. Count Incidents\n";
        cout << "21. Display Tree Height\n";
        cout << "22. Delete Incident\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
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
            if (result != -1) {
                cout << "Report found!\n";
                cout << "Report ID: " << reportID[result]
                     << " | Location: " << queuelocation[result] << endl;
            } else {
                cout << "Report not found!\n";
            }
            break;

        case 11:
            if (queueisEmpty()) cout << "Queue is empty!\n";
            else {
                bubbleSort();
                cout << "Reports sorted by ID successfully!\n";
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
            } else cout << "Incident not found!\n";
            break;
        }

        case 17:
            if (root == NULL) cout << "Tree is empty!\n";
            else {
                cout << "Inorder Traversal:\n";
                inorder(root);
            }
            break;

        case 18:
            if (root == NULL) cout << "Tree is empty!\n";
            else {
                cout << "Preorder Traversal:\n";
                preorder(root);
            }
            break;

        case 19:
            if (root == NULL) cout << "Tree is empty!\n";
            else {
                cout << "\nPostorder Traversal:\n";
                postorder(root);
            }
            break;

        case 20:
            cout << "Number of Incidents: " << countNodes(root) << endl; 
            break;
        case 21:
            cout << "Tree Height: " << treeHeight(root) << endl; 
            break;

        case 22:
            cout << "Enter Incident ID to delete: ";
            if (!(cin >> id)) {
                cout << "Invalid input! ID must be a number.\n";
                cin.clear();
                cin.ignore(1000, '\n');
                break;
            }
            if (searchNode(root, id) == NULL) cout << "Incident not found!\n";
            else if (searchNode(root, id)->data.status == "Pending")
                cout << "Cannot delete! Incident is still Pending.\n";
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
