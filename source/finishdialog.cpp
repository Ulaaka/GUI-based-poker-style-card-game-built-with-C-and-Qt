#include "finishdialog.h"
#include "ui_finishdialog.h"
#include "Game.h"
#include <QDebug>

finishDialog::finishDialog(const Game& game, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::finishDialog)
{
    ui->setupUi(this);
    ui->winState->setText("Winner Of The Game: " + game.overallWinner().getName());
}

finishDialog::~finishDialog()
{
    delete ui;
}
