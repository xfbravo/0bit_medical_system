#ifndef DOCTORCHAT_H
#define DOCTORCHAT_H

#include <QWidget>
#include <QTcpSocket>
#include <QListWidget>
#include <QMessageBox>

#include <message.h>
QT_BEGIN_NAMESPACE
namespace Ui { class DoctorChatPreview; }
QT_END_NAMESPACE

class DoctorChatPreview : public QWidget
{
    Q_OBJECT

public:
    DoctorChatPreview(QTcpSocket *socket, QString username, QWidget *parent = nullptr);
    ~DoctorChatPreview();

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
    void on_returnBtn_clicked();

    void on_addNewBtn_clicked();

    void on_patientList_itemClicked(QListWidgetItem *item);

signals:
    void back();

private:
    Ui::DoctorChatPreview *ui;
    QTcpSocket *socket;
    QString username;
};
#endif // DOCTORCHAT_H
