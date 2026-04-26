#include "case.h"
#include "ui_case.h"
#include "message.h"
#include <QListWidget>
#include <QtDebug>
#include <QTimer>
#include <QDateTime>
#include <uiStyle.h>
#include <QGraphicsDropShadowEffect>

Case::Case(QListWidgetItem *item,QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Case)
{
    ui->setupUi(this);

    QTimer *timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,[=](){
       ui->timeLabel->setText(QDateTime::currentDateTime().toString("现在是yyyy年MM月dd日hh:mm:ss"));
    });
    timer->start(1000);

    setBottomTrans(ui->label);
    setBottomTrans(ui->label_2);
    setBottomTrans(ui->label_3);
    setBottomTrans(ui->label_4);
    setBottomTrans(ui->label_5);
    setBottomTrans(ui->label_6);
    setBottomTrans(ui->label_7);
    setBottomTrans(ui->label_8);
    setBottomTrans(ui->wardId);
    setBottomTrans(ui->zhuyuanTime);
    setBottomTrans(ui->welcomeLabel);
    setBottomTrans(ui->timeLabel);
    setBottomTrans(ui->caseID);
    setBottomTrans(ui->diagnoseTime);
    setBottomTrans(ui->doctorName);



    ui->column->lower();
    ui->label_9->lower();
    ui->label_9->setStyleSheet(
                "background-color:white;"
                "border-radius: 20px;"
                "border: 1px solid gray;");
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0,0,0,150));
    shadow->setOffset(3,3);
    ui->label_9->setGraphicsEffect(shadow);

    setColoumn(ui->column);
    setBtn(ui->returnBtn);
    setRetuBtn(ui->returnBtn);

    this->setWindowTitle("病例");
    ui->caseID->setText(item->data(Qt::UserRole).toString());
    ui->doctorName->setText(item->data(Qt::UserRole+1).toString());
    ui->diagnoseTime->setText(item->data(Qt::UserRole+2).toString());
    ui->diagnose->setPlainText(item->data(Qt::UserRole+3).toString());
    ui->medicine->setPlainText(item->data(Qt::UserRole+4).toString());
    ui->zhuyuanTime->setText(item->data(Qt::UserRole+5).toString());
    ui->wardId->setText(item->data(Qt::UserRole+6).toString());
    this->setStyleSheet("background-color:#F2F8FC");
//    this->socket=socket;
//    this->username=username;

//    Message msg;
//    msg.username=username;
//    msg.role=0;
//    msg.type=MessageType::PATIENT_CASE_SEARCH;
//    socket->write(Message::toBytes(msg));

//    qDebug() << "waiting for server to respond...";

//    connect(socket,&QTcpSocket::readyRead,this,[=](){
//       QByteArray resp=socket->readAll();
//       Message msg=Message::fromBytes(resp);
//       qDebug() << "server response:";
//       msg.print();

//       disconnect(socket,&QTcpSocket::readyRead,this,nullptr);

//       if(msg.type==MessageType::PATIENT_CASE_RET_SUCCESS){
//           QString caseId;
//       }

//    });

}

Case::~Case()
{
    delete ui;
}

void Case::on_returnBtn_clicked()
{
    emit back();
    this->close();
}
