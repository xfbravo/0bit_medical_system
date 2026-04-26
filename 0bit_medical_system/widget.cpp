#include "widget.h"
#include "ui_widget.h"
#include <qpainter.h>
#include <message.h>
#include <QMessageBox>
#include "patientwindow.h"
#include "doctorwd.h"
#include <QGraphicsDropShadowEffect>

Widget::Widget(QString username,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    this->setWindowTitle(QString("智慧医疗平台"));
    ui->user->setText(username);

    QPixmap pix(":/pic/pic/docpat.jpg");
    ui->label_4->setPixmap(pix.scaled(
                               ui->label_4->size(),
                               Qt::IgnoreAspectRatio,
                               Qt::SmoothTransformation
                               ));
    ui->label_4->setAlignment(Qt::AlignCenter);
    this->setStyleSheet("background-color:#E9F8FF");
    ui->patientBtn->setChecked("true");
    QFont font("AR PL UKai CN",30);
    ui->label_3->setFont(font);
    ui->user->setStyleSheet(
                "QLineEdit{"
                "border: 1px solid ;"
                "border-radius: 8px;"
                "}"
                "QLineEdit:focus{"
                "border: 2px solid gray;"
                "}"
                );
    ui->pwd->setStyleSheet(
                "QLineEdit{"
                "border: 1px solid ;"
                "border-radius: 8px;"

                "}"
                "QLineEdit:focus{"
                "border: 2px solid gray;"
                "}"
                );
    ui->forgetpwd->setStyleSheet(
                "QPushButton {"
                "background-color: rgba(0,0,0,0);"
                "border:none;"
                "color:#003366;"
                "}"
                "QPushButton:hover {"
                "color:red;"
                "}");

    ui->doctorBtn->setStyleSheet(
                "QRadioButton::indicator:checked {"
                "    image: url(:/pic/doctor.jpg);"
                "}"
                );
    ui->doctorBtn->setStyleSheet(
                "QRadioButton {"
                "    color: #2c3e50;"
                "}"
                "QRadioButton::indicator {"
                "    width: 20px;"
                "    height: 20px;"
                "}"
                "QRadioButton::indicator:unchecked {"
                "    border: 2px solid #7f8c8d;"
                "    border-radius: 10px;"
                "    background: white;"
                "}"
                "QRadioButton::indicator:checked {"
                "    border: 2px solid #3498db;"
                "    background: #3498db;"
                "    border-radius: 10px;"
                "}"
                );
    ui->patientBtn->setStyleSheet(
                "QRadioButton {"
                "    color: #2c3e50;"
                "}"
                "QRadioButton::indicator {"
                "    width: 20px;"
                "    height: 20px;"
                "}"
                "QRadioButton::indicator:unchecked {"
                "    border: 2px solid #7f8c8d;"
                "    border-radius: 10px;"
                "    background: white;"
                "}"
                "QRadioButton::indicator:checked {"
                "    border: 2px solid #3498db;"
                "    background: #3498db;"
                "    border-radius: 10px;"
                "}"
                );
    ui->user->setPlaceholderText("请输入用户名");
    ui->pwd->setPlaceholderText("请输入密码");
    ui->pwd->setEchoMode(QLineEdit::Password);

    ui->whiteBackground->lower();
    ui->whiteBackground->setStyleSheet(
                "background-color:white;"
                "border-radius: 40px;"
                "border: 1px solid gray;");
    ui->login->setStyleSheet(
                "QPushButton {"
                "border-radius: 30px;"
                "border:1px solid #096DD9;"
                "}"
                "QPushButton:hover {"
                "   background-color: #40A9FF;"
                "}"
                );
    ui->signup->setStyleSheet(
                "QPushButton {"
                "border-radius: 30px;"
                "border:1px solid #096DD9;"
                "}"
                "QPushButton:hover {"
                "   background-color: #40A9FF;"
                "}"
                );
    ui->label_4->lower();


    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0,0,0,150));
    shadow->setOffset(3,3);
    ui->whiteBackground->setGraphicsEffect(shadow);

    ui->label->setStyleSheet("background-color: transparent;");
    ui->label_2->setStyleSheet("background-color: transparent;");
    ui->label_3->setStyleSheet("background-color: transparent;");
    ui->label_5->setStyleSheet("background-color: transparent;");
    ui->patientBtn->setStyleSheet("background-color: transparent;");
    ui->doctorBtn->setStyleSheet("background-color: transparent;");

    signup = new SignUp();
    findPassword = new FindPassword();
    connect(signup,&SignUp::back,[=](){
        this->show();
        this->signup->hide();
    });
    connect(findPassword,&FindPassword::findPasswordOrBack,[=](){
        this->show();
        this->findPassword->hide();
    });

    QString ip = QString("10.195.242.150");
    QString port = QString("9999");

    socket = new QTcpSocket(this);
    socket->connectToHost(QHostAddress(ip),port.toInt());
}

Widget::~Widget()
{
    delete ui;
}


void Widget::on_login_clicked()
{
    QString username = ui->user->text();
    QString password = ui->pwd->text();
    int role;
    if(ui->doctorBtn->isChecked()){
        role = 1;
    }else{
        role = 0;
    }

    Message msg;
    msg.type = MessageType::LOGIN_REQUEST;
    msg.username = username;
    msg.password = password;
    msg.role = role;
    qDebug() << "3";
    msg.print();
    qDebug() << "3";
    socket->write(Message::toBytes(msg));


    connect(socket,&QTcpSocket::readyRead,this,[this](){
        QByteArray ba = socket->readAll();
        Message resp = Message::fromBytes(ba);

        qDebug() << "2";
        resp.print();
        qDebug() << "2";

        if(resp.type == MessageType::LOGIN_SUCCESS){
            QMessageBox::information(this,"提示","登陆成功");

            if(resp.role == 0){
                PatientWindow *patientwindow = new PatientWindow(socket,resp.username);
                patientwindow->setWindowTitle("患者界面");
                patientwindow->show();
            }else{
                DoctorWd *doctorwindow = new DoctorWd(socket,resp.username);
                doctorwindow->setWindowTitle("医生界面");
                doctorwindow->show();
            }
        }
        this->hide();
        disconnect(socket,&QTcpSocket::readyRead,this,nullptr);
    });
}

void Widget::on_signup_clicked()
{
    signup->show();
    this->ui->user->setText("");
    this->ui->pwd->setText("");
    this->close();
}

void Widget::on_forgetpwd_clicked()
{
    findPassword->show();
    this->hide();
}
