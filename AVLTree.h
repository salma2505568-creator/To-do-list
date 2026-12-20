#ifndef AVLTREE_H
#define AVLTREE_H

#include <QString>
#include <QDate>
#include <vector>

struct Task
{
    int id = 0;
    QString title;
    QString description;
    QDate dueDate;
    QString priority;
    bool completed = false;
};

class AVLTree
{
private:

    struct Node
    {
        Task task;
        Node* left;
        Node* right;
        int height;

        Node(const Task& t)
        {
            task = t;
            left = nullptr;
            right = nullptr;
            height = 1;
        }
    };

    Node* root;

    int getHeight(Node* node);
    int getBalance(Node* node);

    Node* rotateRight(Node* y);
    Node* rotateLeft(Node* x);
    Node* rotateLeftRight(Node* node);
    Node* rotateRightLeft(Node* node);

    Node* insertNode(Node* node, const Task& task);

    Node* deleteNode(Node* node, int id);

    Node* findMin(Node* node);

    Node* searchNode(Node* node, int id);

    void inorderTraversal(Node* node, std::vector<Task>& tasks);

    void destroyTree(Node* node);

public:

    AVLTree();
    ~AVLTree();

    // Prevent copying (the tree owns raw pointers)
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    bool addTask(const Task& task);
    bool deleteTask(int id);

    bool searchTask(int id, Task& result);

    bool updateTask(int id, Task newTask);

    bool markCompleted(int id);

    std::vector<Task> getAllTasks();

    // ===== Save / Load (.txt file) =====
    bool saveToFile(const QString& filePath);
    bool loadFromFile(const QString& filePath);
};

#endif