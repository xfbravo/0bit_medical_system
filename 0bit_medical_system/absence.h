#ifndef ABSENCE_H
#define ABSENCE_H

#include <QWidget>
#include <QTcpSocket>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>
#include <message.h>

namespace Ui {
class Absence;
}

class Absence : public QWidget
{
    Q_OBJECT

public:
    explicit Absence(QTcpSocket *socket,QString username,QWidget *parent = nullptr);
    ~Absence();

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
    void on_commitBtn_clicked();

    void on_returnBtn_clicked();

    void on_checkinBtn_clicked();

    void on_viewHistoryBtn_clicked();

signals:
    void back();

private:
    Ui::Absence *ui;
    QTcpSocket* socket;
    QString username;
};

#endif // ABSENCE_H
