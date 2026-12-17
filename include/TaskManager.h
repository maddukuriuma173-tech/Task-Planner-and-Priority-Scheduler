
#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include "Task.h"
#include "LinkedList.h"
#include "HashTable.h"
#include "MaxHeap.h"
#include "BST.h"
#include "Database.h"

#include <string>

class TaskManager {
private:
    TaskLinkedList taskList;
    HashTable taskHash;
    MaxHeap priorityHeap;
    BST deadlineTree;
    Database database;

    int nextCreationOrder;

public:
    TaskManager();
    ~TaskManager();

    bool initialize(const std::string& databasePath);

    bool addTask(const Task& task);
    bool updateTask(const Task& task);
    bool completeTask(const std::string& taskID);
    bool deleteTask(const std::string& taskID);

    Task* searchTask(const std::string& taskID);

    void displayAllTasks();
    void displayCompletedTasks();
    void displayNextTask();
    void displayTopPriorityTasks(int count);
    void displayOverdueTasks(const std::string& currentDate);

    int getPendingCount();
    int getCompletedCount();

    void closeDatabase();
};

#endif
