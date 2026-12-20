#include "AVLTree.h"
#include <algorithm>

#include <QFile>
#include <QSaveFile>
#include <QStringList>

using namespace std;

AVLTree::Node* AVLTree::insertNode(Node* node, const Task& task)
{


    if (node == nullptr)
        return new Node(task);

    if (task.id < node->task.id)
        node->left = insertNode(node->left, task);
    else if (task.id > node->task.id)
        node->right = insertNode(node->right, task);
    else
        return node;  
    
    
    

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

   
    int balance = getBalance(node);


    if (balance > 1)
    {
        if (task.id < node->left->task.id)
            return rotateRight(node);
        else
            return rotateLeftRight(node);
    }

    if (balance < -1)
    {
        if (task.id > node->right->task.id)
            return rotateLeft(node);
        else
            return rotateRightLeft(node);
    }

    return node;
}



bool AVLTree::addTask(const Task& task)
{
    if (searchNode(root, task.id) != nullptr)
        return false;   

    root = insertNode(root, task);
    return true;
}

/
static QString escapeField(const QString& text)
{
    QString result;
    for (QChar c : text)
    {
        if (c == '\\')      result += "\\\\";
        else if (c == '|')  result += "\\|";
        else if (c == '\n') result += "\\n";
        else if (c == '\r') continue;
        else                result += c;
    }
    return result;
}


static QStringList splitLine(const QString& line)
{
    QStringList fields;
    QString current;

    for (int i = 0; i < line.size(); i++)
    {
        QChar c = line[i];

        if (c == '\\' && i + 1 < line.size())
        {
            QChar next = line[++i];
            if (next == 'n') current += '\n';
            else             current += next;    
        }
        else if (c == '|')
        {
            fields.append(current);
            current.clear();
        }
        else
        {
            current += c;
        }
    }
    fields.append(current);
    return fields;
}


bool AVLTree::saveToFile(const QString& filePath)
{
    QString content;

    for (const Task& t : getAllTasks())
    {
        content += QString::number(t.id) + "|"
            + escapeField(t.title) + "|"
            + escapeField(t.description) + "|"
            + t.dueDate.toString("yyyy-MM-dd") + "|"
            + escapeField(t.priority) + "|"
            + (t.completed ? "1" : "0") + "\n";
    }

    QSaveFile file(filePath);
    if (!file.open(QIODevice::WriteOnly))
        return false;

    file.write(content.toUtf8());    
    return file.commit();
}

bool AVLTree::loadFromFile(const QString& filePath)
{
    QFile file(filePath);
    if (!file.exists())
        return true;

    if (!file.open(QIODevice::ReadOnly))
        return false;

    QString content = QString::fromUtf8(file.readAll());

   
    destroyTree(root);
    root = nullptr;

    const QStringList lines = content.split('\n');
    for (QString line : lines)
    {
        if (line.endsWith('\r'))     
            line.chop(1);
        if (line.trimmed().isEmpty())
            continue;

        QStringList f = splitLine(line);
        if (f.size() != 6)
            continue;              

        bool ok = false;
        Task t;
        t.id = f[0].toInt(&ok);
        t.title = f[1];
        t.description = f[2];
        t.dueDate = QDate::fromString(f[3], "yyyy-MM-dd");
        t.priority = f[4];
        t.completed = (f[5] == "1");

        if (ok)
            addTask(t);
    }

    return true;
}
