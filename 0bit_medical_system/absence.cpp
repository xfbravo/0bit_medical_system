#include "absence.h"
#include "ui_absence.h"
#include "message.h"
#include <QDebug>
#include <QMessageBox>
#include <QTimer>
#include <QDateTime>
#include <QGraphicsDropShadowEffect>
#include <uiStyle.h>

Absence::Absence(QTcpSocket* socket,QString username,QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Absence)
{
    ui->setupUi(this);

    ui->whiteBackground2->lower();
    ui->whiteBackground2->setStyleSheet(
                "background-color:white;"
                "border-radius: 20px;"
                "border: 1px solid gray;");
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0,0,0,150));
    shadow->setOffset(3,3);
    ui->whiteBackground2->setGraphicsEffect(shadow);

    ui->whiteBackground->lower();
    ui->whiteBackground->setStyleSheet(
                "background-color:white;"
                "border-radius: 20px;"
                "border: 1px solid gray;");
    QGraphicsDropShadowEffect *shadow1 = new QGraphicsDropShadowEffect(this);
    shadow1->setBlurRadius(15);
    shadow1->setColor(QColor(0,0,0,150));
    shadow1->setOffset(3,3);
    ui->whiteBackground->setGraphicsEffect(shadow1);



    receiveMessageConnect(socket,this);
    this->setWindowTitle("请假");
    this->socket=socket;
    this->username=username;
    this->setStyleSheet("background-color:#F2F8FC");
    QTimer *timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,[=](){
        ui->timeLabel->setText(QDateTime::currentDateTime().toString("现在是yyyy年MM月dd日hh:mm:ss"));
        ui->timeLabel_2->setText(QDateTime::currentDateTime().toString("现在是yyyy年MM月dd日hh:mm:ss"));
    });
    timer->start(1000);


    ui->label->setStyleSheet("background:transparent;");
    ui->label_2->setStyleSheet("background:transparent;");
    ui->label_3->setStyleSheet("background:transparent;");
    ui->label_4->setStyleSheet("background:transparent;");
    ui->label_5->setStyleSheet("background:transparent;");
    ui->label_8->setStyleSheet("background:transparent;");

    setBtn(ui->commitBtn);
    setBtn(ui->viewHistoryBtn);
    setBtn(ui->returnBtn);
    setInput(ui->year);
    setInput(ui->month);
    setInput(ui->day);
    setColoumn(ui->column);
    setRetuBtn(ui->returnBtn);
    setBottomTrans(ui->welcomeLabel);
    setBottomTrans(ui->timeLabel_2);


}

Absence::~Absence()
{
    delete ui;
}

void Absence::on_commitBtn_clicked()
{
    receiveMessageDisconnect(socket,this);
    int absenceYear=ui->year->text().toInt();
    int absenceMonth=ui->month->text().toInt();
    int absenceDay=ui->day->text().toInt();
    QString reason=ui->reason->toPlainText();
    Message msg;
    msg.absenceYear=absenceYear;
    msg.absenceMonth=absenceMonth;
    msg.absenceDay=absenceDay;
    msg.absenceReason=reason;
    msg.username=username;
    msg.role=1;
    msg.type=MessageType::DOCTOR_ABSENCE_REQUEST;
    socket->write(Message::toBytes(msg));
    qDebug()<<"waiting for server to respond";
    msg.print();

    connect(socket,&QTcpSocket::readyRead,this,[this](){
        QByteArray resp=socket->readAll();
        Message msg=Message::fromBytes(resp);
        qDebug()<<"server response:";
        msg.print();
        disconnect(socket,&QTcpSocket::readyRead,this,nullptr);
        receiveMessageConnect(socket,this);
        if(msg.type==MessageType::DOCTOR_ABSENCE_REQUEST_RESULT_SUCCESS){
            QMessageBox::information(0,QString("提示"),QString("请假成功，点击返回主界面！"));
            receiveMessageDisconnect(socket,this);
            this->close();
            emit back();
        }else if(msg.type==MessageType::DOCTOR_ABSENCE_REQUEST_RESULT_FAILED){
            QMessageBox::information(0,QString("提示"),QString("请假失败，该天已有请假记录！"));
        }
    });
}

void Absence::on_returnBtn_clicked()
{
    receiveMessageDisconnect(socket,this);
    emit back();
    this->close();
}

void Absence::on_checkinBtn_clicked()
{
    receiveMessageDisconnect(socket,this);
    Message msg;
    msg.username = username;
    msg.type = MessageType::CHECK_IN_REQUEST;

    socket->write(Message::toBytes(msg));

    connect(socket,&QTcpSocket::readyRead,this,[this](){
        QByteArray ba = socket->readAll();
        Message resp = Message::fromBytes(ba);
        disconnect(socket,&QTcpSocket::readyRead,this,nullptr);
        receiveMessageConnect(socket,this);
        if(resp.type == MessageType::CHECK_IN_SUCCESS){
            QMessageBox::information(0,QString("提示"),QString("打卡成功!"));
        }else{
            QMessageBox::information(0,QString("提示"),QString("打卡失败!"));
        }

    });
}



void Absence::on_viewHistoryBtn_clicked()
{
    receiveMessageDisconnect(socket,this);
    Message msg;
    msg.username = username;
    msg.type = MessageType::VIEW_CHECK_IN_HISTORY;

    socket->write(Message::toBytes(msg));

    connect(socket,&QTcpSocket::readyRead,this,[this](){
        QByteArray jsonData=socket->readAll();

        QJsonDocument doc=QJsonDocument::fromJson(jsonData);

        disconnect(socket,&QTcpSocket::readyRead,this,nullptr);
        receiveMessageConnect(socket,this);
        if(!doc.isNull()&&doc.isObject()){
            ui->historyInfo->clear();
            QJsonObject jsonObj=doc.object();
            QJsonArray dataArray=jsonObj["data"].toArray();

            for(const QJsonValue &value:dataArray){
                QJsonObject check_in_Obj=value.toObject();
                QString time=check_in_Obj["time"].toString();

                QListWidgetItem* item=new QListWidgetItem;
                item->setText("打卡时间："+time+"---打卡成功---");

                ui->historyInfo->addItem(item);
            }
        }
    });

}
