#include "doctorchatpreview.h"
#include "ui_doctorchatpreview.h"
#include "message.h"
#include "doctoraddnewchat.h"
#include "QMessageBox"
#include <QStandardItemModel>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTcpSocket>
#include "chat.h"
#include "doctorwd.h"
#include <uiStyle.h>

DoctorChatPreview::DoctorChatPreview(QTcpSocket *socket, QString username, QWidget *parent)
    : QWidget(parent),
      ui(new Ui::DoctorChatPreview),
      socket(socket),
      username(username)
{
    ui->setupUi(this);
    this->setStyleSheet("background-color:#F2F8FC;");
    setBtn(ui->returnBtn);
    setBtn(ui->addNewBtn);
    ui->label_2->lower();
    ui->label_2->setStyleSheet(
                "background-color:white;"
                "border-radius: 20px;"
                "border: 1px solid gray;");
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0,0,0,150));
    shadow->setOffset(3,3);
    ui->label_2->setGraphicsEffect(shadow);
    setBottomTrans(ui->label);

    //发送消息查询数据库
    Message msg;
    msg.username = this->username;
    msg.role=1;
    msg.type = MessageType::DOCTOR_SEARCH_CHAT_LIST;
    socket->write(Message::toBytes(msg));

    qDebug() << "waiting for server to respond...";

    connect(socket,&QTcpSocket::readyRead,this,[=](){
        QByteArray jsonData=socket->readAll();

        QJsonDocument doc=QJsonDocument::fromJson(jsonData);

        disconnect(socket,&QTcpSocket::readyRead,this,nullptr);
        receiveMessageConnect(socket,this);
        if(!doc.isNull()&&doc.isObject()){
            QJsonObject jsonObj=doc.object();
            QJsonArray dataArray=jsonObj["data"].toArray();

            for(const QJsonValue &value:dataArray){
                QJsonObject chatObj=value.toObject();
                QString patientName=chatObj["name"].toString();
                QString patientUsername=chatObj["username"].toString();
                QString patientId = chatObj["id"].toString();



                QListWidgetItem* item=new QListWidgetItem;
                item->setText("PatientId:"+patientId+"           PatientName:"+patientName);
                item->setData(Qt::UserRole,patientUsername);
                item->setData(Qt::UserRole+1,patientName);
                ui->patientList->addItem(item);
            }
        }
    });
}

DoctorChatPreview::~DoctorChatPreview()
{
    delete ui;
}


void DoctorChatPreview::on_returnBtn_clicked()
{
    receiveMessageDisconnect(socket,this);
//    emit back();
    DoctorWd* mainwd=new DoctorWd(socket,username);
    mainwd->show();
    this->close();
}

void DoctorChatPreview::on_addNewBtn_clicked()
{
    DoctorAddNewChat *doctorAddNewChat = new DoctorAddNewChat(socket,username);
//    connect(doctorAddNewChat,&DoctorAddNewChat::back,this,[this](){
//        this->show();
//        receiveMessageConnect(socket,this);
//    });
    doctorAddNewChat->show();
    receiveMessageDisconnect(socket,this);
    this->close();
}

void DoctorChatPreview::on_patientList_itemClicked(QListWidgetItem *item)
{
    QString patientUsername=item->data(Qt::UserRole).toString();
    Chat *chat=new Chat(socket,username,patientUsername,item->data(Qt::UserRole+1).toString());
    chat->show();
    connect(chat,&Chat::back,this,[this](){
        this->show();
    });
    this->hide();
    receiveMessageDisconnect(socket,this);
}
