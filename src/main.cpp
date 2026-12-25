
#include <iostream>
#include <string>
#include <limits>
#include <cctype>
#include "TaskManager.h"

using namespace std;

// Check whether a string contains only digits
bool isInteger(const string& value) {
    if (value.empty()) return false;

    for (char ch : value) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

// Check whether title contains only alphabets and spaces
bool isValidTitle(const string& value) {
    if (value.empty()) return false;

    bool hasLetter = false;

    for (char ch : value) {
        unsigned char c = static_cast<unsigned char>(ch);

        if (isalpha(c)) {
            hasLetter = true;
        }
        else if (!isdigit(c) &&
                 ch != ' ' &&
                 ch != '+' &&
                 ch != '&' &&
                 ch != '-' &&
                 ch != '_' &&
                 ch != '.') {
            return false;
        }
    }

    return hasLetter;
}

// Check whether date is a valid YYYY-MM-DD date
bool isValidDate(const string& date) {
    if (date.size() != 10 ||
        date[4] != '-' || date[7] != '-') {
        return false;
    }

    string yearText = date.substr(0, 4);
    string monthText = date.substr(5, 2);
    string dayText = date.substr(8, 2);

    if (!isInteger(yearText) ||
        !isInteger(monthText) ||
        !isInteger(dayText)) {
        return false;
    }

    int year = stoi(yearText);
    int month = stoi(monthText);
    int day = stoi(dayText);

    if (year < 1 || month < 1 || month > 12) {
        return false;
    }

    int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    bool leapYear =
        (year % 400 == 0) ||
        (year % 4 == 0 && year % 100 != 0);

    if (leapYear) {
        daysInMonth[1] = 29;
    }

    return day >= 1 && day <= daysInMonth[month - 1];
}

// Read a non-empty string
string readNonEmpty(const string& prompt) {
    string value;

    while (true) {
        cout << prompt;
        getline(cin, value);

        if (!value.empty() &&
            value.find_first_not_of(" \t") != string::npos) {
            return value;
        }

        cout << "Input cannot be empty. Please try again.\n";
    }
}

// Read integer-only Task ID
string readTaskID(const string& prompt) {
    string id;

    while (true) {
        cout << prompt;
        getline(cin, id);

        if (isInteger(id)) {
            return id;
        }

        cout << "Invalid Task ID! Enter digits only.\n";
    }
}

// Read alphabet-only task title
string readTitle(const string& prompt) {
    string title;

    while (true) {
        cout << prompt;
        getline(cin, title);

        if (isValidTitle(title)) {
            return title;
        }

        cout << "Invalid title! Use letters, numbers, spaces and valid symbols.\n";
    }
}

// Read a valid date
string readDate(const string& prompt) {
    string date;

    while (true) {
        cout << prompt;
        getline(cin, date);

        if (isValidDate(date)) {
            return date;
        }

        cout << "Invalid date! Enter a valid date in YYYY-MM-DD format.\n";
    }
}

// Read a positive integer
int readPositiveInteger(const string& prompt) {
    string value;

    while (true) {
        cout << prompt;
        getline(cin, value);

        if (isInteger(value)) {
            try {
                int number = stoi(value);

                if (number > 0) {
                    return number;
                }
            }
            catch (...) {
                // Handle numbers outside the int range
            }
        }

        cout << "Invalid input! Enter a positive integer.\n";
    }
}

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
}

// Read task priority
Priority getPriority() {
    string value;

    cout << "\nSelect Priority:\n";
    cout << "1. LOW\n";
    cout << "2. MEDIUM\n";
    cout << "3. HIGH\n";
    cout << "4. CRITICAL\n";

    while (true) {
        cout << "Enter priority: ";
        getline(cin, value);

        if (isInteger(value) &&
            value.size() == 1 &&
            value[0] >= '1' &&
            value[0] <= '4') {
            return static_cast<Priority>(value[0] - '0');
        }

        cout << "Invalid priority! Enter only 1, 2, 3 or 4.\n";
    }
}

// Read task details
Task readTaskDetails() {
    Task task;

    task.taskID = readTaskID("Enter Task ID: ");
    task.title = readTitle("Enter Title: ");

    task.description =
        readNonEmpty("Enter Description: ");

    task.deadline =
        readDate("Enter Deadline (YYYY-MM-DD): ");

    task.category =
        readNonEmpty("Enter Category: ");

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

    int choice = 0;

    do {
        displayMenu();

        string menuInput;
        getline(cin, menuInput);

        if (!isInteger(menuInput)) {
            cout << "\nInvalid input! Enter a number from 1 to 11.\n";
            continue;
        }

        try {
            choice = stoi(menuInput);
        }
        catch (...) {
            cout << "\nInvalid menu choice.\n";
            continue;
        }

        if (choice < 1 || choice > 11) {
            cout << "\nInvalid choice. Please select 1 to 11.\n";
            continue;
        }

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
                string id = readTaskID(
                    "\nEnter Task ID to search: "
                );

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

                string id = readTaskID(
                    "Enter Task ID to update: "
                );

                Task* existing = manager.searchTask(id);

                if (existing == nullptr ||
                    existing->status != TaskStatus::PENDING) {
                    cout << "Pending task not found.\n";
                    break;
                }

                Task updated = *existing;

                updated.title =
                    readTitle("Enter New Title: ");

                updated.description =
                    readNonEmpty("Enter New Description: ");

                updated.deadline =
                    readDate("Enter New Deadline (YYYY-MM-DD): ");

                updated.category =
                    readNonEmpty("Enter New Category: ");

                updated.priority = getPriority();

                if (manager.updateTask(updated)) {
                    cout << "Task updated successfully!\n";
                }

                break;
            }

            case 5: {
                string id = readTaskID(
                    "\nEnter Task ID to complete: "
                );

                manager.completeTask(id);

                break;
            }

            case 6: {
                string id = readTaskID(
                    "\nEnter Task ID to delete: "
                );

                manager.deleteTask(id);

                break;
            }

            case 7: {
                cout << "\n========== NEXT PRIORITY TASK ==========\n";

                manager.displayNextTask();

                break;
            }

            case 8: {
                int count = readPositiveInteger(
                    "\nEnter number of top tasks to display: "
                );

                manager.displayTopPriorityTasks(count);

                break;
            }

            case 9: {
                string currentDate = readDate(
                    "\nEnter Current Date (YYYY-MM-DD): "
                );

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
        }

    } while (choice != 11);

    return 0;
}
