
#include <iostream>
#include "MaxHeap.h"

using namespace std;

int main() {

    MaxHeap scheduler;

    cout << "\n====================================";
    cout << "\n       MEMBER 3 - MAX HEAP";
    cout << "\n====================================\n";

    // TASK 1 - CRITICAL
    Task t1;

    t1.taskID = "TSK1001";
    t1.title = "Complete DSA Project";
    t1.description = "Finish project implementation";
    t1.deadline = "2026-12-20";
    t1.category = "Academic";
    t1.priority = Priority::CRITICAL;
    t1.status = TaskStatus::PENDING;
    t1.creationOrder = 1;

    // TASK 2 - HIGH
    Task t2;

    t2.taskID = "TSK1002";
    t2.title = "Submit DBMS Assignment";
    t2.description = "Complete SQL queries";
    t2.deadline = "2026-12-18";
    t2.category = "Academic";
    t2.priority = Priority::HIGH;
    t2.status = TaskStatus::PENDING;
    t2.creationOrder = 2;

    // TASK 3 - MEDIUM
    Task t3;

    t3.taskID = "TSK1003";
    t3.title = "Prepare Python Lab";
    t3.description = "Complete Python programs";
    t3.deadline = "2026-12-22";
    t3.category = "Academic";
    t3.priority = Priority::MEDIUM;
    t3.status = TaskStatus::PENDING;
    t3.creationOrder = 3;

    // TASK 4 - HIGH
    Task t4;

    t4.taskID = "TSK1004";
    t4.title = "Prepare Maths Revision";
    t4.description = "Revise important topics";
    t4.deadline = "2026-12-17";
    t4.category = "Academic";
    t4.priority = Priority::HIGH;
    t4.status = TaskStatus::PENDING;
    t4.creationOrder = 4;

    // STEP 1: INSERT TASKS
    cout << "\n--- INSERT TASKS ---\n";

    scheduler.insertTask(t1);
    scheduler.insertTask(t2);
    scheduler.insertTask(t3);
    scheduler.insertTask(t4);

    // STEP 2: DISPLAY HEAP
    cout << "\n--- DISPLAY MAX HEAP ---\n";

    scheduler.displayHeap();

    // STEP 3: VIEW NEXT TASK
    cout << "\n--- NEXT TASK TO WORK ON ---\n";

    Task nextTask;

    if (scheduler.peekNextTask(nextTask)) {

        cout << "\nNext Task ID : "
             << nextTask.taskID;

        cout << "\nNext Task    : "
             << nextTask.title;

        cout << "\nPriority     : "
             << static_cast<int>(nextTask.priority);

        cout << "\nDeadline     : "
             << nextTask.deadline << endl;
    }

    // STEP 4: DISPLAY TOP PRIORITY TASKS
    cout << "\n--- TOP 3 PRIORITY TASKS ---\n";

    scheduler.displayTopPriorityTasks(3);

    // STEP 5: UPDATE PRIORITY
    cout << "\n--- UPDATE TASK PRIORITY ---\n";

    scheduler.updateTaskPriority(
        "TSK1003",
        Priority::CRITICAL
    );

    // STEP 6: DISPLAY UPDATED HEAP
    cout << "\n--- UPDATED MAX HEAP ---\n";

    scheduler.displayHeap();

    // STEP 7: EXTRACT NEXT TASK
    cout << "\n--- EXTRACT HIGHEST PRIORITY TASK ---\n";

    Task extractedTask;

    if (scheduler.extractNextTask(extractedTask)) {

        cout << "\nExtracted Task ID : "
             << extractedTask.taskID;

        cout << "\nExtracted Task    : "
             << extractedTask.title << endl;
    }

    // STEP 8: FINAL HEAP
    cout << "\n--- FINAL MAX HEAP ---\n";

    scheduler.displayHeap();

    // STEP 9: FINAL COUNT
    cout << "\nFinal Task Count: "
         << scheduler.getSize() << endl;

    cout << "\nIs Heap Empty? : "
         << (scheduler.isEmpty() ? "Yes" : "No") << endl;

    cout << "\n====================================\n";

    return 0;
}
