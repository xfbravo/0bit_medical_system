#include "patientwindow.h"
#include "ui_patientwindow.h"
#include <QGraphicsDropShadowEffect>

PatientWindow::PatientWindow(QTcpSocket *socket,QString username,QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PatientWindow),
    username(username),
    socket(socket)
{
    ui->setupUi(this);
    QTimer *timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,[=](){
       ui->timeLabel->setText(QDateTime::currentDateTime().toString("现在是yyyy年MM月dd日hh:mm:ss"));
    });
    timer->start(1000);
    this->setStyleSheet("background-color:#F2F8FC");
    QFont font("AR PL UKai CN",30);
    ui->title->setFont(font);
    QPixmap pix1(":/pic/pic/hospital.jpg");
    ui->timeLabel->setStyleSheet("background: transparent;");
    ui->welcomeLabel->setStyleSheet("background:transparent");
    ui->hospitalPic->setPixmap(pix1.scaled(
                                   ui->hospitalPic->size(),
                                   Qt::IgnoreAspectRatio,
                                   Qt::SmoothTransformation
                                   ));
    QPixmap pix2(":/pic/blue1.jpg");
    ui->column->setPixmap(pix2.scaled(
                              ui->column->size(),
                              Qt::IgnoreAspectRatio,
                              Qt::SmoothTransformation
                              ));
    ui->ageEdit->setStyleSheet(
                "QLineEdit{"
                "border: 1px solid ;"
                "border-radius: 8px;"
                "}"
                "QLineEdit:focus{"
                "border: 2px solid gray;"
                "}"
                );
    ui->nameEdit->setStyleSheet(
                "QLineEdit{"
                "border: 1px solid ;"
                "border-radius: 8px;"
                "}"
                "QLineEdit:focus{"
                "border: 2px solid gray;"
                "}"
                );
    ui->genderEdit->setStyleSheet(
                "QLineEdit{"
                "border: 1px solid ;"
                "border-radius: 8px;"
                "}"
                "QLineEdit:focus{"
                "border: 2px solid gray;"
                "}"
                );
    ui->phoneEdit->setStyleSheet(
                "QLineEdit{"
                "border: 1px solid ;"
                "border-radius: 8px;"
                "}"
                "QLineEdit:focus{"
                "border: 2px solid gray;"
                "}"
                );
    ui->addressEdit->setStyleSheet(
                "QLineEdit{"
                "border: 1px solid ;"
                "border-radius: 8px;"
                "}"
                "QLineEdit:focus{"
                "border: 2px solid gray;"
                "}"
                );
    ui->emergencyPhone->setStyleSheet(
                "QLineEdit{"
                "border: 1px solid ;"
                "border-radius: 8px;"
                "}"
                "QLineEdit:focus{"
                "border: 2px solid gray;"
                "}"
                );
    ui->caseBtn->setStyleSheet(
        "QPushButton {"
        "    background-color: #99DBEF;"
        "    color: black;"
        "    border: 2px solid #003366;"
        "    border-radius: 8px;"
        "    padding: 6px 12px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #4DA6FF;"
        "}"
    );
    ui->chatBtn->setStyleSheet(
        "QPushButton {"
        "    background-color: #99DBEF;"
        "    color: black;"
        "    border: 2px solid #003366;"
        "    border-radius: 8px;"
        "    padding: 6px 12px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #4DA6FF;"
        "}"
    );
    ui->healthTestBtn->setStyleSheet(
        "QPushButton {"
        "    background-color: #99DBEF;"
        "    color: black;"
        "    border: 2px solid #003366;"
        "    border-radius: 8px;"
        "    padding: 6px 12px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #4DA6FF;"
        "}"
    );
    ui->appointmentBtn->setStyleSheet(
        "QPushButton {"
        "    background-color: #99DBEF;"
        "    color: black;"
        "    border: 2px solid #003366;"
        "    border-radius: 8px;"
        "    padding: 6px 12px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #4DA6FF;"
        "}"
    );

    ui->navigationBtn->setStyleSheet(
                "QPushButton {"
                "    background-color: #99DBEF;"
                "}"
                );
    ui->id->setStyleSheet("background:transparent;");

    ui->whiteBackground->lower();
    ui->whiteBackground->setStyleSheet(
                "background-color:white;"
                "border-radius: 20px;"
                "border: 1px solid gray;");

    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0,0,0,150));
    shadow->setOffset(3,3);
    ui->whiteBackground->setGraphicsEffect(shadow);

    ui->label_2->setStyleSheet("background:transparent;");
    ui->label_3->setStyleSheet("background:transparent;");
    ui->label_4->setStyleSheet("background:transparent;");
    ui->label_5->setStyleSheet("background:transparent;");
    ui->label_6->setStyleSheet("background:transparent;");
    ui->label_7->setStyleSheet("background:transparent;");
    ui->title->setStyleSheet("background:transparent;");
    ui->label->setText("请\n尽\n快\n完\n善\n个\n人\n资\n料");

    ui->hospitalPic->setAlignment(Qt::AlignCenter);
    ui->ageEdit->setEnabled(false);
    ui->genderEdit->setEnabled(false);
    ui->nameEdit->setEnabled(false);
    ui->addressEdit->setEnabled(false);
    ui->phoneEdit->setEnabled(false);
    ui->emergencyPhone->setEnabled(false);
    ui->loadEditBtn->setEnabled(false);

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


    Message msg;
    msg.type = MessageType::SEARCH_PATIENT_INFO;
    msg.username= username;
    QString age = "";
    QString name = "";
    QString phone = "";
    QString gender = "";
    QString address = "";
    QString emergencyPhone = "";

    socket->write(Message::toBytes(msg));

    connect(socket,&QTcpSocket::readyRead,this,[=](){

        QByteArray ba = socket->readAll();
        Message msg = Message::fromBytes(ba);
        qDebug() << "1";
        msg.print();
        qDebug() << "1";
        disconnect(this->socket,&QTcpSocket::readyRead,this,nullptr);
        if(msg.type == MessageType::SEARCH_PATIENT_INFO_SUCCESS){
            ui->ageEdit->setText(msg.age);
            ui->nameEdit->setText(msg.name);
            ui->phoneEdit->setText(msg.phone);
            ui->genderEdit->setText(msg.gender);
            ui->addressEdit->setText(msg.address);
            ui->emergencyPhone->setText(msg.emergencyPhone);
            int id = msg.patientId;
            qDebug() << "ididididid++++++++" << id;
            QString idstring = QString::number(id);
            ui->id->setText("您的ID是："+idstring);
        }else{
            QMessageBox::information(0,QString("异常"),QString("请退出重试!"));
        }
    });
}

PatientWindow::~PatientWindow()
{
    delete ui;
}

void PatientWindow::on_loadEditBtn_clicked()
{
    QString name = ui->nameEdit->text();
    QString phone = ui->phoneEdit->text();
    QString gender = ui->genderEdit->text();
    QString address =  ui->addressEdit->text();
    QString age = ui->ageEdit->text();
    QString emergencyphone = ui->emergencyPhone->text();

    Message msg;
    msg.type = MessageType::CHANGE_INFO_PATIENT;
    msg.username = this->username;
    msg.role = 0;
    msg.name = name;
    msg.phone = phone;
    msg.gender = gender;
    msg.address = address;
    msg.age = age;
    msg.emergencyPhone = emergencyphone;

    socket->write(Message::toBytes(msg));

    connect(socket,&QTcpSocket::readyRead,this,[this](){
        QByteArray ba = socket->readAll();
        Message msg = Message::fromBytes(ba);

        qDebug() << "服务器响应";
        msg.print();

        disconnect(socket, &QTcpSocket::readyRead, this, nullptr);

        if(msg.type == MessageType::CHANGE_INFO_PATIENT_SUCCESS){
            QMessageBox:: information(0, QString("提示"),QString("编辑成功!点击更新信息!"));
        }
        else if(msg.type == MessageType::CHANGE_INFO_PATIENT_FAILED){
            QMessageBox:: information(0,QString("提示"),QString("修改异常!请重新修改!"));
        }
    });
    ui->toEdit->setEnabled(true);
    ui->loadEditBtn->setEnabled(false);
    ui->ageEdit->setEnabled(false);
    ui->genderEdit->setEnabled(false);
    ui->nameEdit->setEnabled(false);
    ui->addressEdit->setEnabled(false);
    ui->phoneEdit->setEnabled(false);
    ui->emergencyPhone->setEnabled(false);
}

void PatientWindow::on_toEdit_clicked()
{
    ui->ageEdit->setEnabled(true);
    ui->genderEdit->setEnabled(true);
    ui->nameEdit->setEnabled(true);
    ui->addressEdit->setEnabled(true);
    ui->phoneEdit->setEnabled(true);
    ui->loadEditBtn->setEnabled(true);
    ui->toEdit->setEnabled(false);
    ui->emergencyPhone->setEnabled(true);
}

void PatientWindow::on_healthTestBtn_clicked()
{
    healthassess *healthAssess = new healthassess;
    connect(healthAssess,&healthassess::back,this,[this](){
        this->show();
    });
    this->hide();
    healthAssess->show();
}

void PatientWindow::on_caseBtn_clicked()
{
    CasePreview *casePreview = new CasePreview(socket,username);
    connect(casePreview,&CasePreview::back,this,[this](){
        this->show();
    });
    this->hide();
    casePreview->show();
}

void PatientWindow::on_appointmentBtn_clicked()
{
    Appointment* appointment = new Appointment(socket,username);
    connect(appointment,&Appointment::back,this,[this](){
        this->show();
    });
    this->hide();
    appointment->show();
}

void PatientWindow::on_chatBtn_clicked()
{
    PatientChatPreview *patientChatPreview = new PatientChatPreview(socket,username);
    connect(patientChatPreview,&PatientChatPreview::back,this,[this](){
        this->show();
    });
    this->hide();
    patientChatPreview->show();
}
