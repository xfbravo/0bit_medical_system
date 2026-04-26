#include "doctoraddnewchat.h"
#include "ui_doctoraddnewchat.h"
#include "message.h"
#include "QMessageBox"
#include "doctorchatpreview.h"
#include <uiStyle.h>

DoctorAddNewChat::DoctorAddNewChat(QTcpSocket *socket, QString username, QWidget *parent)
    : QWidget(parent),
      ui(new Ui::DoctorAddNewChat),
      socket(socket),
      username(username)
{
    ui->setupUi(this);
    this->setStyleSheet("background-color:#F2F8FC");
    setBtn(ui->backBtn);
    setBtn(ui->addBtn);
    setInput(ui->patientID);

    ui->label->lower();
    ui->label->setStyleSheet(
                "background-color:white;"
                "border-radius: 20px;"
                "border: 1px solid gray;");
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0,0,0,150));
    shadow->setOffset(3,3);
    ui->label->setGraphicsEffect(shadow);

    this->setWindowTitle("添加新患者");
    receiveMessageConnect(socket,this);
}

DoctorAddNewChat::~DoctorAddNewChat()
{

    delete ui;
}


void DoctorAddNewChat::on_addBtn_clicked()
{
    receiveMessageDisconnect(socket,this);
    QString username = this->username;
    QString patientId = ui->patientID->text();

    Message msg;
    msg.type = MessageType::DOCTOR_ADD_NEW_CHAT;
    msg.username = username;
    msg.patientId = patientId.toInt();

    socket->write(Message::toBytes(msg));

    connect(socket,&QTcpSocket::readyRead,this,[this](){
        QByteArray ba = socket->readAll();
        Message msg = Message::fromBytes(ba);

        qDebug() << "服务器响应";
        msg.print();

        disconnect(socket, &QTcpSocket::readyRead, this, nullptr);

        receiveMessageConnect(socket,this);

        if(msg.type == MessageType::DOCTOR_ADD_NEW_CHAT_SUCCESS){
            QMessageBox:: information(0, QString("提示"),QString("成功添加病人好友!"));
        }
        else if(msg.type == MessageType::DOCTOR_ADD_NEW_CHAT_FAIL){
            QMessageBox:: information(0,QString("提示"),QString("添加失败( •̥́ ˍ •̀)请重新添加!"));
        }
    });

}

void DoctorAddNewChat::on_backBtn_clicked()
{
    receiveMessageDisconnect(socket,this);
    //    emit back();
    DoctorChatPreview* dcp=new DoctorChatPreview(socket,username);
    dcp->show();
    this->close();
}
