#include "widget.h"
#include "ui_widget.h"
#include "message.h"
#include <QSqlQuery>
#include <QSqlDatabase>
#include <QStandardItemModel>

const int MAXLINK = 99;

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    init();

}

void Widget::init(){
    server = new QTcpServer(this);
    ui->portEdit->setValidator(new QIntValidator(1, 65535, this));
}


Widget::~Widget()
{
    delete ui;
}


void Widget::on_linkServer_clicked()
{
    connect(server, &QTcpServer::newConnection, this, &Widget::onNewConnection);

    qDebug() << "on_startServerBtn_clicked()";
    QString ipAddress;//字符串的地址形式,因为用户的输入应该都是字符串

    //方法1.手动获取用户手工输入的ip地址
    ipAddress = ui->ipEdit->text();
    if(ipAddress.isEmpty()){//如果没有手动设置ip地址,则自动获取
        //方法2.遍历服务器所有ip
        QList<QHostAddress> ipAddressesList = QNetworkInterface::allAddresses();
        qDebug() << ipAddressesList;
        // 默认情况下使用本地的非localhost127.0.0.1的本地IPV4地址
        for (int i = 0; i < ipAddressesList.size(); ++i) {
            if (ipAddressesList.at(i) != QHostAddress::LocalHost &&
                    ipAddressesList.at(i).toIPv4Address()) {
                ipAddress = ipAddressesList.at(i).toString();
                ui->ipEdit->setText(ipAddress);
                break;
            }
        }
    }
    //    qDebug() << ipAddress;

    //获取端口
    QString port = ui->portEdit->text();
    if(port.isEmpty()){//如果没有输入端口号,则默认使用一个端口号
        port = "9999";
        ui->portEdit->setText(port);
    }

    //在指定的IP和端口绑定并启动监听
    bool result = server->listen(QHostAddress(ipAddress),port.toInt());
    if(!result){
        //QMessageBox::warning(this,"错误","不能绑定启动");
        ui->tips->setPlainText(QString("服务器在[%1:%2]上绑定失败").arg(ipAddress).arg(port));
        return;
    }else{
        ui->tips->setPlainText(QString("服务器在[%1:%2]上绑定成功").arg(ipAddress).arg(port));
        ui->linkServer->setDisabled(true);//绑定启动成功后设置按钮为禁用状态
    }

    //设置最大连接数,可以通过常量设定
    server->setMaxPendingConnections(MAXLINK);
    connect(server, &QTcpServer::newConnection, this, &Widget::onNewConnection);
    //Qt4的信号和槽的处理方式,确保出错可以得到处理
//    connect(myTcpServer,&QTcpServer::acceptError,this,&Widget::slotAcceptError);
}

void Widget::onNewConnection(){
    QTcpSocket *client = server->nextPendingConnection();


    connect(client, &QTcpSocket::readyRead, this, [this,client](){

        QByteArray ba = client->readAll();
        Message msg = Message::fromBytes(ba);
        msg.print();


        switch(msg.type){
        case MessageType::LOGIN_REQUEST:
            handleLogin(client,msg);
            break;
        case MessageType::REGISTER_REQUEST:
            handleRegister(client,msg);
            break;
        default:
            qDebug()<<"未知消息类型";

        }
    });
}


void Widget::handleLogin(QTcpSocket *client, const Message &req){

    req.print();
    QSqlDatabase db = QSqlDatabase::database("conn1");
    if(!db.isOpen()){
        qDebug()<<"打开失败";
        return;
    }
    qDebug() << "打开数据库成功";

    Message resp;

    QSqlQuery q(QSqlDatabase::database("conn1"));

    if(req.role == 1){
        q.prepare("SELECT username FROM doctors WHERE username=? AND password=?");
        q.addBindValue(req.username);
        q.addBindValue(req.password);
    }else{
        q.prepare("SELECT username FROM patients WHERE username=? AND password=?");
        q.addBindValue(req.username);
        q.addBindValue(req.password);
    }
    q.exec();
    if(q.next()){
        resp.type = MessageType::LOGIN_SUCCESS;
        resp.username = req.username;
        resp.role = req.role;
        if(req.role==0){
            resp.patientId = q.value(0).toInt();
        }else{
            resp.doctorId = q.value(0).toInt();
        }
        resp.info = "LoginSuccess";

        client->write(Message::toBytes(resp));
        disconnect(client, &QTcpSocket::readyRead,this,nullptr);

        //开始子线程部分
        MyThread *t = new MyThread(client, req.username,req.password,req.role);
        t->start();

        //监听子线程
        connect(t,&MyThread::sendToMainThread,this,&Widget::threadMessageHandler);

        if(!table.contains(req.username)){
            table.insert(req.username,client);
        }else{
            table[req.username] = client;
        }
    }else{
        resp.type = MessageType::LOGIN_FAILED;
        resp.info = "用户名或密码错误";
        QMessageBox::warning(0,"登录失败","用户名或密码错误!");
        qDebug() << "用户名或密码错误";
    }
}

void Widget::handleRegister(QTcpSocket *client, const Message &req){
    disconnect(client,&QTcpSocket::readyRead,this,nullptr);
    QSqlDatabase db = QSqlDatabase::database("conn1");
    if(!db.isOpen()){
        qDebug()<<"打开失败";
        return;
    }
    qDebug() << "数据库打开成功";

    Message resp;
    QString sql;
    QSqlQuery q(QSqlDatabase::database("conn1"));
    if(req.role == 1){
        q.prepare("SELECT id FROM doctors WHERE username=?");
        q.addBindValue(req.username);
    }else{
        q.prepare("SELECT id FROM patients WHERE username=?");
        q.addBindValue(req.username);
    }
    q.exec();
    qDebug() << "断点2";
    if(!q.next()){
        resp.type = MessageType::REGISTER_SUCCESS;
        if(req.role == 1){
            sql = QString("insert into doctors(username,password,role) values(:username,:password,:role)");
            q.prepare(sql);
            q.bindValue(":username",req.username);
            q.bindValue(":password",req.password);
            q.bindValue(":role",req.role);
            if(!q.exec()){
                qDebug() << "SQL Error:" ;
            }

            sql = QString("SELECT id FROM doctors WHERE username=? AND password=?");
            q.prepare(sql);
            q.addBindValue(req.username);
            q.addBindValue(req.password);
            q.exec();
            resp.patientId = q.value(0).toInt();
        }else{
            sql = QString("insert into patients(username,password,role) values(:username,:password,:role)");
            q.prepare(sql);
            q.bindValue(":username",req.username);
            q.bindValue(":password",req.password);
            q.bindValue(":role",req.role);
            q.exec();
            sql = QString("SELECT id FROM patients WHERE username=? AND password=?");
            q.prepare(sql);
            q.addBindValue(req.username);
            q.addBindValue(req.password);
            q.exec();
            resp.doctorId = q.value(0).toInt();
        }
    }else{
        resp.type = MessageType::REGISTER_FAILED;
        resp.info = "用户名已存在";
    }
    client->write(Message::toBytes(resp));
}

void Widget::threadMessageHandler(Message msg){
    qDebug() << "主线程收到子线程转发请求" ;
    msg.print();

    if(msg.type == MessageType::SEND_MESSAGE){
        if(table.contains(msg.receiver_username)){
            QTcpSocket *receiverSocket = table[msg.receiver_username];

            QSqlDatabase db = QSqlDatabase::database("conn1");

            QSqlQuery q(QSqlDatabase::database("conn1"));

            q.prepare("insert into chat values(:sender,:receiver,:content,:status)");

            q.bindValue(":sender",msg.username);
            q.bindValue(":receiver",msg.receiver_username);
            q.bindValue(":content",msg.content);
            q.bindValue(":status",1); // 此处不确定1可否这样写
            q.exec();

            Message toReceiverMsg;
            toReceiverMsg.username = msg.username;
            toReceiverMsg.receiver_username = msg.receiver_username;
            toReceiverMsg.content = msg.content;
            toReceiverMsg.type = MessageType::RECEIVE_MESSAGE;
            receiverSocket->write(Message::toBytes(toReceiverMsg));

        }else{

            QSqlDatabase db = QSqlDatabase::database("conn1");

            QSqlQuery q(QSqlDatabase::database("conn1"));

            q.prepare("insert into chat values(:sender,:receiver,:content,:status)");
            q.bindValue(":sender",msg.username);
            q.bindValue(":receiver",msg.receiver_username);
            q.bindValue(":content",msg.content);
            q.bindValue(":status",0);

            q.exec();

        }
    }else if(msg.type == MessageType::QUIT){

        table.remove(msg.username);

    }
}
