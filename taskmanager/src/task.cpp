#include "task.h"

Task::Task(int id, const std::string& title,
    const std::string& description, TaskStatus status)
    : id_(id), title_(title), description_(description),
    status_(status), created_at_(time(nullptr)) {}

std::string Task::status_to_string() const {
    switch (status_) {
    case TaskStatus::PENDING: return "PENDING";
    case TaskStatus::IN_PROGRESS: return "IN_PROGRESS";
    case TaskStatus::DONE: return "DONE";
    default: return "UNKNOWN";
    }
}

TaskStatus Task::string_to_status(const std::string& str) {
    if (str == "PENDING") return TaskStatus::PENDING;
    if (str == "IN_PROGRESS") return TaskStatus::IN_PROGRESS;
    if (str == "DONE") return TaskStatus::DONE;
    return TaskStatus::PENDING;
}