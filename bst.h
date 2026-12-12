#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Incident {
    int id;
    string location;
    string status;
    string description;
};

void printIncident(Incident inc) {
    cout << left << setw(6) << inc.id
         << setw(16) << inc.location
         << setw(13) << inc.status
         << inc.description << endl;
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
    if (root == NULL) return createNode(inc);

    if (inc.id < root->data.id)
        root->left = insertNode(root->left, inc);
    else if (inc.id > root->data.id)
        root->right = insertNode(root->right, inc);
    else
        return root;

    return root;
}

treeNode* searchNode(treeNode* root, int id) {
    if (root == NULL || root->data.id == id) return root;
    if (id < root->data.id) return searchNode(root->left, id);
    return searchNode(root->right, id);
}

void updateIncidentStatus(int id, string newstatus) {
    treeNode* temp = searchNode(root, id);
    if (temp != NULL) temp->data.status = newstatus;
}

treeNode* findMin(treeNode* root) {
    while (root->left != NULL) root = root->left;
    return root;
}

treeNode* deleteNode(treeNode* root, int id) {
    if (root == NULL) return NULL;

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

#endif
