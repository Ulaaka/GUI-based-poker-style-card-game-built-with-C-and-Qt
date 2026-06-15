#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QPixmap>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->pushButton->setStyleSheet("background-color: #4D5C74f;");
    this->setStyleSheet("background-color: #ABB9A2;");
}
MainWindow::~MainWindow()
{
    delete ui;
}

// buttons to start the game, switching to secdialog
void MainWindow::on_pushButton_clicked()
{
    //hide();
    secdialog = new SecDialog(this);
    secdialog->show();
}

