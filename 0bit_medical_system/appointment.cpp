#include "appointment.h"
#include "ui_appointment.h"
#include "message.h"
#include <QMessageBox>
#include <QDebug>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QTimer>
#include <QDateTime>
#include <uiStyle.h>
#include <appointmenthistory.h>

Appointment::Appointment(QTcpSocket *socket,QString username,QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Appointment)
{
    ui->setupUi(this);

    setBtn(ui->returnBtn);
    setBtn(ui->searchBtn);
    setBtn(ui->confirmBtn);
    setBtn(ui->selectBtn);
    setRetuBtn(ui->returnBtn);
    setBottomTrans(ui->timeLabel);
    setBottomTrans(ui->welcomeLabel);
    ui->WhiteBackground->lower();
    ui->WhiteBackground->setStyleSheet(
                "background-color:white;"
                "border-radius: 20px;"
                "border: 1px solid gray;");
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0,0,0,150));
    shadow->setOffset(3,3);
    ui->WhiteBackground->setGraphicsEffect(shadow);
    setBottomTrans(ui->label);
    setBottomTrans(ui->label_2);
    setBottomTrans(ui->label_3);
    setBottomTrans(ui->label_3);
    setBottomTrans(ui->label_4);
    setBottomTrans(ui->label_5);
    setBottomTrans(ui->label_6);
    setBottomTrans(ui->label_7);
    setInput(ui->year);
    setInput(ui->month);
    setInput(ui->day);
    setInput(ui->hour);
    ui->departmentSelect->setStyleSheet(
                "QComboBox {"
                "    background-color: #99DBEF;"
                "    color: black;"
                "    border: 2px solid #003366;"
                "    border-radius: 8px;"
                "    padding: 6px 12px;"
                "}"
                "QComboBox:hover {"
                "    background-color: #4DA6FF;"
                "}"
                "QComboBox::drop-down {"
                "    subcontrol-origin: padding;"
                "    subcontrol-position: top right;"
                "    width: 20px;"
                "    border-left: 1px solid #003366;"
                "    border-top-right-radius: 6px;"
                "    border-bottom-right-radius: 6px;"
                "}"
                "QComboBox::down-arrow {"
                "    image: url(:/pic/arrow.png);"
                "    width: 20px;"
                "    height: 20px;"
                "}"
                "QComboBox QAbstractItemView {"
                "    border: 1px solid #003366;"
                "    selection-background-color: #4DA6FF;"
                "    selection-color: white;"
                "}"
                );


    this->socket=socket;
    this->username=username;
    QStringList departments = {
        "请选择科室",
        "心内科", "呼吸内科", "消化内科", "内分泌科", "神经内科", "肾内科", "血液科",
        "肿瘤科", "风湿免疫科", "感染病科", "普外科", "骨科", "神经外科", "泌尿外科",
        "胸外科", "心外科", "乳腺外科", "妇产科", "整形外科", "妇科", "产科", "儿科",
        "皮肤科", "眼科", "耳鼻喉科", "口腔科", "精神科", "心理科", "急诊科", "疼痛科",
        "老年病科", "康复科", "中医科", "麻醉科", "介入科", "放疗科", "核医学科",
        "高压氧科", "变态反应科", "营养科", "影像科", "检验科", "病理科", "输血科"
    };
    ui->departmentSelect->addItems(departments);
    //select department
    connect(ui->departmentSelect,QOverload<int>::of(&QComboBox::currentIndexChanged),this,&Appointment::onDepartmentChanged);
    connect(ui->doctorList,&QListWidget::itemDoubleClicked,this,&Appointment::on_confirmBtn_clicked);
    connect(ui->confirmBtn,&QPushButton::clicked,this,[=](){
        QListWidgetItem *item=ui->doctorList->currentItem();
        Message msg;
        msg.username=username;
        msg.receiver_username=item->data(Qt::UserRole).toString();
        msg.appointmentYear=item->data(Qt::UserRole+1).toInt();
        msg.appointmentMonth=item->data(Qt::UserRole+2).toInt();
        msg.appointmentDay=item->data(Qt::UserRole+3).toInt();
        msg.appointmentHour=item->data(Qt::UserRole+4).toInt();
        msg.type=MessageType::APPOINTMENT_CREATE;
        socket->write(Message::toBytes(msg));
        QMessageBox::information(0,QString("提示"),QString("预约成功!"));
    });
    this->setStyleSheet("background-color:#F2F8FC");
    QTimer *timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,[=](){
        ui->timeLabel->setText(QDateTime::currentDateTime().toString("现在是yyyy年MM月dd日hh:mm:ss"));
    });
    timer->start(1000);

    setColoumn(ui->column);
}

Appointment::~Appointment()
{
    delete ui;
}

void Appointment::onDepartmentChanged(int index)
{
    // 根据选择的科室更新医生列表
    this->department = ui->departmentSelect->itemText(index);
}
void Appointment::on_selectBtn_clicked()
{
    ui->doctorList->clear();
    int appointmentYear=ui->year->text().toInt();
    int appointmentMonth=ui->month->text().toInt();
    int appointmentDay=ui->day->text().toInt();
    int appointmentHour=ui->hour->text().toInt();
    Message msg;
    msg.appointmentYear=appointmentYear;
    msg.appointmentMonth=appointmentMonth;
    msg.appointmentDay=appointmentDay;
    msg.appointmentHour=appointmentHour;
    msg.department=this->department;
    msg.type=MessageType::AVAILABLE_DOCTOR_SEARCH;
    socket->write(Message::toBytes(msg));
    qDebug()<< "waiting for server to respond...";

    connect(socket,&QTcpSocket::readyRead,this,[=](){
        QByteArray jsonData=socket->readAll();

        QJsonDocument doc=QJsonDocument::fromJson(jsonData);

        disconnect(socket,&QTcpSocket::readyRead,this,nullptr);
        if(!doc.isNull()&&doc.isObject()){
            QJsonObject jsonObj=doc.object();
            QJsonArray dataArray=jsonObj["data"].toArray();

            for(const QJsonValue &value:dataArray){
                QJsonObject doctorObj=value.toObject();
                QString username=doctorObj["username"].toString();
                QString doctorName=doctorObj["doctorName"].toString();


                QListWidgetItem* item=new QListWidgetItem;

                item->setText("doctorName: "+doctorName);
                item->setData(Qt::UserRole,username);
                item->setData(Qt::UserRole+1,appointmentYear);
                item->setData(Qt::UserRole+2,appointmentMonth);
                item->setData(Qt::UserRole+3,appointmentDay);
                item->setData(Qt::UserRole+4,appointmentHour);
                ui->doctorList->addItem(item);


            }
        }else{
            ui->doctorList->clear();
        }
    });
}

void Appointment::on_confirmBtn_clicked(QListWidgetItem* item){
    Message msg;
    msg.username=username;
    msg.receiver_username=item->data(Qt::UserRole).toString();
    msg.appointmentYear=item->data(Qt::UserRole+1).toInt();
    msg.appointmentMonth=item->data(Qt::UserRole+2).toInt();
    msg.appointmentDay=item->data(Qt::UserRole+3).toInt();
    msg.appointmentHour = item->data(Qt::UserRole+4).toInt();
    msg.type=MessageType::APPOINTMENT_CREATE;
    socket->write(Message::toBytes(msg));
    QMessageBox::information(0,QString("提示"),QString("预约成功"));

}

void Appointment::on_returnBtn_clicked()
{
    emit back();
    this->hide();
}

void Appointment::on_searchBtn_clicked()
{
    AppointmentHistory *Ah = new AppointmentHistory(socket,username);
    connect(Ah,&AppointmentHistory::back,this,[this](){

        this->show();

    });
    this->hide();
    Ah->show();

}
