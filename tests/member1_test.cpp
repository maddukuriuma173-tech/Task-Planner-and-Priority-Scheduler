
#include <iostream>
#include "LinkedList.h"

using namespace std;

int main() {

    TaskLinkedList list;

    cout << "\n====================================";
    cout << "\n   MEMBER 1 - LINKED LIST TEST";
    cout << "\n====================================\n";

    // STEP 1: CREATE FIRST TASK
    Task t1;

    t1.taskID = "TSK1001";
    t1.title = "Complete DSA";
    t1.description = "Finish Linked List";
    t1.deadline = "2026-12-20";
    t1.category = "Academic";
    t1.priority = Priority::CRITICAL;
    t1.status = TaskStatus::PENDING;
    t1.creationOrder = 1;

    // STEP 2: CREATE SECOND TASK
    Task t2;

    t2.taskID = "TSK1002";
    t2.title = "Submit DBMS Assignment";
    t2.description = "Complete SQL queries";
    t2.deadline = "2026-12-22";
    t2.category = "Academic";
    t2.priority = Priority::HIGH;
    t2.status = TaskStatus::PENDING;
    t2.creationOrder = 2;

    // STEP 3: ADD TASKS
    cout << "\n--- ADD TASKS ---\n";

    list.addTask(t1);
    list.addTask(t2);

    // STEP 4: DISPLAY PENDING TASKS
    cout << "\n--- DISPLAY PENDING TASKS ---\n";

    list.displayPendingTasks();

    // STEP 5: SEARCH TASK
    cout << "\n--- SEARCH TASK ---\n";

    list.searchTask("TSK1001");

    // STEP 6: COMPLETE FIRST TASK
    cout << "\n--- COMPLETE TASK ---\n";

    list.completeTask("TSK1001");

    // STEP 7: DISPLAY COMPLETED HISTORY
    cout << "\n--- COMPLETED HISTORY ---\n";

    list.displayCompletedTasks();

    // STEP 8: UPDATE SECOND TASK
    cout << "\n--- UPDATE TASK ---\n";

    list.updateTask(
        "TSK1002",
        "Updated DBMS Assignment",
        "Complete SQL joins",
        "2026-12-23",
        "Academic",
        Priority::HIGH
    );

    // Display updated task
    list.displayPendingTasks();

    // STEP 9: DELETE SECOND TASK
    cout << "\n--- DELETE TASK ---\n";

    list.deleteTask("TSK1002");

    // STEP 10: DISPLAY FINAL PENDING TASKS
    cout << "\n--- FINAL PENDING TASKS ---\n";

    list.displayPendingTasks();

    // STEP 11: DISPLAY FINAL COUNTS
    cout << "\n====================================";
    cout << "\n         FINAL TASK SUMMARY";
    cout << "\n====================================";

    cout << "\nPending Count   : "
         << list.getPendingCount();

    cout << "\nCompleted Count : "
         << list.getCompletedCount();

    cout << "\n====================================\n";

    return 0;
}
