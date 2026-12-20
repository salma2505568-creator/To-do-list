#include "deleting.h"
#include <algorithm>

using std::max;

// Find the smallest node in a subtree.
// This is used to find the Inorder Successor when deleting a node
// that has two children.
AVLTree::Node* AVLTree::findMin(AVLTree::Node* node)
{
    while (node != nullptr && node->left != nullptr)
    {
        node = node->left;
    }

    return node;
}

// Delete a node by its task ID, then restore the AVL Tree balance.
AVLTree::Node* AVLTree::deleteNode(AVLTree::Node* node, int id)
{
    // The ID was not found in this subtree.
    if (node == nullptr)
    {
        return nullptr;
    }

    // Search for the task in the left or right subtree.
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
        // Case 1: The node has no children or only one child.
        if (node->left == nullptr || node->right == nullptr)
        {
            AVLTree::Node* child =
                (node->left != nullptr) ? node->left : node->right;

            delete node;
            return child;
        }

        // Case 2: The node has two children.
        // Copy the Inorder Successor (smallest node in the right subtree).
        AVLTree::Node* successor = findMin(node->right);
        node->task = successor->task;

        // Delete the successor from the right subtree.
        node->right = deleteNode(node->right, successor->task.id);
    }

    // Update the height after deletion.
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    // Calculate the balance factor.
    int balance = getBalance(node);

    // LL case
    if (balance > 1 && getBalance(node->left) >= 0)
    {
        return rotateRight(node);
    }

    // LR case
    if (balance > 1 && getBalance(node->left) < 0)
    {
        return rotateLeftRight(node);
    }

    // RR case
    if (balance < -1 && getBalance(node->right) <= 0)
    {
        return rotateLeft(node);
    }

    // RL case
    if (balance < -1 && getBalance(node->right) > 0)
    {
        return rotateRightLeft(node);
    }

    return node;
}

// Public function used by the rest of the project to delete a task by ID.
bool AVLTree::deleteTask(int id)
{
    if (searchNode(root, id) == nullptr)
    {
        return false;
    }

    root = deleteNode(root, id);
    return true;
}
