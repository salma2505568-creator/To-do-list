#ifndef AVLTREE_H
#define AVLTREE_H

#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

struct Task {
    int id;
    string title;
    string priority;
    bool isCompleted;

    Task() : id(0), title(""), priority("Low"), isCompleted(false) {}

    Task(int taskId, string taskTitle, string taskPriority = "Medium", bool done = false)
        : id(taskId), title(taskTitle), priority(taskPriority), isCompleted(done) {}

    bool operator<(const Task& other) const { return id < other.id; }
    bool operator>(const Task& other) const { return id > other.id; }
    bool operator==(const Task& other) const { return id == other.id; }
};

class AVLTree {
public:
    struct Node {
        Task data;
        int height;
        Node* left;
        Node* right;

        Node() : height(1), left(nullptr), right(nullptr) {}

        Node(const Task& item)
            : data(item), height(1), left(nullptr), right(nullptr) {}
    };

private:
    Node* myRoot;

    int getHeight(Node* node) const {
        if (node == nullptr)
            return 0;
        return node->height;
    }

    int getBalance(Node* node) const {
        if (node == nullptr)
            return 0;
        return getHeight(node->left) - getHeight(node->right);
    }

    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));

        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = 1 + max(getHeight(x->left), getHeight(x->right));
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));

        return y;
    }

    Node* rotateLeftRight(Node* node) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    Node* rotateRightLeft(Node* node) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    Node* rebalance(Node* node) {
        if (node == nullptr)
            return nullptr;

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        if (balance > 1) {
            if (getBalance(node->left) >= 0)
                return rotateRight(node);
            else
                return rotateLeftRight(node);
        }

        if (balance < -1) {
            if (getBalance(node->right) <= 0)
                return rotateLeft(node);
            else
                return rotateRightLeft(node);
        }

        return node;
    }

    void inorderAux(Node* subtreeRoot) const {
        if (subtreeRoot != nullptr) {
            inorderAux(subtreeRoot->left);
            cout << "[ID: " << subtreeRoot->data.id << "] "
                 << subtreeRoot->data.title
                 << " (" << subtreeRoot->data.priority << ") - "
                 << (subtreeRoot->data.isCompleted ? "Done" : "Pending")
                 << " | BF: " << getBalance(subtreeRoot) << endl;
            inorderAux(subtreeRoot->right);
        }
    }

    void destroyTree(Node*& subtreeRoot) {
        if (subtreeRoot != nullptr) {
            destroyTree(subtreeRoot->left);
            destroyTree(subtreeRoot->right);
            delete subtreeRoot;
            subtreeRoot = nullptr;
        }
    }

public:
    AVLTree() : myRoot(nullptr) {}

    ~AVLTree() {
        destroyTree(myRoot);
    }

    bool isEmpty() const {
        return myRoot == nullptr;
    }

    void displayTasks() const {
        if (isEmpty()) {
            cout << "To-Do List is empty.\n";
            return;
        }
        inorderAux(myRoot);
    }
};

#endif