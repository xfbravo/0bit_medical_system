#ifndef DOCTORWD_H
#define DOCTORWD_H

#include <QWidget>
#include <QTcpSocket>
#include <QMessageBox>

#include <absence.h>

#include <doctorinfo.h>
#include <caseandprescribe.h>
#include <doctorappointment.h>
#include <doctorchatpreview.h>

namespace Ui {
class DoctorWd;
}

class DoctorWd : public QWidget
{
    Q_OBJECT

public:
    explicit DoctorWd(QTcpSocket *socket,QString username,QWidget *parent = nullptr);
    ~DoctorWd();

    void receiveMessageConnect(QTcpSocket* socket,QWidget* window){
        connect(socket,&QTcpSocket::readyRead,window,[=](){
            QByteArray resp=socket->readAll();
            Message msg=Message::fromBytes(resp);
            if(msg.type==MessageType::RECEIVE_MESSAGE){
                QMessageBox::information(0,QString("Hint"),QString("你收到一条消息"));
            }
        });
    }
    void receiveMessageDisconnect(QTcpSocket *socket,QWidget *window){
        disconnect(socket,&QTcpSocket::readyRead,window,nullptr);
    }

private slots:
    void on_doctorInfoBtn_clicked();

    void on_absenceBtn_clicked();

    void on_preandcaseBtn_clicked();

    void on_appointmentBtn_clicked();

    void on_chatBtn_clicked();

private:
    Ui::DoctorWd *ui;
    QTcpSocket *socket;
    QString username;
};

#endif // DOCTORWD_H
