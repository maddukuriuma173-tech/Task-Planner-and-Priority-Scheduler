
#include "TaskManager.h"
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

TaskManager::TaskManager() {
    nextCreationOrder = 1;
}

TaskManager::~TaskManager() {
    closeDatabase();
}

bool TaskManager::initialize(const string& databasePath) {

    if (!database.connect(databasePath)) {
        cout << "Database connection failed.\n";
        return false;
    }

    if (!database.createTable()) {
        cout << "Table creation failed.\n";
        return false;
    }

    vector<Task> tasks;

    if (!database.getAllTasks(tasks)) {
        cout << "Unable to load tasks.\n";
        return false;
    }

    // Load tasks in creation order
    sort(tasks.begin(), tasks.end(),
        [](const Task& a, const Task& b) {
            return a.creationOrder < b.creationOrder;
        });

    for (const Task& task : tasks) {

        taskList.addTask(task);

        taskHash.insertTask(task);

        if (task.status == TaskStatus::PENDING) {
            priorityHeap.insertTask(task);
            deadlineTree.insertTask(task);
        }
        else {
            taskList.completeTask(task.taskID);
        }

        if (task.creationOrder >= nextCreationOrder) {
            nextCreationOrder = task.creationOrder + 1;
        }
    }

    cout << "\nAll saved tasks loaded successfully!\n";

    return true;
}

bool TaskManager::addTask(const Task& inputTask) {

    Task task = inputTask;

    if (task.taskID.empty() || task.title.empty()) {
        cout << "Task ID and title are required.\n";
        return false;
    }

    if (database.taskExists(task.taskID)) {
        cout << "Task ID already exists.\n";
        return false;
    }

    task.status = TaskStatus::PENDING;
    task.creationOrder = nextCreationOrder;

    if (!database.insertTask(task)) {
        cout << "Database insertion failed: "
             << database.getLastError() << endl;
        return false;
    }

    taskList.addTask(task);
    taskHash.insertTask(task);
    priorityHeap.insertTask(task);
    deadlineTree.insertTask(task);

    nextCreationOrder++;

    cout << "\nTask saved successfully!\n";

    return true;
}

bool TaskManager::updateTask(const Task& task) {

    Task* existing = taskHash.searchTask(task.taskID);

    if (existing == nullptr ||
        existing->status != TaskStatus::PENDING) {
        cout << "Pending task not found.\n";
        return false;
    }

    Task updated = task;
    updated.status = TaskStatus::PENDING;
    updated.creationOrder = existing->creationOrder;

    if (!database.updateTask(updated)) {
        cout << "Database update failed: "
             << database.getLastError() << endl;
        return false;
    }

    // Update linked list
    taskList.updateTask(
        updated.taskID,
        updated.title,
        updated.description,
        updated.deadline,
        updated.category,
        updated.priority
    );

    // Update hash table
    taskHash.updateTask(updated);

    // Remove old deadline entry and insert updated task
    deadlineTree.deleteTask(updated.taskID);
    deadlineTree.insertTask(updated);

    // Rebuild heap to reflect changed priority and deadline
    vector<Task> remaining;
    Task current;

    while (priorityHeap.extractNextTask(current)) {
        if (current.taskID != updated.taskID) {
            remaining.push_back(current);
        }
    }

    priorityHeap = MaxHeap();

    for (const Task& item : remaining) {
        priorityHeap.insertTask(item);
    }

    priorityHeap.insertTask(updated);

    cout << "Task updated in all structures.\n";

    return true;
}

bool TaskManager::completeTask(const string& taskID) {

    Task* found = taskHash.searchTask(taskID);

    if (found == nullptr ||
        found->status != TaskStatus::PENDING) {
        cout << "Pending task not found.\n";
        return false;
    }

    Task completed = *found;
    completed.status = TaskStatus::COMPLETED;

    if (!database.updateTask(completed)) {
        cout << "Database update failed: "
             << database.getLastError() << endl;
        return false;
    }

    taskList.completeTask(taskID);
    taskHash.updateTask(completed);
    deadlineTree.deleteTask(taskID);

    // Remove the completed task from the heap
    vector<Task> remaining;
    Task current;

    while (priorityHeap.extractNextTask(current)) {
        if (current.taskID != taskID) {
            remaining.push_back(current);
        }
    }

    priorityHeap = MaxHeap();

    for (const Task& item : remaining) {
        priorityHeap.insertTask(item);
    }

    cout << "Task completed and saved.\n";

    return true;
}

bool TaskManager::deleteTask(const string& taskID) {

    Task* found = taskHash.searchTask(taskID);

    if (found == nullptr ||
        found->status != TaskStatus::PENDING) {
        cout << "Pending task not found.\n";
        return false;
    }

    if (!database.deleteTask(taskID)) {
        cout << "Database deletion failed: "
             << database.getLastError() << endl;
        return false;
    }

    taskList.deleteTask(taskID);
    taskHash.deleteTask(taskID);
    deadlineTree.deleteTask(taskID);

    // Rebuild heap without the deleted task
    vector<Task> remaining;
    Task current;

    while (priorityHeap.extractNextTask(current)) {
        if (current.taskID != taskID) {
            remaining.push_back(current);
        }
    }

    priorityHeap = MaxHeap();

    for (const Task& item : remaining) {
        priorityHeap.insertTask(item);
    }

    cout << "Task deleted successfully.\n";

    return true;
}

Task* TaskManager::searchTask(const string& taskID) {
    return taskHash.searchTask(taskID);
}

void TaskManager::displayAllTasks() {
    taskList.displayPendingTasks();
}

void TaskManager::displayCompletedTasks() {
    taskList.displayCompletedTasks();
}

void TaskManager::displayNextTask() {

    Task next;

    if (priorityHeap.peekNextTask(next)) {

        cout << "\n========== NEXT TASK ==========\n";
        cout << "ID       : " << next.taskID << endl;
        cout << "Title    : " << next.title << endl;
        cout << "Deadline : " << next.deadline << endl;
        cout << "Priority : "
             << static_cast<int>(next.priority) << endl;
    }
}

void TaskManager::displayTopPriorityTasks(int count) {
    priorityHeap.displayTopPriorityTasks(count);
}

void TaskManager::displayOverdueTasks(const string& currentDate) {
    deadlineTree.displayOverdueTasks(currentDate);
}

int TaskManager::getPendingCount() {
    return taskList.getPendingCount();
}

int TaskManager::getCompletedCount() {
    return taskList.getCompletedCount();
}

void TaskManager::closeDatabase() {
    database.close();
}
