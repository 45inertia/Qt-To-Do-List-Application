#include "taskmanager.h"
#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , taskManager_(new TaskManager("tasks.xml", this))
{
    ui->setupUi(this);

    showPlaceholder();

    // TaskManager signals to refresh the taskbar
    connect(taskManager_, &TaskManager::dataLoaded, this, &MainWindow::refreshTaskList);
    connect(taskManager_, &TaskManager::taskAdded, this, &MainWindow::refreshTaskList);
    connect(taskManager_, &TaskManager::taskRemoved, this, &MainWindow::refreshTaskList);
    connect(taskManager_, &TaskManager::taskEdited, this, &MainWindow::refreshTaskList);

    // Connect sidebar selection to populate form
    connect(ui->listWidget, &QListWidget::currentRowChanged, this, &MainWindow::on_taskSelected);

    // Connections for buttons
    connect(ui->saveBtn, &QPushButton::clicked, this, &MainWindow::on_saveBtn_clicked);
    connect(ui->deleteBtn, &QPushButton::clicked, this, &MainWindow::on_deleteBtn_clicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_newItemButton_clicked()
{
    currentTaskId_ = -1;
    ui->listWidget->clearSelection();
    clearForm();
    showTaskForm();
}


void MainWindow::on_deleteBtn_clicked()
{
    if(currentTaskId_ == -1) return;
    taskManager_->removeTask(currentTaskId_);
    taskManager_->saveAll();
    currentTaskId_ = -1;
    showPlaceholder();
}


void MainWindow::on_saveBtn_clicked()
{
    QString title = ui->titleEdit->text().trimmed();
    if(title.isEmpty()) {
        ui->titleEdit->setPlaceholderText("Title Cannot Be Empty!");
        return;
    }
    QString description = ui->descriptionEdit->toPlainText();

    if(currentTaskId_ == -1) {
        // New task generates a new id
        int newId = taskManager_->getTasks().empty() ? 1
                                                     : taskManager_->getTasks().back().get_id() + 1;
        Task t(newId,
               title.toStdString(),
               description.toStdString(),
               false);
        taskManager_->addTask(t);
        currentTaskId_ = newId;
    } else {
        // editing an existing task
        Task* existing = taskManager_->getTask(currentTaskId_);
        if(!existing) return;
        Task updated(currentTaskId_,
                     title.toStdString(),
                     description.toStdString(),
                     existing->get_status());
        taskManager_->editTask(updated);
    }
    taskManager_->saveAll();
}

void MainWindow::on_taskSelected(int row)
{
    if(row < 0) {
        showPlaceholder();
        return;
    }
    QListWidgetItem* item = ui->listWidget->item(row);
    int id = item->data(Qt::UserRole).toInt();
    Task* task = taskManager_->getTask(id);
    if(!task) return;

    currentTaskId_ = id;
    populateForm(*task);
    showTaskForm();

}

void MainWindow::refreshTaskList()
{
    ui->listWidget->clear();
    for(const Task& task : taskManager_->getTasks()) {
        QString label = QString::fromStdString(task.get_title());
        if(task.get_status())
            label += " ✓";
        auto* item = new QListWidgetItem(label);
        item->setData(Qt::UserRole, task.get_id());
        ui->listWidget->addItem(item);
    }
}

void MainWindow::showPlaceholder()
{
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::showTaskForm()
{
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::populateForm(const Task &task)
{
    ui->titleEdit->setText(QString::fromStdString(task.get_title()));
    ui->descriptionEdit->setText(QString::fromStdString(task.get_description()));
}

void MainWindow::clearForm()
{
    ui->titleEdit->clear();
    ui->descriptionEdit->clear();
}



