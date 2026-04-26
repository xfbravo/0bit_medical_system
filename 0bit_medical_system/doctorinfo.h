#ifndef DOCTORINFO_H
#define DOCTORINFO_H

#include <QWidget>
#include <QTcpSocket>
#include <QFile>
#include <QFileDialog>
#include <QDir>
#include <QPixmap>
#include <QMessageBox>

#include "message.h"
namespace Ui {
class DoctorInfo;
}

class DoctorInfo : public QWidget
{
    Q_OBJECT

public:
    explicit DoctorInfo(QTcpSocket *socket,QString username,QWidget *parent = nullptr);
    ~DoctorInfo();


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
    void on_saveBtn_clicked();

    void on_returnBtn_clicked();

    void on_addPhotoBtn_clicked();

signals:
    void back();

private:
    Ui::DoctorInfo *ui;
    QTcpSocket *socket;
    QString username;
    QString imagePath;
};

#endif // DOCTORINFO_H
