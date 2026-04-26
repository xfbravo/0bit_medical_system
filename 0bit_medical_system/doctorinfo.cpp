#include "doctorinfo.h"
#include "ui_doctorinfo.h"
#include "message.h"
#include <QDebug>
#include <QMessageBox>
#include <QGraphicsDropShadowEffect>
#include <QTimer>
#include <QDateTime>
#include <uiStyle.h>

DoctorInfo::DoctorInfo(QTcpSocket* socket,QString username,QWidget *parent) :
    QWidget(parent),
    ui(new Ui::DoctorInfo)
{
    ui->setupUi(this);
    QTimer *timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,[=](){
        ui->timeLabel->setText(QDateTime::currentDateTime().toString("现在是yyyy年MM月dd日hh:mm:ss"));
    });
    timer->start(1000);

    setBtn(ui->returnBtn);
    setBtn(ui->saveBtn);
    setInput(ui->workID);
    setInput(ui->department);
    setInput(ui->name);
    setInput(ui->morningStartTime);
    setInput(ui->morningEndTime);
    setInput(ui->afterEndTime);
    setInput(ui->afternoonStartTime);
    setColoumn(ui->column);

    this->setWindowTitle("个人信息");
    this->username=username;
    this->socket=socket;
    ui->addPhotoBtn->setStyleSheet(
                "QPushButton {"
                "    border: 2px dashed gray;"
                "    border-radius: 10px;"
                "    background-color: #f9f9f9;"
                "    color: gray;"
                "    font: bold 14px;"
                "}"
                "QPushButton:hover {"
                "    background-color: #e6f7ff;"
                "    border-color: #409EFF;"
                "    color: #409EFF;"
                "}"
                );
    ui->addPhotoBtn->setText("点击添加照片+");
    this->setStyleSheet("background-color:#F2F8FC");

    ui->whiteBackground->lower();
    ui->whiteBackground->setStyleSheet(
                "background-color:white;"
                "border-radius: 40px;"
                "border: 1px solid gray;");

    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0,0,0,150));
    shadow->setOffset(3,3);
    ui->whiteBackground->setGraphicsEffect(shadow);

    QPixmap pix(":/pic/docinfopic.jpg");
    ui->docpic->setPixmap(pix.scaled(
                              ui->docpic->size(),
                              Qt::IgnoreAspectRatio,
                              Qt::SmoothTransformation
                              ));
    ui->docpic->setAlignment(Qt::AlignCenter);
    ui->docpic->lower();

    ui->label_2->setStyleSheet("background:transparent;");
    ui->label_3->setStyleSheet("background:transparent;");
    ui->label_4->setStyleSheet("background:transparent;");
    ui->label_5->setStyleSheet("background:transparent;");
    ui->label_6->setStyleSheet("background:transparent;");
    ui->label_7->setStyleSheet("background:transparent;");
    ui->label->setStyleSheet("background:transparent;");
    ui->label_8->setStyleSheet("background:transparent;");
    ui->label_9->setStyleSheet("background:transparent;");
    ui->label_11->setStyleSheet("background:transparent;");

    ui->welcomeLabel->setStyleSheet("background:transparent;");
    ui->timeLabel->setStyleSheet("background:transparent;");

    ui->column->lower();

    Message msg;
    msg.username=username;
    msg.role=1;
    msg.type=MessageType::SEARCH_DOCTOR_INFO;
    socket->write(Message::toBytes(msg));
    qDebug()<< "wait for sever to respond...";

    connect(socket,&QTcpSocket::readyRead,this,[=](){
        QByteArray resp = this->socket->readAll();
        Message msg = Message::fromBytes(resp);
        msg.print();
        qDebug()<<"server respond:";
        if (msg.type==MessageType::SEARCH_DOCTOR_INFO_SUCCESS){
            disconnect(this->socket, &QTcpSocket::readyRead, this, nullptr);
            receiveMessageConnect(socket,this);
            ui->workID->setText(QString::number(msg.doctorId));
            ui->department->setText(msg.department);
            ui->name->setText(msg.name);
            ui->morningStartTime->setText(QString::number(msg.mornStartTime));
            ui->morningEndTime->setText(QString::number(msg.mornEndTime));
            ui->afternoonStartTime->setText(QString::number(msg.aftnStartTime));
            ui->afterEndTime->setText(QString::number(msg.aftnEndTime));
            if(!msg.imgPath.isEmpty()){
                ui->addPhotoBtn->setStyleSheet(
                            QString("QPushButton {"
                                    "border: none;"
                                    "background-image: url(%1);"
                                    "background-repeat: no-repeat;"
                                    "background-position: center;"
                                    "background-size: contain;"
                                    "}").arg(msg.imgPath)
                            );
                ui->addPhotoBtn->setText("");
            }
        }else if(msg.type==MessageType::RECEIVE_MESSAGE){
            QByteArray resp=socket->readAll();
            Message msg=Message::fromBytes(resp);
            if(msg.type==MessageType::RECEIVE_MESSAGE){
                QMessageBox::information(0,QString("Hint"),QString("你收到一条消息"));
            }
        }
    });


}

DoctorInfo::~DoctorInfo()
{
    delete ui;
}

void DoctorInfo::on_saveBtn_clicked()
{
    receiveMessageDisconnect(socket,this);
    int doctorID=ui->workID->text().toInt();
    QString department = ui->department->text();
    QStringList departments = {
        "请选择科室",
        "心内科", "呼吸内科", "消化内科", "内分泌科", "神经内科", "肾内科", "血液科",
        "肿瘤科", "风湿免疫科", "感染病科", "普外科", "骨科", "神经外科", "泌尿外科",
        "胸外科", "心外科", "乳腺外科", "妇产科", "整形外科", "妇科", "产科", "儿科",
        "皮肤科", "眼科", "耳鼻喉科", "口腔科", "精神科", "心理科", "急诊科", "疼痛科",
        "老年病科", "康复科", "中医科", "麻醉科", "介入科", "放疗科", "核医学科",
        "高压氧科", "变态反应科", "营养科", "影像科", "检验科", "病理科", "输血科"
    };
    QString name = ui->name->text();
    int morningStartTime=ui->morningStartTime->text().toInt();
    int morningEndTime=ui->morningEndTime->text().toInt();
    int afternoonStartTime=ui->afternoonStartTime->text().toInt();
    int afternoonEndTime=ui->afterEndTime->text().toInt();
    if(!departments.contains(department)){
        QMessageBox::information(0,QString("错误！"),QString("请输入正确的科室名！"));
    }else if(morningStartTime>12 ||morningEndTime>12||morningStartTime<0||morningEndTime<0){
        QMessageBox::information(0,QString("错误！"),QString("上午上班和下班时间必须在0到12之间！"));
    }else if(afternoonStartTime<12||afternoonStartTime>24||afternoonEndTime<12||afternoonEndTime>24){
        QMessageBox::information(0,QString("错误！"),QString("下午上班和下班时间必须在12到24之间！"));
    }else{
        Message msg;
        msg.username=username;
        msg.role=1;
        msg.doctorId=doctorID;
        msg.department=department;
        msg.name=name;
        msg.mornStartTime=morningStartTime;
        msg.mornEndTime=morningEndTime;
        msg.aftnStartTime=afternoonStartTime;
        msg.aftnEndTime=afternoonEndTime;
        msg.type=MessageType::CHANGE_INFO_DOCTOR;
        socket->write(Message::toBytes(msg));
    }


    //observe response from server
    connect(socket,&QTcpSocket::readyRead,this,[this](){
        receiveMessageDisconnect(socket,this);
        QByteArray resp=socket->readAll();
        Message msg=Message::fromBytes(resp);
        qDebug()<<"server respond:";
        msg.print();
        disconnect(this->socket, &QTcpSocket::readyRead, this, nullptr);

        if(msg.type==MessageType::CHANGE_INFO_DOCTOR_SUCCESS){
            QMessageBox::information(0,QString("提示"),QString("编辑成功"));
        }else if(msg.type==MessageType::CHANGE_INFO_DOCTOR_FAILED){
            QMessageBox::information(0,QString("提示"),QString("编辑失败"));
        }

        receiveMessageConnect(socket,this);
    });
}

void DoctorInfo::on_returnBtn_clicked()
{
    receiveMessageDisconnect(socket,this);
    emit back();
    this->close();
}

void DoctorInfo::on_addPhotoBtn_clicked()
{
    imagePath = QFileDialog::getOpenFileName(this,"Select Your Photo","Images (*.png *.jpg *.jpeg *.bmp)");
    if(!imagePath.isEmpty()){
        ui->addPhotoBtn->setStyleSheet(
                    QString("QPushButton {"
                            "border: none;"
                            "background-image: url(%1);"
                            "background-repeat: no-repeat;"
                            "background-position: center;"
                            "background-size: contain;"
                            "}").arg(imagePath)
                    );
        ui->addPhotoBtn->setText(""); // 去掉文字

        Message msg;
        msg.type = MessageType::UPDATE_IMAGE;
        msg.imgPath = imagePath;
        msg.username = username;

        socket->write(Message::toBytes(msg));

        connect(socket, &QTcpSocket::readyRead, this, [this](){
            QByteArray ba = socket->readAll();
            Message resp = Message::fromBytes(ba);

            disconnect(socket,&QTcpSocket::readyRead,this,nullptr);

            if(resp.type == MessageType::UPDATE_IMAGE_SUCCESS){

                QMessageBox::information(0,"Hint","Load Photo Success!");

            }else if(resp.type == MessageType::UPDATE_IMAGE_FAILED){

                QMessageBox::information(0,"Hint","Load Photo Fail!");

            }

        });
    }
}

