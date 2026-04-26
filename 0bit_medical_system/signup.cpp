#include "signup.h"
#include "ui_signup.h"
#include <QGraphicsDropShadowEffect>
#include "widget.h"
#include <QRegularExpression>

SignUp::SignUp(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SignUp)
{
    ui->setupUi(this);
    QString ip = QString("192.168.237.136");
    QString port = QString("9999");

    socket = new QTcpSocket(this);
    socket->connectToHost(QHostAddress(ip),port.toInt());

    ui->patient->setChecked(true);

    QPixmap pix(":/pic/registerpic.jpg");
    ui->label_6->setPixmap(pix.scaled(
                               ui->label_6->size(),
                               Qt::IgnoreAspectRatio,
                               Qt::SmoothTransformation
                               ));
    ui->label_6->setAlignment(Qt::AlignCenter);

    this->setStyleSheet("background-color:#F2F8FC");

    QFont font("AR PL UKai CN",30);
    ui->label_5->setFont(font);
    ui->user->setPlaceholderText("请输入用户名");
    ui->pwd->setPlaceholderText("请输入密码");
    ui->mail->setPlaceholderText("请输入邮箱");
    ui->patient->setChecked("true");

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
    ui->mail->setStyleSheet(
                "QLineEdit{"
                "border: 1px solid ;"
                "border-radius: 8px;"
                "}"
                "QLineEdit:focus{"
                "border: 2px solid gray;"
                "}"
                );
    ui->doctor->setStyleSheet(
        "QRadioButton::indicator:checked {"
        "    image: url(:/pic/doctor.jpg);"
        "}"
    );
    ui->doctor->setStyleSheet(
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
    ui->patient->setStyleSheet(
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

    ui->signup->setStyleSheet(
        "QPushButton {"
        "border-radius: 30px;"
        "border:1px solid #096DD9;"
        "background-color:#F2F8FC"
        "}"
        "QPushButton:hover {"
        "   background-color: #40A9FF;"
        "}"
    );
    ui->back->setStyleSheet(
        "QPushButton {"
        "border-radius: 30px;"
        "background-color:#F2F8FC"
        "border:1px solid #096DD9;"
        "}"
        "QPushButton:hover {"
        "   background-color: #40A9FF;"
        "}"
    );
    ui->user->setPlaceholderText("请输入用户名");
    ui->pwd->setPlaceholderText("请输入密码");
    ui->pwd->setEchoMode(QLineEdit::Password);

    ui->whiteBackground->lower();
    ui->label_6->lower();
    ui->whiteBackground->setStyleSheet(
                "background-color:white;"
                "border-radius: 40px;"
                "border: 1px solid gray;");

    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0,0,0,150));
    shadow->setOffset(3,3);
    ui->whiteBackground->setGraphicsEffect(shadow);
    ui->label->setStyleSheet("background-color: transparent;");
    ui->label_2->setStyleSheet("background-color: transparent;");
    ui->label_3->setStyleSheet("background-color: transparent;");
    ui->label_4->setStyleSheet("background-color: transparent;");
    ui->label_5->setStyleSheet("background-color: transparent;");
    ui->patient->setStyleSheet("background-color: transparent;");
    ui->doctor->setStyleSheet("background-color: transparent;");
}

SignUp::~SignUp()
{
    delete ui;
}

void SignUp::on_signup_clicked()
{
    QString username = ui->user->text();
    QString password = ui->pwd->text();
    int role;

    if(!validateUsername(username)){
        QMessageBox::warning(0,QString("注册失败"),QString("账号只允许字母、数字、下划线,且必须大于6个字符"));
        return;
    }
    if(!validatePassword(password)){
        QMessageBox::warning(0,QString("注册失败"),QString("密码至少8位，包含字母和数字"));
        return;
    }

    if(ui->doctor->isChecked()){
        role = 1;
    }else if(ui->patient->isChecked()){
        role = 0;
    }else{
        QMessageBox::warning(0,QString("注册失败"),QString("请选择你的职业!!!"));
        return;
    }


    Message msg;
    msg.role = role;
    msg.username = username;
    msg.password = password;
    msg.type = MessageType::REGISTER_REQUEST;

    socket->write(Message::toBytes(msg));
    msg.print();
    connect(socket,&QTcpSocket::readyRead,this,[=](){
        QByteArray ba = socket->readAll();
        Message msg = Message::fromBytes(ba);

        msg.print();

        if(msg.type == MessageType::REGISTER_SUCCESS){
            QMessageBox::information(0,QString("注册成功"),QString("注册成功，点击返回登录！"));
            Widget *login=new Widget(username);
            login->show();
            this->close();
        }else{
            QMessageBox::critical(0,QString("注册失败"),QString("用户名已存在，请重新注册"));
        }
    });
}

void SignUp::on_back_clicked()
{
    this->ui->user->setText("");
    this->ui->pwd->setText("");
    this->ui->mail->setText("");
    emit back();
}

const QRegularExpression SignUp::USERNAME_REGEX("^[a-zA-Z0-9_]{6,20}$");
const QRegularExpression SignUp::MEDIUM_PASSWORD_REGEX(
    "^(?=.*[A-Za-z])(?=.*\\d)[A-Za-z\\d]{8,20}$"
);

bool SignUp::validateUsername(const QString &username){
    if(username.isEmpty()) return false;
    return USERNAME_REGEX.match(username).hasMatch();
}

bool SignUp::validatePassword(const QString &password){
    return MEDIUM_PASSWORD_REGEX.match(password).hasMatch();
}
