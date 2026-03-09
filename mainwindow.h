#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "taskmanager.h"
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_newItemButton_clicked();
    void on_deleteBtn_clicked();
    void on_saveBtn_clicked();
    void on_taskSelected(int row);
    void refreshTaskList();

private:
    Ui::MainWindow *ui;
    TaskManager* taskManager_;
    int currentTaskId_ { -1 };

    void showPlaceholder();
    void showTaskForm();
    void populateForm(const Task& task);
    void clearForm();


};
#endif // MAINWINDOW_H
