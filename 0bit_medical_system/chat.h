#ifndef CHAT_H
#define CHAT_H

#include <QWidget>
#include <QTcpSocket>
#include <QKeyEvent>
#include "message.h"
#include <chatbubble.h>
#include <QMessageBox>


namespace Ui {
class Chat;
}

class Chat : public QWidget
{
    Q_OBJECT

public:
    explicit Chat(QTcpSocket* socket,QString username,QString receiverUsername,QString receiverName,QWidget *parent = nullptr);
    ~Chat();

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

public slots:
    void on_sendBtn_clicked();

signals:
    void back();

private slots:
    void on_pushButton_clicked();

    void on_back_clicked();

private:
    Ui::Chat *ui;
    QTcpSocket *socket;
    QString username;
    QString receiverUsername;
};

#endif // CHAT_H
