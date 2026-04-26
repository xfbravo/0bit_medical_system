#include "doctorwd.h"
#include "ui_doctorwd.h"
#include <QTimer>
#include <QDateTime>
#include <uiStyle.h>

DoctorWd::DoctorWd(QTcpSocket *socket,QString username,QWidget *parent) :
    QWidget(parent),
    ui(new Ui::DoctorWd),
    socket(socket),
    username(username)
{
    ui->setupUi(this);

    setBtn(ui->chatBtn);

    QTimer *timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,[=](){
       ui->timeLabel->setText(QDateTime::currentDateTime().toString("现在是yyyy年MM月dd日hh:mm:ss"));
    });
    timer->start(1000);

    receiveMessageConnect(socket,this);

    this->setStyleSheet("background-color:#F2F8FC");
    QFont font("AR PL UKai CN",30);

    this->setWindowTitle(QString("智慧医疗平台"));

    QPixmap pix(":/pic/doctorinfo.jpg");
    ui->label_2->setPixmap(pix.scaled(
                               ui->label_2->size(),
                               Qt::IgnoreAspectRatio,
                               Qt::SmoothTransformation
                               ));
    ui->label_2->setAlignment(Qt::AlignCenter);

    ui->label->setFont(font);

    QPixmap pix2(":/pic/blue1.jpg");
    ui->column->setPixmap(pix2.scaled(
                              ui->column->size(),
                              Qt::IgnoreAspectRatio,
                              Qt::SmoothTransformation
                              ));
    ui->timeLabel->setStyleSheet("background-color: transparent;");
    ui->welcomeLabel->setStyleSheet("background-color: transparent;");

    ui->column->lower();
    ui->label_2->lower();

    QPixmap pix1(":/pic/pic/hospital.jpg");
    ui->timeLabel->setStyleSheet("background: transparent;");
    ui->welcomeLabel->setStyleSheet("background:transparent");
    ui->hospitalPic->setPixmap(pix1.scaled(
                                   ui->hospitalPic->size(),
                                   Qt::IgnoreAspectRatio,
                                   Qt::SmoothTransformation
                                   ));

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
    ui->doctorInfoBtn->setStyleSheet(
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
    ui->absenceBtn->setStyleSheet(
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
    ui->preandcaseBtn->setStyleSheet(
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

    ui->label_3->setFont(font);
    ui->label_3->setStyleSheet("background:transparent;");


}

DoctorWd::~DoctorWd()
{
    delete ui;
}

void DoctorWd::on_doctorInfoBtn_clicked()
{
    DoctorInfo *doctorInfo = new DoctorInfo(socket,username);
    connect(doctorInfo,&DoctorInfo::back,this,[this](){
        this->show();
        receiveMessageConnect(socket,this);
    });
    this->close();
    doctorInfo->show();
    receiveMessageDisconnect(socket,this);

}

void DoctorWd::on_absenceBtn_clicked()
{
    Absence *absence = new Absence(socket,username);
    connect(absence,&Absence::back,this,[this](){
        this->show();
        receiveMessageConnect(socket,this);
    });

    this->hide();
    absence->show();
    receiveMessageDisconnect(socket,this);
}

void DoctorWd::on_preandcaseBtn_clicked()
{
    caseandprescribe *caseAndPrescribe = new caseandprescribe(socket,username);
    connect(caseAndPrescribe,&caseandprescribe::back,this,[this](){
       this->show();
       receiveMessageConnect(socket,this);
    });
    receiveMessageDisconnect(socket,this);
    this->hide();
    caseAndPrescribe->show();
}

void DoctorWd::on_appointmentBtn_clicked()
{
    doctorappointment *doctorAppointment = new doctorappointment(socket,username);
    connect(doctorAppointment,&doctorappointment::back,this,[this](){
       this->show();
       receiveMessageConnect(socket,this);
    });
    receiveMessageDisconnect(socket,this);
    this->hide();
    doctorAppointment->show();
}

void DoctorWd::on_chatBtn_clicked()
{
    DoctorChatPreview *doctorChatPreview = new DoctorChatPreview(socket,username);
//    connect(doctorChatPreview,&DoctorChatPreview::back,this,[this](){
//        this->show();
//        receiveMessageConnect(socket,this);
//    });
    receiveMessageDisconnect(socket,this);
    this->close();
    doctorChatPreview->show();
}
