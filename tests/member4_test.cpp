
#include <iostream>
#include "BST.h"

using namespace std;

int main() {

    BST deadlineTree;

    Task t1;
    t1.taskID = "TSK1001";
    t1.title = "Complete DSA";
    t1.deadline = "2026-12-20";
    t1.category = "Study";
    t1.priority = Priority::CRITICAL;
    t1.status = TaskStatus::PENDING;
    t1.creationOrder = 1;

    Task t2;
    t2.taskID = "TSK1002";
    t2.title = "Submit DBMS Assignment";
    t2.deadline = "2026-12-18";
    t2.category = "College";
    t2.priority = Priority::HIGH;
    t2.status = TaskStatus::PENDING;
    t2.creationOrder = 2;

    Task t3;
    t3.taskID = "TSK1003";
    t3.title = "Prepare Python Lab";
    t3.deadline = "2026-12-25";
    t3.category = "Study";
    t3.priority = Priority::MEDIUM;
    t3.status = TaskStatus::PENDING;
    t3.creationOrder = 3;

    Task t4;
    t4.taskID = "TSK1004";
    t4.title = "Maths Revision";
    t4.deadline = "2026-12-17";
    t4.category = "Study";
    t4.priority = Priority::HIGH;
    t4.status = TaskStatus::PENDING;
    t4.creationOrder = 4;

    Task t5;
    t5.taskID = "TSK1005";
    t5.title = "Complete Web Assignment";
    t5.deadline = "2026-12-15";
    t5.category = "College";
    t5.priority = Priority::HIGH;
    t5.status = TaskStatus::PENDING;
    t5.creationOrder = 5;

    cout << "\n===== MEMBER 4: BST TESTING =====\n";

    cout << "\n1. INSERTING TASKS\n";

    cout << (deadlineTree.insertTask(t1) ? "Inserted TSK1001\n" : "Failed\n");
    cout << (deadlineTree.insertTask(t2) ? "Inserted TSK1002\n" : "Failed\n");
    cout << (deadlineTree.insertTask(t3) ? "Inserted TSK1003\n" : "Failed\n");
    cout << (deadlineTree.insertTask(t4) ? "Inserted TSK1004\n" : "Failed\n");
    cout << (deadlineTree.insertTask(t5) ? "Inserted TSK1005\n" : "Failed\n");

    cout << "\n2. DISPLAYING TASKS IN DEADLINE ORDER\n";
    deadlineTree.inorderTraversal();

    cout << "\n3. PREORDER TRAVERSAL\n";
    deadlineTree.preorderTraversal();

    cout << "\n4. POSTORDER TRAVERSAL\n";
    deadlineTree.postorderTraversal();

    cout << "\n5. SEARCHING FOR TSK1002\n";

    Task* found = deadlineTree.searchTask("TSK1002");

    if (found != nullptr) {
        cout << "Task found: " << found->title << endl;
    } else {
        cout << "Task not found.\n";
    }

    cout << "\n6. TESTING DUPLICATE INSERTION\n";

    if (!deadlineTree.insertTask(t1)) {
        cout << "Duplicate task rejected successfully.\n";
    }

    cout << "\n7. VALIDATING BST\n";

    if (deadlineTree.validateBST()) {
        cout << "BST is valid.\n";
    } else {
        cout << "BST is invalid.\n";
    }

    cout << "\n8. DISPLAYING OVERDUE TASKS\n";
    deadlineTree.displayOverdueTasks("2026-12-17");

    cout << "\n9. DELETING TSK1002\n";

    if (deadlineTree.deleteTask("TSK1002")) {
        cout << "Task deleted successfully.\n";
    } else {
        cout << "Task not found.\n";
    }

    cout << "\n10. TASKS AFTER DELETION\n";
    deadlineTree.inorderTraversal();

    cout << "\n11. FINAL BST VALIDATION\n";

    cout << (deadlineTree.validateBST()
        ? "BST is valid.\n"
        : "BST is invalid.\n");

    cout << "\nTotal tasks: "
         << deadlineTree.getTotalTasks() << endl;

    cout << "\n===== MEMBER 4 TEST COMPLETED =====\n";

    return 0;
}
