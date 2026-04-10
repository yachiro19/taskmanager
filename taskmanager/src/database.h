#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>
#include <string>
#include <vector>
#include "task.h"

class Database {
public:
    Database(const std::string& db_path = "tasks.db");
    ~Database();

    bool init();
    bool add_task(const Task& task);
    bool get_task(int id, Task& task);
    bool get_all_tasks(std::vector<Task>& tasks);
    bool update_task(const Task& task);
    bool delete_task(int id);

private:
    sqlite3* db_;
    std::string db_path_;
};

#endif
