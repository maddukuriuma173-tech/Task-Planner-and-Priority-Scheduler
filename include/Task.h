
#ifndef TASK_H
#define TASK_H

#include <iostream>
#include <string>

using namespace std;

// Priority levels
enum class Priority {
    LOW = 1,
    MEDIUM = 2,
    HIGH = 3,
    CRITICAL = 4
};

// Task status
enum class TaskStatus {
    PENDING,
    COMPLETED
};

// Task structure
struct Task {

    string taskID;
    string title;
    string description;
    string deadline;
    string category;

    Priority priority;
    TaskStatus status;

    int creationOrder;

    Task() {
        priority = Priority::MEDIUM;
        status = TaskStatus::PENDING;
        creationOrder = 0;
    }
};

#endif
