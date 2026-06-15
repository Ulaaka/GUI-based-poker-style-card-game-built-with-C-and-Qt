#ifndef SECDIALOG_H
#define SECDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include "Game.h"
#include "FlipLabel.h"

class finishDialog;
namespace Ui {
class SecDialog;
}

class SecDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SecDialog(QWidget *parent = nullptr);
    ~SecDialog();
    void swapCard(int number);
    QString converterOfBest(QString best);

private slots:
    void on_pushButton_6_clicked();

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_5_clicked();

    void on_pushButton_7_clicked();

    void gameCycle();

private:
    Ui::SecDialog *ui;
    Game game;
    QString folderPath;
    QList<QLabel*> player1Cards;
    QList<FlipLabel*> player2Cards;
    int swapCount;
    finishDialog *finishdialog;

};

#endif // SECDIALOG_H
