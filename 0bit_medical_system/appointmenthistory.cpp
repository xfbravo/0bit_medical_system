#include "appointmenthistory.h"
#include "ui_appointmenthistory.h"
#include "message.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <uiStyle.h>

AppointmentHistory::AppointmentHistory(QTcpSocket *socket,QString usernmae,QWidget *parent) :
    QWidget(parent),
    ui(new Ui::AppointmentHistory)
{
    ui->setupUi(this);
    this->setWindowTitle("历史预约记录");

    this->setStyleSheet("background-color:#F2F8FC");

    setBtn(ui->returnBtn);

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



    Message msg;
    msg.username=usernmae;
    msg.role=0;
    msg.type=MessageType::PATIENT_SEARCH_APPOINTMENT;
    socket->write(Message::toBytes(msg));

    connect(socket,&QTcpSocket::readyRead,this,[=](){
        QByteArray jsonData = socket->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(jsonData);
        disconnect(socket,&QTcpSocket::readyRead,this,nullptr);
        //        receiveMessageConnect(socket,this);
        if (!doc.isNull() && doc.isObject()) {
            QJsonObject jsonObj = doc.object();
            QJsonArray dataArray = jsonObj["data"].toArray();
            for(const QJsonValue &value : dataArray){
                QJsonObject appointmentObj = value.toObject();
                QString name = appointmentObj["name"].toString();
                QString department = appointmentObj["department"].toString();
                QString year = appointmentObj["year"].toString();
                QString month = appointmentObj["month"].toString();
                QString day = appointmentObj["day"].toString();
                QString hour = appointmentObj["hour"].toString();
                QString date = year + "年" + month + "月" + day + "日" + hour +":00";
                // 写入ui
                ui->appointmentHistoryList->addItem(date+"\n"+"医生:"+name+",    科室:"+department);

            }
        }
    });
}

AppointmentHistory::~AppointmentHistory()
{
    delete ui;
}

void AppointmentHistory::on_returnBtn_clicked()
{
    emit back();
    this->close();
}
