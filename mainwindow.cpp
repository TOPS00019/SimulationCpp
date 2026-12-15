#include "mainwindow.h"
#include "./ui_mainwindow.h"



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    /*QObject::connect(this->ui->pushButton,
                     &QPushButton::clicked,
                     this,
                     &MainWindow::process);
                     */
}

void MainWindow::process(){
    //this->ui->label->setText("Started");
    printf("hello");
}

MainWindow::~MainWindow()
{
    delete ui;
}

