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

    
   

    Node* insertNode(Node* node, const Task& task);


public:

    AVLTree();
    ~AVLTree();

    bool addTask(const Task& task);
    

   



    bool saveToFile(const QString& filePath);
    bool loadFromFile(const QString& filePath);
};

#endif
