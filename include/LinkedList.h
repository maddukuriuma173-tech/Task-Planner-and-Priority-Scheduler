
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Task.h"

class TaskLinkedList {

private:

    // Node structure
    struct Node {
        Task data;
        Node* next;

        Node(const Task& task) {
            data = task;
            next = nullptr;
        }
    };

    // Two linked lists
    Node* pendingHead;
    Node* completedHead;

    int taskCount;
    int completedCount;

public:

    // Constructor
    TaskLinkedList();

    // Destructor
    ~TaskLinkedList();

    // Add a new task
    bool addTask(const Task& task);

    // Display pending tasks
    void displayPendingTasks() const;

    // Display completed history
    void displayCompletedTasks() const;

    // Update task details
    bool updateTask(
        string id,
        string title,
        string description,
        string deadline,
        string category,
        Priority priority
    );

    // Complete a task
    bool completeTask(string id);

    // Delete a pending task
    bool deleteTask(string id);

    // Find task by ID (linear search for now)
    bool searchTask(string id) const;

    // Get counts
    int getPendingCount() const;
    int getCompletedCount() const;

};

#endif
