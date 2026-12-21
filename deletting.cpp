#include "deleting.h"
#include <algorithm>

using std::max;


AVLTree::Node* AVLTree::findMin(AVLTree::Node* node)
{
    while (node != nullptr && node->left != nullptr)
    {
        node = node->left;
    }

    return node;
}

AVLTree::Node* AVLTree::deleteNode(AVLTree::Node* node, int id)
{
    if (node == nullptr)
    {
        return nullptr;
    }

    if (id < node->task.id)
    {
        node->left = deleteNode(node->left, id);
    }
    else if (id > node->task.id)
    {
        node->right = deleteNode(node->right, id);
    }
    else
    {
        if (node->left == nullptr || node->right == nullptr)
        {
            AVLTree::Node* child =
                (node->left != nullptr) ? node->left : node->right;

            delete node;
            return child;
        }

       
        AVLTree::Node* successor = findMin(node->right);
        node->task = successor->task;

        node->right = deleteNode(node->right, successor->task.id);
    }

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    if (balance > 1 && getBalance(node->left) >= 0)
    {
        return rotateRight(node);
    }

    if (balance > 1 && getBalance(node->left) < 0)
    {
        return rotateLeftRight(node);
    }

    if (balance < -1 && getBalance(node->right) <= 0)
    {
        return rotateLeft(node);
    }

    if (balance < -1 && getBalance(node->right) > 0)
    {
        return rotateRightLeft(node);
    }

    return node;
}

bool AVLTree::deleteTask(int id)
{
    if (searchNode(root, id) == nullptr)
    {
        return false;
    }

    root = deleteNode(root, id);
    return true;
}
