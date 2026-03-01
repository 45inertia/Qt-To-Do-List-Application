#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include "task.h"
#include "xmlserializer.h"
#include <QObject>
#include <string>
#include <vector>

class TaskManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int taskCount READ taskCount NOTIFY taskCountChanged)
    // Used for displaying how many tasks there are.
private:
    std::vector<Task> tasks_;
    std::string filename_;
    int taskCount_;

public:
    explicit TaskManager(std::string filename, QObject *parent = nullptr);
    void addTask(const Task& t);
    bool removeTask(int id);
    bool editTask(const Task& t);
    const std::vector<Task>& getTasks();
    Task* getTask(int id);
    int taskCount() const;

signals:
    void taskAdded();
    void taskRemoved();
    void taskEdited();
    void taskCountChanged();
    void dataLoaded();
    void dataSaved();

public slots:
    void loadAll();
    void saveAll();
};

#endif // TASKMANAGER_H
