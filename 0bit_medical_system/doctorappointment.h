#ifndef DOCTORAPPOINTMENT_H
#define DOCTORAPPOINTMENT_H

#include <QWidget>
#include <QTcpSocket>
#include <QMessageBox>
#include <message.h>

QT_BEGIN_NAMESPACE
namespace Ui { class doctorappointment; }
QT_END_NAMESPACE

class doctorappointment : public QWidget
{
    Q_OBJECT

public:
    explicit doctorappointment(QTcpSocket *socket, QString username, QWidget *parent = nullptr);
    ~doctorappointment();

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

signals:
    void back();

private slots:
    void on_returnBtn_clicked();

private:
    Ui::doctorappointment *ui;
    QTcpSocket *socket;
    QString username;
};
#endif // DOCTORAPPOINTMENT_H
