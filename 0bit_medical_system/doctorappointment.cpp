#include "doctorappointment.h"
#include "ui_doctorappointment.h"
#include "message.h"
#include "QMessageBox"
#include <QStandardItemModel>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTcpSocket>
#include <QTimer>
#include <QDateTime>
#include <uiStyle.h>


doctorappointment::doctorappointment(QTcpSocket *socket, QString username, QWidget *parent)
    : QWidget(parent),
      ui(new Ui::doctorappointment),
      socket(socket),
      username(username)
{
    ui->setupUi(this);

    setRetuBtn(ui->returnBtn);
    setBtn(ui->returnBtn);
    ui->viewAppointment->setStyleSheet(
                "QTableView {"
                "    border: 1px solid #003366;"
                "    gridline-color: #003366;"
                "    selection-background-color: #4DA6FF;"
                "    selection-color: white;"
                "    background-color: #E6F7FF;"
                "    alternate-background-color: #CCEEFF;"
                "}"
                "QHeaderView::section {"
                "    background-color: #99DBEF;"
                "    color: black;"
                "    padding: 4px;"
                "    border: 1px solid #003366;"
                "}"

                );
    QTimer *timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,[=](){
        ui->timeLabel->setText(QDateTime::currentDateTime().toString("现在是yyyy年MM月dd日hh:mm:ss"));
    });
    timer->start(1000);
    this->setStyleSheet("background-color:#F2F8FC");
    QStandardItemModel *model = new QStandardItemModel;
    this->ui->viewAppointment->setModel(model);
    model->setHorizontalHeaderItem(0, new QStandardItem("姓名"));
    model->setHorizontalHeaderItem(1, new QStandardItem("性别"));
    model->setHorizontalHeaderItem(2, new QStandardItem("年龄"));
    model->setHorizontalHeaderItem(3, new QStandardItem("预约时间"));
    this->ui->viewAppointment->setColumnWidth(3,480);

    ui->timeLabel->setStyleSheet("background: transparent;");
    ui->welcomeLabel->setStyleSheet("background:transparent");
    ui->column->lower();
    QPixmap pix2(":/pic/blue1.jpg");
    ui->column->setPixmap(pix2.scaled(
                              ui->column->size(),
                              Qt::IgnoreAspectRatio,
                              Qt::SmoothTransformation
                              ));


    //发送消息查询数据库
    Message msg;
    msg.username = this->username;
    msg.type = MessageType::VIEW_APPOINTMENT;
    socket->write(Message::toBytes(msg));

    connect(socket,&QTcpSocket::readyRead,this,[=](){
        QByteArray jsonData = socket->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(jsonData);
        disconnect(socket,&QTcpSocket::readyRead,this,nullptr);
        receiveMessageConnect(socket,this);
        if (!doc.isNull() && doc.isObject()) {
            QJsonObject jsonObj = doc.object();
            QJsonArray dataArray = jsonObj["data"].toArray();
            int i = 0;
            for(const QJsonValue &value : dataArray){
                QJsonObject appointmentObj = value.toObject();
                QString name = appointmentObj["patientname"].toString();
                QString sex = appointmentObj["patientgender"].toString();
                QString age = appointmentObj["patientage"].toString();
                QString year = appointmentObj["year"].toString();
                QString month = appointmentObj["month"].toString();
                QString day = appointmentObj["day"].toString();
                QString hour = appointmentObj["hour"].toString();
                QString date = year + "年" + month + "月" + day + "日" + hour +":00";
                // 写入ui
                model->setItem(i, 0, new QStandardItem( name ) );
                model->setItem(i, 1, new QStandardItem( sex ) );
                model->setItem(i, 2, new QStandardItem( age ) );
                model->setItem(i, 3, new QStandardItem( date ) );
                i += 1;
            }
        }
    });
}

doctorappointment::~doctorappointment()
{
    delete ui;
}


void doctorappointment::on_returnBtn_clicked()
{
    receiveMessageDisconnect(socket,this);
    emit back();
    this->close();
}
