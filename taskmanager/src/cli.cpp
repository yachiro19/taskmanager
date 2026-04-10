#include "cli.h"
#include <iostream>
#include <sstream>

CLI::CLI(Database* db) : db_(db), running_(true) {}

void CLI::run() {
    std::cout << "Task Manager v1.0" << std::endl;
    std::cout << "Type 'help' for commands" << std::endl;

    std::string line;
    while (running_ && std::getline(std::cin, line)) {
        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;

        if (cmd == "exit" || cmd == "quit") {
            running_ = false;
        }
        else if (cmd == "help") {
            show_help();
        }
        else if (cmd == "add") {
            std::string title;
            std::getline(iss, title);
            if (!title.empty() && title[0] == ' ') title = title.substr(1);
            add_task(title, "");
        }
        else if (cmd == "list") {
            list_tasks();
        }
        else if (cmd == "delete") {
            int id;
            iss >> id;
            delete_task(id);
        }
        else if (cmd == "done") {
            int id;
            iss >> id;
            update_status(id, "DONE");
        }
        else if (cmd == "progress") {
            int id;
            iss >> id;
            update_status(id, "IN_PROGRESS");
        }
        else if (!cmd.empty()) {
            std::cout << "Unknown command. Type 'help'" << std::endl;
        }
    }
}

void CLI::show_help() {
    std::cout << "\nCommands:\n";
    std::cout << "  add <title>   - Add task\n";
    std::cout << "  list          - Show all tasks\n";
    std::cout << "  delete <id>   - Delete task\n";
    std::cout << "  done <id>     - Mark as done\n";
    std::cout << "  progress <id> - Mark as in progress\n";
    std::cout << "  help          - This help\n";
    std::cout << "  exit          - Exit\n\n";
}

void CLI::list_tasks() {
    std::vector<Task> tasks;
    if (!db_->get_all_tasks(tasks)) {
        std::cout << "Failed to load tasks\n";
        return;
    }

    if (tasks.empty()) {
        std::cout << "No tasks found\n";
        return;
    }

    std::cout << "\n=== Tasks ===\n";
    for (const auto& task : tasks) {
        std::cout << "[" << task.get_id() << "] "
            << task.get_title() << " - "
            << task.status_to_string() << std::endl;
    }
    std::cout << "=============\n\n";
}

void CLI::add_task(const std::string& title, const std::string& desc) {
    if (title.empty()) {
        std::cout << "Title cannot be empty\n";
        return;
    }

    Task task(0, title, desc);
    if (db_->add_task(task)) {
        std::cout << "Task added\n";
    }
    else {
        std::cout << "Failed to add\n";
    }
}

void CLI::delete_task(int id) {
    if (db_->delete_task(id)) {
        std::cout << "Task deleted\n";
    }
    else {
        std::cout << "Task not found\n";
    }
}

void CLI::update_status(int id, const std::string& status_str) {
    Task task;
    if (!db_->get_task(id, task)) {
        std::cout << "Task not found\n";
        return;
    }

    task.set_status(Task::string_to_status(status_str));
    if (db_->update_task(task)) {
        std::cout << "Task updated\n";
    }
    else {
        std::cout << "Failed to update\n";
    }
}