#include "patientchatpreview.h"
#include "ui_patientchatpreview.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "message.h"
#include "chat.h"
#include <uiStyle.h>
#include <QTimer>
#include <QDateTime>


PatientChatPreview::PatientChatPreview(QTcpSocket *socket, QString username, QWidget *parent)
    : QWidget(parent),
      ui(new Ui::PatientChatPreview),
      socket(socket),
      username(username)
{
    ui->setupUi(this);

    QTimer *timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,[=](){
       ui->timeLabel->setText(QDateTime::currentDateTime().toString("现在是yyyy年MM月dd日hh:mm:ss"));
    });
    timer->start(1000);

    ui->column->lower();
    setBtn(ui->returnBtn);
    setBottomTrans(ui->label);
    this->setStyleSheet("background-color:#F2F8FC");

    setColoumn(ui->column);
    setBottomTrans(ui->timeLabel);
    setBottomTrans(ui->welcomeLabel);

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

    //发送消息查询数据库
    Message msg;
    msg.username = this->username;
    msg.role=1;
    msg.type = MessageType::PATIENT_SEARCH_CHAT_LIST;
    socket->write(Message::toBytes(msg));

    qDebug() << "waiting for server to respond...";

    connect(socket,&QTcpSocket::readyRead,this,[=](){
       QByteArray jsonData=socket->readAll();

       QJsonDocument doc=QJsonDocument::fromJson(jsonData);

       disconnect(socket,&QTcpSocket::readyRead,this,nullptr)
;       if(!doc.isNull()&&doc.isObject()){
           QJsonObject jsonObj=doc.object();
           QJsonArray dataArray=jsonObj["data"].toArray();

           for(const QJsonValue &value:dataArray){
               QJsonObject chatObj=value.toObject();
               QString doctorName=chatObj["name"].toString();
               QString doctorUsername=chatObj["username"].toString();


               QListWidgetItem* item=new QListWidgetItem;
               item->setText("DoctorName:"+doctorName);
               item->setData(Qt::UserRole,doctorUsername);
               item->setData(Qt::UserRole+1,doctorName);
               ui->doctorList->addItem(item);

           }
       }
    });
}

PatientChatPreview::~PatientChatPreview()
{
    delete ui;
}

void PatientChatPreview::on_doctorList_itemClicked(QListWidgetItem *item)
{
    QString doctorUsername=item->data(Qt::UserRole).toString();
    QString doctorName = item->data(Qt::UserRole+1).toString();
    Chat *chat=new Chat(socket,username,doctorUsername,doctorName);
    connect(chat,&Chat::back,this,[this](){
        this->show();
    });
    chat->show();
    this->hide();
}

void PatientChatPreview::on_returnBtn_clicked()
{
    emit back();
    this->close();
}
