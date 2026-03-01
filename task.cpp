#include "task.h"

Task::Task(int id, const std::string title, const std::string description, bool status = false)
    : id_(id), title_(title), description_(description), status_(status) {}

Task::~Task() = default;


int Task::get_id() const {
    return id_;
}

std::string Task::get_title() const {
    return title_;
}

std::string Task::get_description() const {
    return description_;
}

bool Task::get_status() const {
    return status_;
}

void Task::set_id(int id) {
    id_ = id;
}

void Task::set_title(const std::string& title) {
    title_ = title;
}

void Task::set_description(const std::string& description) {
    description_ = description;
}
void Task::toggle_status() {
    status_ = !status_;
}
