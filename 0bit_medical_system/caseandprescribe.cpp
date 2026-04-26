#include "caseandprescribe.h"
#include "ui_caseandprescribe.h"
#include "message.h"
#include "QMessageBox"
#include <uiStyle.h>
caseandprescribe::caseandprescribe(QTcpSocket *socket, QString username, QWidget *parent)
    : QWidget(parent),
      ui(new Ui::caseandprescribe),
      socket(socket),
      username(username)
{
    ui->setupUi(this);

    setRetuBtn(ui->returnBtn);
        setBtn(ui->returnBtn);
        setBtn(ui->uploadcaseandprescribeBtn);
        setInput(ui->yearInput);
        setInput(ui->monthInput);
        setInput(ui->dayInput);
        setInput(ui->zhuyuanTime);
        setInput(ui->zhuyuanWard);
        setInput(ui->patientidinput);
        ui->WhiteWindow->lower();
        ui->WhiteWindow->setStyleSheet(
                    "background-color:white;"
                    "border-radius: 20px;"
                    "border: 1px solid gray;");
        QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
        shadow->setBlurRadius(15);
        shadow->setColor(QColor(0,0,0,150));
        shadow->setOffset(3,3);
        ui->WhiteWindow->setGraphicsEffect(shadow);
        setBottomTrans(ui->label);
        setBottomTrans(ui->label_2);
        setBottomTrans(ui->label_3);
        setBottomTrans(ui->label_4);
        setBottomTrans(ui->label_5);
        setBottomTrans(ui->label_6);
        setBottomTrans(ui->label_7);
        setBottomTrans(ui->label_8);
        setBottomTrans(ui->label_9);
        setBottomTrans(ui->label_10);
        setBottomTrans(ui->patientLable);


    this->setStyleSheet("background-color:#F2F8FC");
    receiveMessageConnect(socket,this);
}

caseandprescribe::~caseandprescribe()
{
    delete ui;
}

void caseandprescribe::on_uploadcaseadndprescribeBtn_clicked()
{

}

void caseandprescribe::on_returnBtn_clicked()
{
    receiveMessageDisconnect(socket,this);
    emit back();
    this->close();
}

void caseandprescribe::on_uploadcaseandprescribeBtn_clicked()
{
    receiveMessageDisconnect(socket,this);
    QString username = this->username;
    QString diagnose = ui->diagnoseInput->toPlainText();
    QString medicine = ui->medicineInput->toPlainText();
    int patientId = ui->patientidinput->text().toInt();
    QString zhuyuanTime = ui->zhuyuanTime->text();
    QString zhuyuanWard = ui->zhuyuanWard->text();
    int year = ui->yearInput->text().toInt();
    int month = ui->monthInput->text().toInt();
    int day = ui->dayInput->text().toInt();

    Message msg;
    msg.type = MessageType::CHANGE_CASE_PRE;
    msg.username = username;
    msg.diagnose = diagnose;
    msg.medicine = medicine;
    msg.patientId = patientId;
    msg.zhuyuanTime = zhuyuanTime;
    msg.zhuyuanWard = zhuyuanWard;
    msg.diagnoseyear = year;
    msg.diagnosemonth = month;
    msg.diagnoseday = day;

    socket->write(Message::toBytes(msg));

    connect(socket,&QTcpSocket::readyRead,this,[this](){
        QByteArray ba = socket->readAll();
        Message msg = Message::fromBytes(ba);

        qDebug() << "服务器响应";
        msg.print();

        disconnect(socket, &QTcpSocket::readyRead, this, nullptr);
        receiveMessageConnect(socket,this);

        if(msg.type == MessageType::CHANGE_CASE_PRE_SUCCESS){
            QMessageBox:: information(0, QString("提示"),QString("成功发布病例处方!"));
        }
        else if(msg.type == MessageType::CHANGE_CASE_PRE_FAILED){
            QMessageBox:: information(0,QString("提示"),QString("发布失败!请重新发布!"));
        }
    });
}
