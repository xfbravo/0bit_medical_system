#include "casepreview.h"
#include "ui_casepreview.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "case.h"
#include <QTimer>
#include <QDateTime>
#include <uiStyle.h>

CasePreview::CasePreview(QTcpSocket *socket,QString username,QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CasePreview)
{
    ui->setupUi(this);
    setRetuBtn(ui->returnBtn);
    setBtn(ui->returnBtn);
    setColoumn(ui->column);
    this->setStyleSheet("background-color:#F2F8FC");

    this->setWindowTitle("查看病例和处方");
    this->socket=socket;
    this->username=username;
    ui->column->lower();
    QTimer *timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,[=](){
        ui->timeLabel->setText(QDateTime::currentDateTime().toString("现在是yyyy年MM月dd日hh:mm:ss"));
    });
    timer->start(1000);

    ui->welcomeLabel->setStyleSheet("background:transparent");
    ui->timeLabel->setStyleSheet("background:transparent");


    Message msg;
    msg.username=username;
    msg.role=0;
    msg.type=MessageType::PATIENT_CASE_SEARCH;

    socket->write(Message::toBytes(msg));

    qDebug() << "waiting for server to respond...";

    connect(socket,&QTcpSocket::readyRead,this,[=](){
        qDebug() << "------------------";
        QByteArray jsonData=socket->readAll();

        QJsonDocument doc=QJsonDocument::fromJson(jsonData);

        disconnect(socket,&QTcpSocket::readyRead,this,nullptr);
        if(!doc.isNull()&&doc.isObject()){
            QJsonObject jsonObj=doc.object();
            QJsonArray dataArray=jsonObj["data"].toArray();

            for(const QJsonValue &value:dataArray){
                QJsonObject caseObj=value.toObject();
                QString caseId=caseObj["caseId"].toString();
                QString doctorName=caseObj["doctorName"].toString();
                QString diagnose=caseObj["diagnose"].toString();
                QString diagnoseTime=caseObj["diagnoseYear"].toString()+"/"+caseObj["diagnoseMonth"].toString()+"/"+caseObj["diagnoseDay"].toString();
                QString medicine = caseObj["medicine"].toString();
                QString zhuyuanTime =caseObj["zhuyuanTime"].toString();
                QString wardId=caseObj["zhuyuanWard"].toString();
                qDebug() << caseId << doctorName << diagnose << diagnoseTime << medicine;

                QListWidgetItem* item=new QListWidgetItem;
                item->setText("caseId:"+caseId+", doctorName: "+doctorName+", diagnoseTime: "+diagnoseTime);
                item->setData(Qt::UserRole,caseId);
                item->setData(Qt::UserRole+1,doctorName);
                item->setData(Qt::UserRole+2,diagnoseTime);
                item->setData(Qt::UserRole+3,diagnose);
                item->setData(Qt::UserRole+4,medicine);
                item->setData(Qt::UserRole+5,zhuyuanTime);
                item->setData(Qt::UserRole+6,wardId);

                ui->doctorList->addItem(item);


            }
        }
    });

}

CasePreview::~CasePreview()
{
    delete ui;
}

void CasePreview::on_doctorList_itemClicked(QListWidgetItem *item)
{
    Case *c=new Case(item,nullptr);
    c->show();
    this->hide();
    connect(c,&Case::back,this,[=](){
        this->show();
    });
}

void CasePreview::on_returnBtn_clicked()
{
    emit back();
    this->close();
}
