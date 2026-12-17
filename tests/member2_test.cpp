
#include <iostream>
#include "HashTable.h"

using namespace std;

int main() {

    HashTable hashTable;

    cout << "\n====================================";
    cout << "\n       MEMBER 2 - HASH TABLE";
    cout << "\n====================================\n";

    // TASK 1
    Task t1;

    t1.taskID = "TSK1001";
    t1.title = "Complete DSA";
    t1.description = "Study Hashing";
    t1.deadline = "2026-12-20";
    t1.category = "Academic";
    t1.priority = Priority::CRITICAL;
    t1.status = TaskStatus::PENDING;
    t1.creationOrder = 1;

    // TASK 2 - Collision with TSK1001
    Task t2;

    t2.taskID = "TSK1010";
    t2.title = "Submit DBMS Assignment";
    t2.description = "Complete SQL queries";
    t2.deadline = "2026-12-22";
    t2.category = "Academic";
    t2.priority = Priority::HIGH;
    t2.status = TaskStatus::PENDING;
    t2.creationOrder = 2;

    // TASK 3
    Task t3;

    t3.taskID = "TSK1002";
    t3.title = "Prepare Python Lab";
    t3.description = "Complete Python programs";
    t3.deadline = "2026-12-23";
    t3.category = "Academic";
    t3.priority = Priority::MEDIUM;
    t3.status = TaskStatus::PENDING;
    t3.creationOrder = 3;

    // STEP 1: INSERT TASKS
    cout << "\n--- INSERT TASKS ---\n";

    hashTable.insertTask(t1);
    hashTable.insertTask(t2);
    hashTable.insertTask(t3);

    // STEP 2: DISPLAY HASH TABLE
    cout << "\n--- DISPLAY HASH TABLE ---\n";

    hashTable.displayHashTable();

    // STEP 3: SEARCH TASK
    cout << "\n--- SEARCH TASK ---\n";

    Task* found = hashTable.searchTask("TSK1001");

    if (found != nullptr) {

        cout << "\nTask Found Successfully!";
        cout << "\nTask ID : " << found->taskID;
        cout << "\nTitle   : " << found->title << endl;

    }
    else {

        cout << "\nTask Not Found!\n";
    }

    // STEP 4: DUPLICATE ID TEST
    cout << "\n--- DUPLICATE ID TEST ---\n";

    hashTable.insertTask(t1);

    // STEP 5: UPDATE TASK
    cout << "\n--- UPDATE TASK ---\n";

    t2.title = "Updated DBMS Assignment";
    t2.description = "Complete SQL joins";

    hashTable.updateTask(t2);

    // STEP 6: DELETE TASK
    cout << "\n--- DELETE TASK ---\n";

    hashTable.deleteTask("TSK1010");

    // STEP 7: DISPLAY FINAL HASH TABLE
    cout << "\n--- FINAL HASH TABLE ---\n";

    hashTable.displayHashTable();

    // STEP 8: FINAL COUNT
    cout << "\nFinal Task Count: "
         << hashTable.getTotalTasks() << endl;

    cout << "\n====================================\n";

    return 0;
}
