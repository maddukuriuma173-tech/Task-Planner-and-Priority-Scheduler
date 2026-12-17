
#include "MaxHeap.h"
#include <iostream>
#include <algorithm>

using namespace std;

// Constructor
MaxHeap::MaxHeap() {
    heap.clear();
}

// Compare scheduling priority
bool MaxHeap::hasHigherPriority(
    const Task& a,
    const Task& b
) const {

    // Higher priority value wins
    if (a.priority != b.priority) {
        return static_cast<int>(a.priority) >
               static_cast<int>(b.priority);
    }

    // Earlier deadline wins
    if (a.deadline != b.deadline) {
        return a.deadline < b.deadline;
    }

    // Older task wins if deadlines are equal
    return a.creationOrder < b.creationOrder;
}

// Find task index
int MaxHeap::findTaskIndex(string id) const {

    for (int i = 0; i < static_cast<int>(heap.size()); i++) {

        if (heap[i].taskID == id) {
            return i;
        }
    }

    return -1;
}

// Heapify upwards
void MaxHeap::heapifyUp(int index) {

    while (index > 0) {

        int parent = (index - 1) / 2;

        if (hasHigherPriority(heap[index], heap[parent])) {

            swap(heap[index], heap[parent]);

            index = parent;
        }
        else {
            break;
        }
    }
}

// Heapify downwards
void MaxHeap::heapifyDown(int index) {

    int size = static_cast<int>(heap.size());

    while (true) {

        int left = 2 * index + 1;
        int right = 2 * index + 2;

        int highest = index;

        // Check left child
        if (left < size &&
            hasHigherPriority(heap[left], heap[highest])) {

            highest = left;
        }

        // Check right child
        if (right < size &&
            hasHigherPriority(heap[right], heap[highest])) {

            highest = right;
        }

        // Stop if parent is already highest
        if (highest == index) {
            break;
        }

        swap(heap[index], heap[highest]);

        index = highest;
    }
}

// Insert task
bool MaxHeap::insertTask(const Task& task) {

    if (task.status != TaskStatus::PENDING) {
        cout << "\nOnly pending tasks can enter the heap.\n";
        return false;
    }

    if (findTaskIndex(task.taskID) != -1) {
        cout << "\nDuplicate Task ID! Cannot insert.\n";
        return false;
    }

    heap.push_back(task);

    heapifyUp(static_cast<int>(heap.size()) - 1);

    cout << "\nTask inserted into Max Heap!";
    cout << "\nTask ID: " << task.taskID << endl;

    return true;
}

// View next task
bool MaxHeap::peekNextTask(Task& result) const {

    if (heap.empty()) {

        cout << "\nNo pending tasks available.\n";

        return false;
    }

    result = heap[0];

    return true;
}

// Extract highest-priority task
bool MaxHeap::extractNextTask(Task& result) {

    if (heap.empty()) {

        cout << "\nHeap is empty!\n";

        return false;
    }

    result = heap[0];

    if (heap.size() == 1) {

        heap.pop_back();

    }
    else {

        heap[0] = heap.back();

        heap.pop_back();

        heapifyDown(0);
    }

    cout << "\nHighest-priority task extracted!\n";

    return true;
}

// Update task priority
bool MaxHeap::updateTaskPriority(
    string id,
    Priority newPriority
) {

    int index = findTaskIndex(id);

    if (index == -1) {

        cout << "\nTask not found in Max Heap.\n";

        return false;
    }

    heap[index].priority = newPriority;

    // Restore heap property
    heapifyUp(index);
    heapifyDown(index);

    cout << "\nTask priority updated successfully!\n";

    return true;
}

// Display complete heap
void MaxHeap::displayHeap() const {

    if (heap.empty()) {

        cout << "\nHeap is empty.\n";

        return;
    }

    cout << "\n========== MAX HEAP ==========\n";

    for (int i = 0; i < static_cast<int>(heap.size()); i++) {

        cout << "\nTask ID    : " << heap[i].taskID;
        cout << "\nTitle      : " << heap[i].title;

        cout << "\nPriority   : "
             << static_cast<int>(heap[i].priority);

        cout << "\nDeadline   : " << heap[i].deadline;

        cout << "\nCreation No: " << heap[i].creationOrder;

        cout << "\n------------------------------\n";
    }
}

// Display top-priority tasks
void MaxHeap::displayTopPriorityTasks(int count) const {

    if (count <= 0) {
        cout << "\nEnter a positive number of tasks.\n";
        return;
    }

    if (heap.empty()) {
        cout << "\nNo pending tasks available.\n";
        return;
    }

    // Work on a copy so the original heap remains unchanged
    MaxHeap temp = *this;

    cout << "\n======= TOP PRIORITY TASKS =======\n";

    Task result;

    int displayed = 0;

    while (displayed < count &&
           temp.extractNextTask(result)) {

        cout << "\nRank       : " << displayed + 1;
        cout << "\nTask ID    : " << result.taskID;
        cout << "\nTitle      : " << result.title;

        cout << "\nPriority   : "
             << static_cast<int>(result.priority);

        cout << "\nDeadline   : " << result.deadline;

        cout << "\n---------------------------------\n";

        displayed++;
    }
}

// Get heap size
int MaxHeap::getSize() const {
    return static_cast<int>(heap.size());
}

// Check if empty
bool MaxHeap::isEmpty() const {
    return heap.empty();
}
