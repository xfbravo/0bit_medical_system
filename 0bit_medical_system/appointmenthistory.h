#ifndef APPOINTMENTHISTORY_H
#define APPOINTMENTHISTORY_H

#include <QWidget>
#include <QTcpSocket>
namespace Ui {
class AppointmentHistory;
}

class AppointmentHistory : public QWidget
{
    Q_OBJECT

public:
    explicit AppointmentHistory(QTcpSocket *socket,QString username,QWidget *parent = nullptr);
    ~AppointmentHistory();

signals:
    void back();

private slots:
    void on_returnBtn_clicked();

private:
    Ui::AppointmentHistory *ui;
    QTcpSocket *socket;
    QString username;
};

#endif // APPOINTMENTHISTORY_H
