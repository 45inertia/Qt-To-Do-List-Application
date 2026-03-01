#include "taskmanager.h"
#include "task.h"
#include "xmlserializer.h"
#include <QObject>
#include <string>
#include <vector>

TaskManager::TaskManager(std::string filename, QObject *parent)
    : QObject{parent}, filename_(filename)
{
    if(XmlSerializer::deserialize(filename_, tasks_)) {
        emit dataLoaded();
    } else {
        // TODO: handle file not found or corrupted XML;
    }
}

int TaskManager::taskCount() const {
    return taskCount_;
}

void TaskManager::addTask(const Task& t) {
    tasks_.push_back(t);
    emit taskAdded();
    emit taskCountChanged();
}

bool TaskManager::removeTask(int id) {
    bool removed { false };

    auto it = tasks_.begin();

    while(it != tasks_.end()) {
        if(it->get_id() == id) {
            it = tasks_.erase(it);
            removed = true;
            break;
        } else {
            ++it;
        }
    }
    emit taskRemoved();
    emit taskCountChanged();
    return removed;
}

bool TaskManager::editTask(const Task& t) {
    for(auto& task : tasks_) {
        if(task.get_id() == t.get_id()) {
            task = t;
            emit taskEdited();
            return true;
        }
    }
    return false;
}

const std::vector<Task>& TaskManager::getTasks() { return tasks_; }

Task* TaskManager::getTask(int id) {
    for(auto& task : tasks_) {
        if(task.get_id() == id) {
            return &task;
        }
    }
    return nullptr;
}

void TaskManager::loadAll() {
    if(XmlSerializer::deserialize(filename_, tasks_)) {
        taskCount_ = tasks_.size();
        emit dataLoaded();
        emit taskCountChanged();
    } else {
        // TODO: Handle the error here
    }

}

void TaskManager::saveAll() {
    if(XmlSerializer::serialize(filename_, tasks_)) {
        emit dataSaved();
    }
}

