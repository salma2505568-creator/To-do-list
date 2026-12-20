#include <iostream>
using namespace std;


void AVLTree::destroyTree(Node* node){
    if (node == nullptr)
        return;

    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

int AVLTree::getHeight(Node* node)
{
    if (node == nullptr)
        return 0;
    return node->height;
}

int AVLTree::getBalance(Node* node)
{
    if (node == nullptr)
        return 0;
    return getHeight(node->left) - getHeight(node->right);
}

vector<Task> AVLTree::getAllTasks()
{
    vector<Task> tasks;
    inorderTraversal(root, tasks);
    return tasks;
}
