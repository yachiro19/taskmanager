#include "database.h"
#include <iostream>

Database::Database(const std::string& db_path) : db_(nullptr), db_path_(db_path) {}

Database::~Database() {
    if (db_) {
        sqlite3_close(db_);
    }
}

bool Database::init() {
    int rc = sqlite3_open(db_path_.c_str(), &db_);
    if (rc) {
        std::cerr << "Can't open database: " << sqlite3_errmsg(db_) << std::endl;
        return false;
    }

    const char* sql =
        "CREATE TABLE IF NOT EXISTS tasks ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "title TEXT NOT NULL,"
        "description TEXT,"
        "status TEXT DEFAULT 'PENDING',"
        "created_at INTEGER"
        ");";

    char* err_msg = nullptr;
    rc = sqlite3_exec(db_, sql, nullptr, nullptr, &err_msg);

    if (rc != SQLITE_OK) {
        std::cerr << "SQL error: " << err_msg << std::endl;
        sqlite3_free(err_msg);
        return false;
    }

    return true;
}
bool Database::add_task(const Task& task) {
    const char* sql = "INSERT INTO tasks (title, description, status, created_at) VALUES (?, ?, ?, ?);";
    sqlite3_stmt* stmt;

    int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) return false;

    sqlite3_bind_text(stmt, 1, task.get_title().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, task.get_description().c_str(), -1, SQLITE_STATIC);
    std::string status = task.status_to_string();
    sqlite3_bind_text(stmt, 3, status.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int64(stmt, 4, task.get_created_at());

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}

bool Database::get_task(int id, Task& task) {
    const char* sql = "SELECT id, title, description, status, created_at FROM tasks WHERE id = ?;";
    sqlite3_stmt* stmt;

    int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) return false;

    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        int task_id = sqlite3_column_int(stmt, 0);
        std::string title = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        std::string desc = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        std::string status_str = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

        task = Task(task_id, title, desc, Task::string_to_status(status_str));
        sqlite3_finalize(stmt);
        return true;
    }

    sqlite3_finalize(stmt);
    return false;
}

bool Database::get_all_tasks(std::vector<Task>& tasks) {
    const char* sql = "SELECT id, title, description, status, created_at FROM tasks ORDER BY created_at DESC;";
    sqlite3_stmt* stmt;

    int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) return false;

    tasks.clear();
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        std::string title = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        std::string desc = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        std::string status_str = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

        Task task(id, title, desc, Task::string_to_status(status_str));
        tasks.push_back(task);
    }

    sqlite3_finalize(stmt);
    return true;
}

bool Database::update_task(const Task& task) {
    const char* sql = "UPDATE tasks SET title = ?, description = ?, status = ? WHERE id = ?;";
    sqlite3_stmt* stmt;

    int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) return false;

    sqlite3_bind_text(stmt, 1, task.get_title().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, task.get_description().c_str(), -1, SQLITE_STATIC);
    std::string status = task.status_to_string();
    sqlite3_bind_text(stmt, 3, status.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 4, task.get_id());

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}

bool Database::delete_task(int id) {
    const char* sql = "DELETE FROM tasks WHERE id = ?;";
    sqlite3_stmt* stmt;

    int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) return false;

    sqlite3_bind_int(stmt, 1, id);
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}