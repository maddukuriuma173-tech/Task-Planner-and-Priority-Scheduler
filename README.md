
# Task Planner and Priority-Based Scheduler

## Project Description
A C++ console-based Task Planner that helps users create, manage, search, and organize tasks based on priority and deadlines.

## Technologies Used
- C++
- SQLite
- Data Structures and Algorithms
- VS Code

## Data Structures Used
1. Singly Linked List – Manage pending and completed tasks.
2. Hash Table – Search tasks using unique task IDs.
3. Max Heap – Schedule tasks based on priority.
4. Binary Search Tree – Organize tasks by deadlines.
5. SQLite – Store task details permanently.

## Features
- Add new tasks
- Update existing tasks
- Complete and delete tasks
- Search tasks by ID
- Display pending tasks
- View completed task history
- Show next highest-priority task
- Display top-priority tasks
- Identify overdue tasks
- Store tasks using SQLite

## Project Structure
- include/ – Header files
- src/ – Source files
- tests/ – Individual module test files
- database/ – SQLite database

## How to Compile
```bash
g++ -std=c++17 -Iinclude src/main.cpp src/LinkedList.cpp src/HashTable.cpp src/MaxHeap.cpp src/BST.cpp src/Database.cpp src/TaskManager.cpp -o TaskPlanner.exe -lsqlite3
```

## How to Run
```bash
./TaskPlanner.exe
```

## Team Contributions
- Member 1 – Linked List
- Member 2 – Hash Table
- Member 3 – Max Heap
- Member 4 – Binary Search Tree
- Member 5 – SQLite and Integration
