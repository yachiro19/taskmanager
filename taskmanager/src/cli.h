#ifndef CLI_H
#define CLI_H

#include "database.h"
#include <string>

class CLI {
public:
    CLI(Database* db);
    void run();

private:
    void show_help();
    void add_task(const std::string& title, const std::string& desc);
    void list_tasks();
    void delete_task(int id);
    void update_status(int id, const std::string& status);

    Database* db_;
    bool running_;
};

#endif
