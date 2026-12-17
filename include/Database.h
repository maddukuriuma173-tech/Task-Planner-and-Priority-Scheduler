
#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <vector>
#include "Task.h"

struct sqlite3;

class Database {
private:
    sqlite3* db;

public:
    // Constructor and destructor
    Database();
    ~Database();

    // Connect to SQLite database
    bool connect(const std::string& dbPath);

    // Close database connection
    void close();

    // Create Tasks table
    bool createTable();

    // Insert a new task
    bool insertTask(const Task& task);

    // Update an existing task
    bool updateTask(const Task& task);

    // Delete a task using its ID
    bool deleteTask(const std::string& taskID);

    // Retrieve all tasks
    bool getAllTasks(std::vector<Task>& tasks);

    // Check whether a task exists
    bool taskExists(const std::string& taskID);

    // Display database error
    std::string getLastError() const;
};

#endif
