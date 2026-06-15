#include "mainwindow.h"
#include <QApplication>
#include <QPushButton>
#include <QDebug>
#include "Game.h"
#include "Player.h"
#include "Deck.h"
#include "Hand.h"
#include "secdialog.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    qDebug() << "Executable directory:" << QCoreApplication::applicationDirPath();
    return a.exec();
}
