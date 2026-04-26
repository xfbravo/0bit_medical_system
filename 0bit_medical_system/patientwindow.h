#ifndef PATIENTWINDOW_H
#define PATIENTWINDOW_H

#include <QWidget>
#include <message.h>
#include <QTcpSocket>
#include <QMessageBox>
#include <QTimer>
#include <QDateTime>

#include <healthassess.h>
#include <case.h>
#include <casepreview.h>
#include <appointment.h>
#include <patientchatpreview.h>


namespace Ui {
class PatientWindow;
}

class PatientWindow : public QWidget
{
    Q_OBJECT

public:
    explicit PatientWindow(QTcpSocket *socket,QString username,QWidget *parent = nullptr);
    ~PatientWindow();

private slots:
    void on_loadEditBtn_clicked();

    void on_toEdit_clicked();

    void on_healthTestBtn_clicked();

    void on_caseBtn_clicked();

    void on_appointmentBtn_clicked();

    void on_chatBtn_clicked();

private:
    Ui::PatientWindow *ui;
    QString username;
    QTcpSocket *socket;
};

#endif // PATIENTWINDOW_H
