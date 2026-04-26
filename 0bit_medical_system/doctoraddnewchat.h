#ifndef DOCTORADDNEWCHAT_H
#define DOCTORADDNEWCHAT_H

#include <QWidget>
#include <QTcpSocket>
#include <QMessageBox>
#include <message.h>

QT_BEGIN_NAMESPACE
namespace Ui { class DoctorAddNewChat; }
QT_END_NAMESPACE

class DoctorAddNewChat : public QWidget
{
    Q_OBJECT

public:
    explicit DoctorAddNewChat(QTcpSocket *socket, QString username, QWidget *parent = nullptr);
    ~DoctorAddNewChat();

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

    void on_addBtn_clicked();

    void on_backBtn_clicked();

signals:
    void back();

private:
    Ui::DoctorAddNewChat *ui;
    QTcpSocket *socket;
    QString username;
};
#endif // DOCTORADDNEWCHAT_H
