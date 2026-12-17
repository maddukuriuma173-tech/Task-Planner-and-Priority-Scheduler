
#include "HashTable.h"
#include <iostream>

using namespace std;

// Constructor
HashTable::HashTable() {

    totalTasks = 0;

    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = nullptr;
    }
}

// Hash function
int HashTable::hashFunction(string id) const {

    int sum = 0;

    for (char ch : id) {
        sum += static_cast<unsigned char>(ch);
    }

    return sum % TABLE_SIZE;
}

// Destructor
HashTable::~HashTable() {

    for (int i = 0; i < TABLE_SIZE; i++) {

        HashNode* current = table[i];

        while (current != nullptr) {

            HashNode* temp = current;

            current = current->next;

            delete temp;
        }

        table[i] = nullptr;
    }
}

// Insert task
bool HashTable::insertTask(const Task& task) {

    if (searchTask(task.taskID) != nullptr) {

        cout << "\nDuplicate Task ID! Cannot insert.\n";

        return false;
    }

    int index = hashFunction(task.taskID);

    HashNode* newNode = new HashNode(task);

    // Insert at beginning of bucket chain
    newNode->next = table[index];

    table[index] = newNode;

    totalTasks++;

    cout << "\nTask inserted into Hash Table!";
    cout << "\nBucket Index: " << index << endl;

    return true;
}

// Search task
Task* HashTable::searchTask(string id) {

    int index = hashFunction(id);

    HashNode* current = table[index];

    while (current != nullptr) {

        if (current->data.taskID == id) {

            return &(current->data);
        }

        current = current->next;
    }

    return nullptr;
}

// Delete task
bool HashTable::deleteTask(string id) {

    int index = hashFunction(id);

    HashNode* current = table[index];
    HashNode* previous = nullptr;

    while (current != nullptr) {

        if (current->data.taskID == id) {

            if (previous == nullptr) {

                table[index] = current->next;

            }
            else {

                previous->next = current->next;
            }

            delete current;

            totalTasks--;

            cout << "\nTask deleted from Hash Table!\n";

            return true;
        }

        previous = current;

        current = current->next;
    }

    cout << "\nTask ID not found!\n";

    return false;
}

// Update task
bool HashTable::updateTask(const Task& task) {

    Task* existing = searchTask(task.taskID);

    if (existing == nullptr) {

        cout << "\nTask not found for update!\n";

        return false;
    }

    *existing = task;

    cout << "\nHash Table task updated successfully!\n";

    return true;
}

// Display hash table
void HashTable::displayHashTable() const {

    cout << "\n========== HASH TABLE ==========\n";

    for (int i = 0; i < TABLE_SIZE; i++) {

        cout << "\nBucket [" << i << "] : ";

        HashNode* current = table[i];

        if (current == nullptr) {

            cout << "EMPTY";
        }

        while (current != nullptr) {

            cout << "[" << current->data.taskID << "]";

            if (current->next != nullptr) {
                cout << " -> ";
            }

            current = current->next;
        }

        cout << endl;
    }

    cout << "\nTotal Tasks: " << totalTasks << endl;
}

// Get total tasks
int HashTable::getTotalTasks() const {

    return totalTasks;
}
