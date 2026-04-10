#include "database.h"
#include "cli.h"
#include <iostream>

int main() {
    Database db("tasks.db");

    if (!db.init()) {
        std::cerr << "Failed to initialize database" << std::endl;
        return 1;
    }

    CLI cli(&db);
    cli.run();

    return 0;
}