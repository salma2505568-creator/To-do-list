#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Task {
    int id;
    string title;
    string priority;
    bool isCompleted;
};

class AVLTree {
public:
    struct Node {
        Task data;
        int height;
        Node* left;
        Node* right;
    };

    void inorderTraversal(Node* node, vector<Task>& tasks) const;
};

void AVLTree::inorderTraversal(Node* node, vector<Task>& tasks) const
{
    if (node == nullptr)
        return;

    inorderTraversal(node->left, tasks);
    tasks.push_back(node->data);
    inorderTraversal(node->right, tasks);
}