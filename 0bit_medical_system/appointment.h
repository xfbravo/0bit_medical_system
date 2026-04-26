#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <QWidget>
#include <QTcpSocket>
#include <QListWidget>

namespace Ui {
class Appointment;
}

class Appointment : public QWidget
{
    Q_OBJECT

public:
    explicit Appointment(QTcpSocket *socket,QString username,QWidget *parent = nullptr);
    ~Appointment();

private:
    Ui::Appointment *ui;
    QTcpSocket *socket;
    QString username;
    QString department="";

public slots:
    void onDepartmentChanged(int index);

signals:
    void back();

private slots:
    void on_selectBtn_clicked();
    void on_confirmBtn_clicked(QListWidgetItem* item);
    void on_returnBtn_clicked();
    void on_searchBtn_clicked();
};

#endif // APPOINTMENT_H
