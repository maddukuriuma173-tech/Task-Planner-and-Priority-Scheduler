
#include "Database.h"
#include <sqlite3.h>
#include <iostream>

using namespace std;

// Constructor
Database::Database() {
    db = nullptr;
}

// Destructor
Database::~Database() {
    close();
}

// Connect to SQLite database
bool Database::connect(const string& dbPath) {

    int result = sqlite3_open(dbPath.c_str(), &db);

    if (result != SQLITE_OK) {
        cerr << "Database connection failed: "
             << sqlite3_errmsg(db) << endl;
        return false;
    }

    cout << "SQLite database connected successfully!" << endl;
    return true;
}

// Close database connection
void Database::close() {

    if (db != nullptr) {
        sqlite3_close(db);
        db = nullptr;
    }
}

// Create Tasks table
bool Database::createTable() {

    const char* sql =
        "CREATE TABLE IF NOT EXISTS Tasks ("
        "taskID TEXT PRIMARY KEY,"
        "title TEXT NOT NULL,"
        "description TEXT,"
        "deadline TEXT,"
        "category TEXT,"
        "priority INTEGER,"
        "status INTEGER,"
        "creationOrder INTEGER"
        ");";

    char* errorMessage = nullptr;

    int result = sqlite3_exec(
        db,
        sql,
        nullptr,
        nullptr,
        &errorMessage
    );

    if (result != SQLITE_OK) {
        cerr << "Table creation failed: "
             << errorMessage << endl;

        sqlite3_free(errorMessage);
        return false;
    }

    cout << "Tasks table created successfully!" << endl;
    return true;
}

// Insert a new task
bool Database::insertTask(const Task& task) {

    const char* sql =
        "INSERT INTO Tasks "
        "(taskID, title, description, deadline, category, "
        "priority, status, creationOrder) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?);";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, task.taskID.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, task.title.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, task.description.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, task.deadline.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, task.category.c_str(), -1, SQLITE_TRANSIENT);

    sqlite3_bind_int(stmt, 6, static_cast<int>(task.priority));

    sqlite3_bind_int(
        stmt, 7,
        task.status == TaskStatus::COMPLETED ? 1 : 0
    );

    sqlite3_bind_int(stmt, 8, task.creationOrder);

    int result = sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    return result == SQLITE_DONE;
}

// Update an existing task
bool Database::updateTask(const Task& task) {

    const char* sql =
        "UPDATE Tasks SET "
        "title = ?, description = ?, deadline = ?, "
        "category = ?, priority = ?, status = ?, "
        "creationOrder = ? "
        "WHERE taskID = ?;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, task.title.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, task.description.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, task.deadline.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, task.category.c_str(), -1, SQLITE_TRANSIENT);

    sqlite3_bind_int(stmt, 5, static_cast<int>(task.priority));

    sqlite3_bind_int(
        stmt, 6,
        task.status == TaskStatus::COMPLETED ? 1 : 0
    );

    sqlite3_bind_int(stmt, 7, task.creationOrder);

    sqlite3_bind_text(stmt, 8, task.taskID.c_str(), -1, SQLITE_TRANSIENT);

    int result = sqlite3_step(stmt);

    bool updated = result == SQLITE_DONE &&
                   sqlite3_changes(db) > 0;

    sqlite3_finalize(stmt);

    return updated;
}

// Delete a task using its ID
bool Database::deleteTask(const string& taskID) {

    const char* sql = "DELETE FROM Tasks WHERE taskID = ?;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, taskID.c_str(), -1, SQLITE_TRANSIENT);

    int result = sqlite3_step(stmt);

    bool deleted = result == SQLITE_DONE &&
                   sqlite3_changes(db) > 0;

    sqlite3_finalize(stmt);

    return deleted;
}

// Retrieve all tasks
bool Database::getAllTasks(vector<Task>& tasks) {

    const char* sql =
        "SELECT taskID, title, description, deadline, category, "
        "priority, status, creationOrder "
        "FROM Tasks ORDER BY creationOrder ASC;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    tasks.clear();

    int result;

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW) {

        Task task;

        task.taskID = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 0)
        );

        task.title = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 1)
        );

        task.description = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 2)
        );

        task.deadline = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 3)
        );

        task.category = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 4)
        );

        task.priority = static_cast<Priority>(
            sqlite3_column_int(stmt, 5)
        );

        task.status = sqlite3_column_int(stmt, 6) == 1
            ? TaskStatus::COMPLETED
            : TaskStatus::PENDING;

        task.creationOrder = sqlite3_column_int(stmt, 7);

        tasks.push_back(task);
    }

    sqlite3_finalize(stmt);

    return result == SQLITE_DONE;
}

// Check whether a task exists
bool Database::taskExists(const string& taskID) {

    const char* sql =
        "SELECT 1 FROM Tasks WHERE taskID = ? LIMIT 1;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, taskID.c_str(), -1, SQLITE_TRANSIENT);

    int result = sqlite3_step(stmt);

    bool exists = result == SQLITE_ROW;

    sqlite3_finalize(stmt);

    return exists;
}

// Get last database error
string Database::getLastError() const {

    if (db == nullptr) {
        return "Database is not connected.";
    }

    return sqlite3_errmsg(db);
}
