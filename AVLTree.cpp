#include "AVLTree.h"
#include <algorithm>

#include <QFile>
#include <QSaveFile>
#include <QStringList>

using namespace std;

// ================== Constructor / Destructor ==================

AVLTree::AVLTree()
{
    root = nullptr;
}

AVLTree::~AVLTree()
{
    destroyTree(root);
}

// ================== Search ==================

AVLTree::Node* AVLTree::searchNode(Node* node, int id)
{
    if (node == nullptr || node->task.id == id)
        return node;

    if (id < node->task.id)
        return searchNode(node->left, id);

    return searchNode(node->right, id);
}

bool AVLTree::searchTask(int id, Task& result)
{
    Node* node = searchNode(root, id);
    if (node == nullptr)
        return false;

    result = node->task;
    return true;
}

bool AVLTree::updateTask(int id, Task newTask)
{
    if (searchNode(root, id) == nullptr)
        return false;

    newTask.id = id;

    Node* found = searchNode(root, id);

    found->task = newTask;

    return true;

}

bool AVLTree::markCompleted(int id)
{
    Node* node = searchNode(root, id);
    if (node == nullptr)
        return false;

    node->task.completed = true;
    return true;
}
