
#include "LinkedList.h"
#include <iostream>

using namespace std;

// Constructor
TaskLinkedList::TaskLinkedList() {
    pendingHead = nullptr;
    completedHead = nullptr;

    taskCount = 0;
    completedCount = 0;
}

// Destructor
TaskLinkedList::~TaskLinkedList() {

    Node* current;

    // Delete pending nodes
    while (pendingHead != nullptr) {
        current = pendingHead;
        pendingHead = pendingHead->next;
        delete current;
    }

    // Delete completed nodes
    while (completedHead != nullptr) {
        current = completedHead;
        completedHead = completedHead->next;
        delete current;
    }
}

// Add task at the end
bool TaskLinkedList::addTask(const Task& task) {

    Node* newNode = new Node(task);

    // Empty list
    if (pendingHead == nullptr) {
        pendingHead = newNode;
    }
    else {

        Node* temp = pendingHead;

        while (temp->next != nullptr) {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    taskCount++;

    cout << "\nTask added successfully!\n";

    return true;
}

// Display pending tasks
void TaskLinkedList::displayPendingTasks() const {

    if (pendingHead == nullptr) {
        cout << "\nNo pending tasks available.\n";
        return;
    }

    Node* temp = pendingHead;

    cout << "\n========== PENDING TASKS ==========\n";

    while (temp != nullptr) {

        cout << "\nTask ID    : " << temp->data.taskID;
        cout << "\nTitle      : " << temp->data.title;
        cout << "\nDeadline   : " << temp->data.deadline;
        cout << "\nCategory   : " << temp->data.category;
        cout << "\nCreation No: " << temp->data.creationOrder;
        cout << "\nPriority   : "
             << static_cast<int>(temp->data.priority);

        cout << "\n-----------------------------------\n";

        temp = temp->next;
    }
}

// Display completed tasks
void TaskLinkedList::displayCompletedTasks() const {

    if (completedHead == nullptr) {
        cout << "\nNo completed tasks available.\n";
        return;
    }

    Node* temp = completedHead;

    cout << "\n========== COMPLETED HISTORY ==========\n";

    while (temp != nullptr) {

        cout << "\nTask ID : " << temp->data.taskID;
        cout << "\nTitle   : " << temp->data.title;
        cout << "\nDeadline: " << temp->data.deadline;

        cout << "\n---------------------------------------\n";

        temp = temp->next;
    }
}

// Search task by ID
bool TaskLinkedList::searchTask(string id) const {

    Node* temp = pendingHead;

    while (temp != nullptr) {

        if (temp->data.taskID == id) {

            cout << "\nTask Found!\n";
            cout << "ID    : " << temp->data.taskID << endl;
            cout << "Title : " << temp->data.title << endl;

            return true;
        }

        temp = temp->next;
    }

    cout << "\nTask not found in pending list.\n";

    return false;
}

// Update task
bool TaskLinkedList::updateTask(
    string id,
    string title,
    string description,
    string deadline,
    string category,
    Priority priority
) {

    Node* temp = pendingHead;

    while (temp != nullptr) {

        if (temp->data.taskID == id) {

            temp->data.title = title;
            temp->data.description = description;
            temp->data.deadline = deadline;
            temp->data.category = category;
            temp->data.priority = priority;

            cout << "\nTask updated successfully!\n";

            return true;
        }

        temp = temp->next;
    }

    cout << "\nTask not found.\n";

    return false;
}

// Complete task and move it to history
bool TaskLinkedList::completeTask(string id) {

    Node* temp = pendingHead;
    Node* previous = nullptr;

    while (temp != nullptr) {

        if (temp->data.taskID == id) {

            // Remove from pending list
            if (previous == nullptr) {
                pendingHead = temp->next;
            }
            else {
                previous->next = temp->next;
            }

            // Mark completed
            temp->data.status = TaskStatus::COMPLETED;

            // Move same node to completed history
            temp->next = nullptr;

            if (completedHead == nullptr) {
                completedHead = temp;
            }
            else {

                Node* last = completedHead;

                while (last->next != nullptr) {
                    last = last->next;
                }

                last->next = temp;
            }

            taskCount--;
            completedCount++;

            cout << "\nTask completed successfully!\n";

            return true;
        }

        previous = temp;
        temp = temp->next;
    }

    cout << "\nTask not found.\n";

    return false;
}

// Delete pending task
bool TaskLinkedList::deleteTask(string id) {

    Node* temp = pendingHead;
    Node* previous = nullptr;

    while (temp != nullptr) {

        if (temp->data.taskID == id) {

            if (previous == nullptr) {
                pendingHead = temp->next;
            }
            else {
                previous->next = temp->next;
            }

            delete temp;

            taskCount--;

            cout << "\nTask deleted successfully!\n";

            return true;
        }

        previous = temp;
        temp = temp->next;
    }

    cout << "\nTask not found.\n";

    return false;
}

// Get pending count
int TaskLinkedList::getPendingCount() const {
    return taskCount;
}

// Get completed count
int TaskLinkedList::getCompletedCount() const {
    return completedCount;
}
