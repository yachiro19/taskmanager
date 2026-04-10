#ifndef TASK_H
#define TASK_H

#include <string>
#include <ctime>

enum class TaskStatus {
    PENDING,
    IN_PROGRESS,
    DONE
};

class Task {
public:
    Task(int id = 0, const std::string& title = "",
        const std::string& description = "",
        TaskStatus status = TaskStatus::PENDING);

    int get_id() const { return id_; }
    std::string get_title() const { return title_; }
    std::string get_description() const { return description_; }
    TaskStatus get_status() const { return status_; }
    time_t get_created_at() const { return created_at_; }

    void set_title(const std::string& title) { title_ = title; }
    void set_description(const std::string& desc) { description_ = desc; }
    void set_status(TaskStatus status) { status_ = status; }

    std::string status_to_string() const;
    static TaskStatus string_to_status(const std::string& str);

private:
    int id_;
    std::string title_;
    std::string description_;
    TaskStatus status_;
    time_t created_at_;
};

#endif
