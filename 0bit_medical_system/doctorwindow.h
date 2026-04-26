#ifndef DOCTORWINDOW_H
#define DOCTORWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class doctorwindow; }
QT_END_NAMESPACE

class doctorwindow : public QMainWindow
{
    Q_OBJECT

public:
    doctorwindow(QWidget *parent = nullptr);
    ~doctorwindow();

private:
    Ui::doctorwindow *ui;
};
#endif // DOCTORWINDOW_H
