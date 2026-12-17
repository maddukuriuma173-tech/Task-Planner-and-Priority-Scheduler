
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Task.h"

class HashTable {

private:

    // Number of buckets
    static const int TABLE_SIZE = 10;

    // Node for separate chaining
    struct HashNode {

        Task data;
        HashNode* next;

        HashNode(const Task& task) {
            data = task;
            next = nullptr;
        }
    };

    // Array of linked-list heads
    HashNode* table[TABLE_SIZE];

    int totalTasks;

    // Hash function
    int hashFunction(string id) const;

public:

    // Constructor
    HashTable();

    // Destructor
    ~HashTable();

    // Insert task
    bool insertTask(const Task& task);

    // Search task by ID
    Task* searchTask(string id);

    // Delete task
    bool deleteTask(string id);

    // Update task
    bool updateTask(const Task& task);

    // Display hash table
    void displayHashTable() const;

    // Get number of stored tasks
    int getTotalTasks() const;

};

#endif
