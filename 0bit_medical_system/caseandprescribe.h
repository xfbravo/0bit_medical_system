#ifndef CASEANDPRESCRIBE_H
#define CASEANDPRESCRIBE_H

#include <QWidget>
#include <QTcpSocket>
#include <QMessageBox>
#include <message.h>

QT_BEGIN_NAMESPACE
namespace Ui { class caseandprescribe; }
QT_END_NAMESPACE

class caseandprescribe : public QWidget
{
    Q_OBJECT

public:
   explicit caseandprescribe(QTcpSocket *socket, QString username, QWidget *parent = nullptr);
    ~caseandprescribe();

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

private:
    Ui::caseandprescribe *ui;
    QTcpSocket *socket;
    QString username;

signals:
    void back();

private slots:
        void on_uploadcaseadndprescribeBtn_clicked();
        void on_returnBtn_clicked();
        void on_uploadcaseandprescribeBtn_clicked();
};
#endif // CASEANDPRESCRIBE_H
