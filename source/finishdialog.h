#ifndef FINISHDIALOG_H
#define FINISHDIALOG_H

#include <QDialog>
#include "secdialog.h"

namespace Ui {
class finishDialog;
}

class finishDialog : public QDialog
{
    Q_OBJECT

public:
    explicit finishDialog(const Game& game, QWidget *parent = nullptr);
    ~finishDialog();

private:
    Ui::finishDialog *ui;
};

#endif // FINISHDIALOG_H
