
#ifndef MAXHEAP_H
#define MAXHEAP_H

#include <iostream>
#include <vector>
#include <string>
#include "Task.h"

class MaxHeap {

private:

    std::vector<Task> heap;

    bool hasHigherPriority(
        const Task& a,
        const Task& b
    ) const;

    void heapifyUp(int index);

    void heapifyDown(int index);

    int findTaskIndex(std::string id) const;

public:

    MaxHeap();

    bool insertTask(const Task& task);

    bool peekNextTask(Task& result) const;

    bool extractNextTask(Task& result);

    bool updateTaskPriority(
        std::string id,
        Priority newPriority
    );

    void displayHeap() const;

    void displayTopPriorityTasks(int count) const;

    int getSize() const;

    bool isEmpty() const;
};

#endif
