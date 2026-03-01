#ifndef TASK_H
#define TASK_H

#include <string>

class Task {
private:
    // underscore after to denote they are attributes of the object.
    int id_;
    std::string title_;
    std::string description_;
    bool status_;

public:
    Task(int id, const std::string title, const std::string description, bool status);
    ~Task();

    // getters
    int get_id() const;
    std::string get_title() const;
    std::string get_description() const;
    bool get_status() const;

    // setters
    void set_id(int id);
    void set_title(const std::string& title);
    void set_description(const std::string& description);
    void toggle_status();
};

#endif // TASK_H
