
#include <iostream>
#include <string>
#include <limits>
#include "TaskManager.h"

using namespace std;

// Display application menu
void displayMenu() {
    cout << "\n========================================\n";
    cout << "     TASK PLANNER AND PRIORITY SCHEDULER\n";
    cout << "========================================\n";

    cout << "1.  Add Task\n";
    cout << "2.  Display Pending Tasks\n";
    cout << "3.  Search Task\n";
    cout << "4.  Update Task\n";
    cout << "5.  Complete Task\n";
    cout << "6.  Delete Task\n";
    cout << "7.  Display Next Priority Task\n";
    cout << "8.  Display Top Priority Tasks\n";
    cout << "9.  Display Overdue Tasks\n";
    cout << "10. Display Completed History\n";
    cout << "11. Exit\n";

    cout << "========================================\n";
    cout << "Enter your choice: ";
}

// Read task priority
Priority getPriority() {
    int choice;

    cout << "\nSelect Priority:\n";
    cout << "1. LOW\n";
    cout << "2. MEDIUM\n";
    cout << "3. HIGH\n";
    cout << "4. CRITICAL\n";
    cout << "Enter priority: ";

    cin >> choice;

    while (cin.fail() || choice < 1 || choice > 4) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid priority. Enter 1 to 4: ";
        cin >> choice;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return static_cast<Priority>(choice);
}

// Read task details
Task readTaskDetails() {
    Task task;

    cout << "Enter Task ID: ";
    getline(cin, task.taskID);

    cout << "Enter Title: ";
    getline(cin, task.title);

    cout << "Enter Description: ";
    getline(cin, task.description);

    cout << "Enter Deadline (YYYY-MM-DD): ";
    getline(cin, task.deadline);

    cout << "Enter Category: ";
    getline(cin, task.category);

    task.priority = getPriority();
    task.status = TaskStatus::PENDING;

    return task;
}

int main() {

    TaskManager manager;

    cout << "\n========================================\n";
    cout << "     TASK PLANNER AND PRIORITY SCHEDULER\n";
    cout << "========================================\n";

    // Initialize SQLite database
    if (!manager.initialize("database/taskplanner.db")) {
        cout << "\nApplication initialization failed.\n";
        return 1;
    }

    cout << "\nApplication initialized successfully!\n";

    int choice;

    do {
        displayMenu();

        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\nInvalid input. Please enter a number.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {

            case 1: {
                cout << "\n========== ADD NEW TASK ==========\n";

                Task task = readTaskDetails();

                if (manager.addTask(task)) {
                    cout << "\nTask added successfully!\n";
                }

                break;
            }

            case 2: {
                cout << "\n========== PENDING TASKS ==========\n";

                manager.displayAllTasks();

                cout << "\nPending Count: "
                     << manager.getPendingCount() << endl;

                break;
            }

            case 3: {
                string id;

                cout << "\nEnter Task ID to search: ";
                getline(cin, id);

                Task* found = manager.searchTask(id);

                if (found != nullptr) {
                    cout << "\nTask Found!\n";
                    cout << "ID          : " << found->taskID << endl;
                    cout << "Title       : " << found->title << endl;
                    cout << "Description : " << found->description << endl;
                    cout << "Deadline    : " << found->deadline << endl;
                    cout << "Category    : " << found->category << endl;
                    cout << "Priority    : "
                         << static_cast<int>(found->priority) << endl;
                    cout << "Status      : "
                         << (found->status == TaskStatus::PENDING
                             ? "Pending" : "Completed") << endl;
                }
                else {
                    cout << "\nTask not found.\n";
                }

                break;
            }

            case 4: {
                cout << "\n========== UPDATE TASK ==========\n";

                string id;

                cout << "Enter Task ID to update: ";
                getline(cin, id);

                Task* existing = manager.searchTask(id);

                if (existing == nullptr ||
                    existing->status != TaskStatus::PENDING) {
                    cout << "Pending task not found.\n";
                    break;
                }

                Task updated = *existing;

                cout << "Enter New Title: ";
                getline(cin, updated.title);

                cout << "Enter New Description: ";
                getline(cin, updated.description);

                cout << "Enter New Deadline (YYYY-MM-DD): ";
                getline(cin, updated.deadline);

                cout << "Enter New Category: ";
                getline(cin, updated.category);

                updated.priority = getPriority();

                if (manager.updateTask(updated)) {
                    cout << "Task updated successfully!\n";
                }

                break;
            }

            case 5: {
                string id;

                cout << "\nEnter Task ID to complete: ";
                getline(cin, id);

                manager.completeTask(id);

                break;
            }

            case 6: {
                string id;

                cout << "\nEnter Task ID to delete: ";
                getline(cin, id);

                manager.deleteTask(id);

                break;
            }

            case 7: {
                cout << "\n========== NEXT PRIORITY TASK ==========\n";

                manager.displayNextTask();

                break;
            }

            case 8: {
                int count;

                cout << "\nEnter number of top tasks to display: ";
                cin >> count;

                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(
                        numeric_limits<streamsize>::max(), '\n'
                    );
                    cout << "Invalid number.\n";
                    break;
                }

                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n'
                );

                manager.displayTopPriorityTasks(count);

                break;
            }

            case 9: {
                string currentDate;

                cout << "\nEnter Current Date (YYYY-MM-DD): ";
                getline(cin, currentDate);

                manager.displayOverdueTasks(currentDate);

                break;
            }

            case 10: {
                cout << "\n========== COMPLETED TASK HISTORY ==========\n";

                manager.displayCompletedTasks();

                cout << "\nCompleted Count: "
                     << manager.getCompletedCount() << endl;

                break;
            }

            case 11: {
                cout << "\nSaving and closing application...\n";

                manager.closeDatabase();

                cout << "Thank you for using Task Planner!\n";

                break;
            }

            default:
                cout << "\nInvalid choice. Please select 1 to 11.\n";
        }

    } while (choice != 11);

    return 0;
}
