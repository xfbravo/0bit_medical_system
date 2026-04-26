#include "mythread.h"
#include <qsqlerror.h>
#include <QDateTime>

MyThread::MyThread(QTcpSocket *socket, QString username, QString password, int role, QThread *parent):QThread(parent)
{
    this->socket = socket;
    this->username = username;
    this->password = password;
    this->role = role;
}

void MyThread::run(){
    qDebug() << "子线程开始run";

    QMetaObject::invokeMethod(this,[this](){

        socket->disconnect(nullptr,nullptr,nullptr);
        socket->moveToThread(this);

        qDebug() << "run线程" <<QThread::currentThread();
        qDebug() << "迁移后socket线程id" <<socket->thread();

        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE","conn2") ;
        db.setDatabaseName("medical22.db");
        if(!db.open()){
            qDebug() << "子线程打开数据库失败";
        }

        connect(socket,&QTcpSocket::readyRead,this,&MyThread::clientManageSlot);
        qDebug() << "run线程:" << QThread::currentThread();
    });
    exec();

}

void MyThread::clientManageSlot(){
    qDebug() << "槽函数线程:" << QThread::currentThread();
    qDebug() << "socket线程:" << socket->thread();

    qDebug() << "clientManageSlot";
    QByteArray ba = socket->readAll();
    Message msg = Message::fromBytes(ba);

    qDebug() << "线程处理请求";
    msg.print();

    // 查询患者个人信息
    if(msg.type == MessageType::SEARCH_PATIENT_INFO){
        QSqlDatabase db = QSqlDatabase::database("conn2");

        if(!db.open()){
            qDebug() << db.databaseName();
            return;
        }
        qDebug() << "查询患者信息打开数据库成功";
        qDebug() << db.databaseName();

        Message resp;

        QSqlQuery q(QSqlDatabase::database("conn2"));

        q.prepare("select name,gender,phone,address,age,id,emergencyphone from patients where username = :username");
        q.bindValue(":username",msg.username);
        q.exec();
        if(q.next()){
            resp.name = q.value(0).toString();
            resp.gender = q.value(1).toString();
            resp.phone = q.value(2).toString();
            resp.address = q.value(3).toString();
            resp.age = q.value(4).toString();
            resp.patientId = q.value(5).toInt();
            resp.emergencyPhone = q.value(6).toString();
            resp.type = MessageType::SEARCH_PATIENT_INFO_SUCCESS;
        }else{
            resp.type = MessageType::SEARCH_PATIENT_INFO_FAILED;
        }

        resp.print();
        qDebug() << "age:" << resp.age;
        socket->write(Message::toBytes(resp));
    }

    // 更改病人个人信息
    else if(msg.type == MessageType::CHANGE_INFO_PATIENT){
        QSqlDatabase db = QSqlDatabase::database("conn2");
        if(!db.open()){
            qDebug()<<"打开失败";
            return;
        }
        qDebug() << "更改病人个人"
                    "信息打开数据库成功";

        Message resp;

        QSqlQuery q(QSqlDatabase::database("conn2"));

        q.prepare("update patients set name = :name, gender = :gender, phone = :phone, address = :address,  age = :age, emergencyphone = :emergencyphone where username = :username");
        q.bindValue(":name",msg.name);
        q.bindValue(":gender",msg.gender);
        q.bindValue(":phone",msg.phone);
        q.bindValue(":address",msg.address);
        q.bindValue(":age",msg.age);
        q.bindValue(":emergencyphone",msg.emergencyPhone);
        q.bindValue(":username",msg.username);

        if(q.exec()){
            if(q.numRowsAffected()>0){
                resp.type = MessageType::CHANGE_INFO_PATIENT_SUCCESS;
            }
        }else{
            resp.type = MessageType::CHANGE_INFO_PATIENT_FAILED;
        }
        socket->write(Message::toBytes(resp));
    }

    // 更改医生个人信息
    else if (msg.type == MessageType::CHANGE_INFO_DOCTOR){
        QSqlDatabase db = QSqlDatabase::database("conn2");

        if(!db.open()){
            qDebug() << "false opendb";
        }

        Message resp;
        QSqlQuery q(QSqlDatabase::database("conn2"));

        q.prepare("update doctors set id = :doctorId, department = :department, name = :name, mornsw = :mornStartTime, mornew = :mornEndTime, aftnsw = :aftnStartTime, aftnew = :aftnEndTime where username = :username");
        q.bindValue(":doctorId",msg.doctorId);
        q.bindValue(":department",msg.department);
        q.bindValue(":name",msg.name);
        q.bindValue(":mornStartTime",msg.mornStartTime);
        q.bindValue(":mornEndTime",msg.mornEndTime);
        q.bindValue(":aftnStartTime",msg.aftnStartTime);
        q.bindValue(":aftnEndTime",msg.aftnEndTime);
        q.bindValue(":username",msg.username);

        if(q.exec()){
            if(q.numRowsAffected()>0){
                resp.type = MessageType::CHANGE_INFO_DOCTOR_SUCCESS;
            }
        }else{
            resp.type = MessageType::CHANGE_INFO_DOCTOR_FAILED;
        }

        socket->write(Message::toBytes(resp));


    }

    // 查看医生信息
    else if (msg.type == MessageType::SEARCH_DOCTOR_INFO){
        QSqlDatabase db = QSqlDatabase::database("conn2");

        if(!db.open()){
            qDebug() << "SEARCH_DOCTOR_INFO_DB_FAIL";
            return;
        }

        QSqlQuery q(QSqlDatabase::database("conn2"));
        QSqlQuery q2(QSqlDatabase::database("conn2"));
        Message resp;

        q.prepare("select id, department, name, mornsw, mornew, aftnsw, aftnew from doctors where username = :username");
        q.bindValue(":username",msg.username);
        q.exec();
        q2.prepare("select imgpath from doctorphotos where username = :username");
        q2.bindValue(":username",msg.username);
        q2.exec();

        if(q.next()){
            resp.doctorId = q.value(0).toInt();
            resp.department = q.value(1).toString();
            resp.name = q.value(2).toString();
            resp.mornStartTime = q.value(3).toInt();
            resp.mornEndTime = q.value(4).toInt();
            resp.aftnStartTime = q.value(5).toInt();
            resp.aftnEndTime = q.value(6).toInt();
            resp.type = MessageType::SEARCH_DOCTOR_INFO_SUCCESS;
            if(q2.next()){
                resp.imgPath = q2.value(0).toString();
            }
        }else{
            resp.type = MessageType::SEARCH_DOCTOR_INFO_FAILED;
        }

        socket->write(Message::toBytes(resp));
    }

    // 医生请假
    else if (msg.type == MessageType::DOCTOR_ABSENCE_REQUEST){
        QSqlDatabase db = QSqlDatabase::database("conn2");

        if(!db.open()){
            qDebug();
            return;
        }

        QSqlQuery q(QSqlDatabase::database("conn2"));
        Message resp;

        q.prepare("select username from doctors_absence where username=:username,year=:year,month=:month,day=:day");
        q.bindValue(":username",msg.username);
        q.bindValue(":year",msg.absenceYear);
        q.bindValue(":month",msg.absenceMonth);
        q.bindValue(":day",msg.absenceDay);
        q.exec();
        if(q.next()){
            resp.type=MessageType::DOCTOR_ABSENCE_REQUEST_RESULT_FAILED;
        }else{
            q.prepare("insert into doctors_absence values(:username,:year,:month,:day,:reason)");
            q.bindValue(":username",msg.username);
            q.bindValue(":year",msg.absenceYear);
            q.bindValue(":month",msg.absenceMonth);
            q.bindValue(":day",msg.absenceDay);
            q.bindValue(":reason",msg.absenceReason);


            if(q.exec()){
                resp.type = MessageType::DOCTOR_ABSENCE_REQUEST_RESULT_SUCCESS;
            }else{
                resp.type = MessageType::DOCTOR_ABSENCE_REQUEST_RESULT_FAILED;
            }
        }
        socket->write(Message::toBytes(resp));
    }

    //建立预约挂号关系
    else if (msg.type == MessageType::APPOINTMENT_CREATE){
        QSqlDatabase db = QSqlDatabase::database("conn2");

        if(!db.open()){
            qDebug();
            return;
        }

        QSqlQuery q(QSqlDatabase::database("conn2"));
        Message resp;

        q.prepare("insert into appointments(patient,doctor,year,month,day,hour) values(:patient,:doctor,:year,:month,:day,:hour)");

        q.bindValue(":patient",msg.username);
        q.bindValue(":doctor",msg.receiver_username);
        q.bindValue(":year",msg.appointmentYear);
        q.bindValue(":month",msg.appointmentMonth);
        q.bindValue(":day",msg.appointmentDay);
        q.bindValue(":hour",msg.appointmentHour);

        if(q.exec()){
            resp.type = MessageType::APPOINTMENT_SUCCESS;
        }else{
            resp.type = MessageType::APPOINTMENT_FAILED;
        }
        socket->write(Message::toBytes(resp));
    }

    // 患者端预约挂号
    else if (msg.type == MessageType::AVAILABLE_DOCTOR_SEARCH){
        qDebug() << msg.department;
        qDebug() << msg.appointmentHour;

        QSqlDatabase db = QSqlDatabase::database("conn2");


        if(!db.open()){
            qDebug();
            return;
        }

        QSqlQuery q(QSqlDatabase::database("conn2"));
        q.exec("PRAGMA encoding = 'UTF-8'");

        Message resp;

        q.prepare("select doctors.username,doctors.name from doctors where doctors.department = :department and (:appointmenthour1 between doctors.mornsw and doctors.mornew or :appointmenthour2 between doctors.aftnsw and doctors.aftnew) except select doctors.username,doctors.name from doctors,doctors_absence where doctors.username = doctors_absence.username and doctors_absence.year = :ayear and doctors_absence.month = :amonth and doctors_absence.day = :aday except select doctors.username,doctors.name from doctors,appointments where doctors.username = appointments.doctor and appointments.year = :year and appointments.month = :month and appointments.day =:day and appointments.hour = :hour");

        q.bindValue(":appointmenthour1",msg.appointmentHour);
        q.bindValue(":appointmenthour2",msg.appointmentHour);
        q.bindValue(":department",msg.department);
        q.bindValue(":ayear",msg.appointmentYear);
        q.bindValue(":amonth",msg.appointmentMonth);
        q.bindValue(":aday",msg.appointmentDay);
        q.bindValue(":year",msg.appointmentYear);
        q.bindValue(":month",msg.appointmentMonth);
        q.bindValue(":day",msg.appointmentDay);
        q.bindValue(":hour",msg.appointmentHour);

        q.exec();


        QJsonArray jsonArray;
        while(q.next()){
            QJsonObject jsonObj;
            qDebug() << q.value(0).toString();
            jsonObj["username"] = q.value(0).toString();
            jsonObj["doctorName"] = q.value(1).toString();
            jsonArray.append(jsonObj);
        }

        QJsonObject response;
        response["data"] = jsonArray;
        QJsonDocument doc(response);
        QString jsonResponse = doc.toJson(QJsonDocument::Compact);

        socket->write(jsonResponse.toUtf8());
        socket->flush();

    }

    //发布病例和处方
    else if (msg.type == MessageType::CHANGE_CASE_PRE){

        QSqlDatabase db = QSqlDatabase::database("conn2");

        if(!db.open()){
            qDebug();
            return;
        }

        Message resp;

        QSqlQuery q(QSqlDatabase::database("conn2"));
        q.prepare("insert into caseandprescribe(doctor_username,patient_id,diagnose,medicine,zhuyuanTime,zhuyuanWard,year,month,day) values(:username,:patientid,:diagnose,:medicine,:zhuyuanTime,:zhuyuanWard,:year,:month,:day)");
        q.bindValue(":username",msg.username);
        q.bindValue(":patientid",msg.patientId);
        q.bindValue(":diagnose",msg.diagnose);
        q.bindValue(":medicine",msg.medicine);
        q.bindValue(":zhuyuanTime",msg.zhuyuanTime);
        q.bindValue(":zhuyuanWard",msg.zhuyuanWard);
        q.bindValue(":year",msg.diagnoseyear);
        q.bindValue(":month",msg.diagnosemonth);
        q.bindValue(":day",msg.diagnoseday);

        if(q.exec()){
            resp.type = MessageType::CHANGE_CASE_PRE_SUCCESS;
        }else{
            resp.type = MessageType::CHANGE_CASE_PRE_FAILED;
        }

        socket->write(Message::toBytes(resp));
    }

    // 医生查看预约情况
    else if (msg.type == MessageType::VIEW_APPOINTMENT){

        QSqlDatabase db = QSqlDatabase::database("conn2");

        if(!db.open()){
            qDebug() << "医生查看预约情况database open failed";
        }

        Message resp;
        QSqlQuery q(QSqlDatabase::database("conn2"));

        q.prepare("select patients.name,patients.gender,patients.age,appointments.year,appointments.month,appointments.day,appointments.hour from appointments,patients where appointments.patient = patients.username and appointments.doctor = :doctor");
        q.bindValue(":doctor",msg.username);

        q.exec();

        QList<QMap<QString,QVariant>> resultlist;
        while(q.next()){
            QMap<QString,QVariant> row;
            row["patientname"] = q.value(0);
            row["patientgender"] = q.value(1);
            row["patientage"] = q.value(2);
            row["year"] = q.value(3);
            row["month"] = q.value(4);
            row["day"] = q.value(5);
            row["hour"] = q.value(6);
            resultlist.append(row);
        }

        QJsonArray jsonArray;
        for(const auto &row : resultlist){
            QJsonObject jsonObj;
            jsonObj["patientname"] = row["patientname"].toString();
            jsonObj["patientgender"] = row["patientgender"].toString();
            jsonObj["patientage"] = row["patientage"].toString();
            jsonObj["year"] = row["year"].toString();
            jsonObj["month"] = row["month"].toString();
            jsonObj["day"] = row["day"].toString();
            jsonObj["hour"] = row["hour"].toString();
            jsonArray.append(jsonObj);
        }

        QJsonObject response;
        response["data"] = jsonArray;
        QJsonDocument doc(response);
        QString jsonResponse = doc.toJson(QJsonDocument::Compact);

        socket->write(jsonResponse.toUtf8());
        socket->flush();
    }

    // 添加医生照片
    else if (msg.type == MessageType::UPDATE_IMAGE){

        QSqlDatabase db = QSqlDatabase::database("conn2");

        if(!db.open()){
            qDebug() << "open database fail";
            return;
        }

        Message resp;

        QSqlQuery q(QSqlDatabase::database("conn2"));
        q.prepare("select username from doctorphotos where username = :username");
        q.bindValue(":username",msg.username);
        q.exec();
        if(!q.next()){
            q.prepare("insert into doctorphotos values(:username,:imgpath)");
            q.bindValue(":username",msg.username);
            q.bindValue(":imgpath",msg.imgPath);

            if(q.exec()){
                resp.type = MessageType::UPDATE_IMAGE_SUCCESS;
            }else{
                resp.type = MessageType::UPDATE_IMAGE_FAILED;
            }

        }else{
            q.prepare("update doctorphotos set imgpath = :imgpath where username = :username");
            q.bindValue(":imgpath",msg.imgPath);
            q.bindValue(":username",msg.username);
            if(q.exec()){
                if(q.numRowsAffected()>0){
                    resp.type = MessageType::UPDATE_IMAGE_SUCCESS;
                }else{
                    resp.type = MessageType::UPDATE_IMAGE_FAILED;
                }
            }
        }

        socket->write(Message::toBytes(resp));

    }

    // 病人查看病例和处方
    else if (msg.type == MessageType::PATIENT_CASE_SEARCH){

        QSqlDatabase db = QSqlDatabase::database("conn2");

        if(!db.open()){
            qDebug()<< "病人查看病例处方";
            return;
        }

        QSqlQuery q(QSqlDatabase::database("conn2"));
        q.prepare("select caseandprescribe.id,doctors.name,caseandprescribe.diagnose,caseandprescribe.medicine,caseandprescribe.zhuyuanTime,caseandprescribe.zhuyuanWard,caseandprescribe.year,caseandprescribe.month,caseandprescribe.day from patients,doctors,caseandprescribe where patients.id = caseandprescribe.patient_id and doctors.username = caseandprescribe.doctor_username and patients.username = :username");

        q.bindValue(":username",msg.username);

        q.exec();

        QJsonArray jsonArray;
        while(q.next()){
            qDebug() << "----id-----"<< q.value(0).toInt();
            QJsonObject jsonObj;
            jsonObj["caseId"] = q.value(0).toString();
            jsonObj["doctorName"] = q.value(1).toString();
            jsonObj["diagnose"] = q.value(2).toString();
            jsonObj["medicine"] = q.value(3).toString();
            jsonObj["zhuyuanTime"] = q.value(4).toString();
            jsonObj["zhuyuanWard"] = q.value(5).toString();
            jsonObj["diagnoseYear"] = q.value(6).toString();
            jsonObj["diagnoseMonth"] = q.value(7).toString();
            jsonObj["diagnoseDay"] = q.value(8).toString();
            jsonArray.append(jsonObj);
        }

        QJsonObject response;
        response["data"] = jsonArray;
        QJsonDocument doc(response);
        QString jsonResponse = doc.toJson(QJsonDocument::Compact);

        socket->write(jsonResponse.toUtf8());
        socket->flush();

    }

    // 医生打卡
    else if (msg.type == MessageType::CHECK_IN_REQUEST){
        QSqlDatabase db = QSqlDatabase::database("conn2");
        if(!db.open()){
            qDebug() << "Open Database Failed";
            return;
        }

        QSqlQuery q(QSqlDatabase::database("conn2"));

        QDateTime now =QDateTime::currentDateTime();
        QString isoString = now.toString("yyyy-MM-dd HH:mm:ss");

        Message resp;

        q.prepare("insert into doctors_check_in values(:username,:check_in_time)");
        q.bindValue(":username",msg.username);
        q.bindValue(":check_in_time",isoString);

        if(q.exec()){
            resp.type = MessageType::CHECK_IN_SUCCESS;
        }else{
            resp.type = MessageType::CHECK_IN_FAILED;
        }

        socket->write(Message::toBytes(resp));
    }

    // 医生查看过往打卡
    else if (msg.type == MessageType::VIEW_CHECK_IN_HISTORY){
        QSqlDatabase db = QSqlDatabase::database("conn2");
        if(!db.open()){
            qDebug() << "医生查看过往打卡opendatabasefailed";
        }

        QSqlQuery q(QSqlDatabase::database("conn2"));

        q.prepare("select check_in_time from doctors_check_in where username = :username");
        q.bindValue(":username",msg.username);

        q.exec();

        QJsonArray jsonArray;
        while(q.next()){
            QJsonObject jsonObj;
            qDebug() << q.value(0).toString();
            jsonObj["time"] = q.value(0).toString();
            jsonArray.append(jsonObj);
        }

        QJsonObject response;
        response["data"] = jsonArray;
        QJsonDocument doc(response);
        QString jsonResponse = doc.toJson(QJsonDocument::Compact);

        socket->write(jsonResponse.toUtf8());
        socket->flush();
    }

    // 退出登录
    else if(msg.type == MessageType::QUIT){
        emit sendToMainThread(msg);
    }

    //发送消息
    else if(msg.type == MessageType::SEND_MESSAGE){
        emit sendToMainThread(msg);
    }

    // 获取历史聊天记录
    else if(msg.type == MessageType::GET_CONVERSATION_HISTORY){

        QSqlDatabase db = QSqlDatabase::database("conn2");
        if(!db.open()){
            qDebug() << "GET_CONVERSATION_HISTORY_OPEN_DATABASE_FAIL";
            return;
        }

        QSqlQuery q(QSqlDatabase::database("conn2"));
        q.prepare("select sender,content from chat where (sender = :username and receiver = :receiver_username) or (sender = :receiver_username and receiver = :username)");
        q.bindValue(":username",msg.username);
        q.bindValue(":receiver_username",msg.receiver_username);

        QString contentToSend = "";
        Message resp;

        q.exec();
        while(q.next()){
            qDebug() << q.value(0).toString() << q.value(1).toString();
            contentToSend.append(q.value(0).toString()+"|"+q.value(1).toString()+"$");
        }

        resp.content = contentToSend;
        resp.type = MessageType::RET_CONVERSATION_HISTORY;

        socket->write(Message::toBytes(resp));
    }

    // 医生添加病人
    else if(msg.type == MessageType::DOCTOR_ADD_NEW_CHAT){

        QSqlDatabase db = QSqlDatabase::database("conn2");
        if(!db.open()){
            qDebug() << "DOCTOR_ADD_NEW_CHAT_OPEN_DATABASE_FAILED";
        }

        QSqlQuery q(QSqlDatabase::database("conn2"));
        Message resp;

        q.prepare("select username from patients where id=:id");
        q.bindValue(":id",msg.patientId);

        q.exec();
        if(q.next()){

            QSqlQuery q2(QSqlDatabase::database("conn2"));

            q2.prepare("insert into friend values(:doctor,:patient)");
            q2.bindValue(":doctor",msg.username);
            q2.bindValue(":patient",q.value(0).toString());
            if(q2.exec()){
                resp.type = MessageType::DOCTOR_ADD_NEW_CHAT_SUCCESS;
            }else{
                resp.type = MessageType::DOCTOR_ADD_NEW_CHAT_FAIL;
            }

        }else{
            resp.type = MessageType::DOCTOR_ADD_NEW_CHAT_FAIL;
        }

        socket->write(Message::toBytes(resp));

    }

    // 医生可聊天列表查询
    else if(msg.type == MessageType::DOCTOR_SEARCH_CHAT_LIST){

        QSqlDatabase db = QSqlDatabase::database("conn2");
        if(!db.open()){
            qDebug() << "DOCTOR_SEARCH_CHAT_LIST_OPENDATABASE_FAILED";
        }

        QSqlQuery q(QSqlDatabase::database("conn2"));

        Message resp;

        q.prepare("select patients.username,patients.name,patients.id from friend,patients where patients.username = friend.patient and friend.doctor = :doctor");
        q.bindValue(":doctor",msg.username);

        q.exec();

        QJsonArray jsonArray;
        while(q.next()){
            qDebug() << q.value(0).toString() << q.value(1).toString();
            QJsonObject jsonObj;
            jsonObj["username"] = q.value(0).toString();
            jsonObj["name"] = q.value(1).toString();
            jsonObj["id"] = q.value(2).toString();
            jsonArray.append(jsonObj);
        }

        QJsonObject response;
        response["data"] = jsonArray;
        QJsonDocument doc(response);
        QString jsonResponse = doc.toJson(QJsonDocument::Compact);

        socket->write(jsonResponse.toUtf8());
        socket->flush();
    }

    // 患者可聊天列表查询
    else if(msg.type == MessageType::PATIENT_SEARCH_CHAT_LIST){
        QSqlDatabase db = QSqlDatabase::database("conn2");
        if(!db.open()){
            qDebug() << "DOCTOR_SEARCH_CHAT_LIST_OPENDATABASE_FAILED";
        }

        QSqlQuery q(QSqlDatabase::database("conn2"));

        Message resp;

        q.prepare("select doctors.username,doctors.name from friend,doctors where doctors.username = friend.doctor and friend.patient = :patient");
        q.bindValue(":patient",msg.username);

        q.exec();

        QJsonArray jsonArray;
        while(q.next()){
            qDebug() << q.value(0).toString() << q.value(1).toString();
            QJsonObject jsonObj;
            jsonObj["username"] = q.value(0).toString();
            jsonObj["name"] = q.value(1).toString();
            jsonArray.append(jsonObj);
        }

        QJsonObject response;
        response["data"] = jsonArray;
        QJsonDocument doc(response);
        QString jsonResponse = doc.toJson(QJsonDocument::Compact);

        socket->write(jsonResponse.toUtf8());
        socket->flush();
    }

    else if(msg.type == MessageType::PATIENT_SEARCH_APPOINTMENT){
        QSqlDatabase db =QSqlDatabase::database("conn2");
        if(!db.open()){
            qDebug() << "FAILFAILFAILFAILFAIL";
        }

        QSqlQuery q(QSqlDatabase::database("conn2"));


        q.prepare("select doctors.name,doctors.department,appointments.year,appointments.month,appointments.day, appointments.hour from appointments,doctors where appointments.doctor = doctors.username and appointments.patient = :username");
        q.bindValue(":username",msg.username);

        q.exec();

        QJsonArray jsonArray;
        while(q.next()){
            qDebug() << q.value(0).toString() << q.value(1).toString();
            QJsonObject jsonObj;
            jsonObj["name"] = q.value(0).toString();
            jsonObj["department"] = q.value(1).toString();
            jsonObj["year"] = q.value(2).toString();
            jsonObj["month"] = q.value(3).toString();
            jsonObj["day"] = q.value(4).toString();
            jsonObj["hour"] = q.value(5).toString();
            jsonArray.append(jsonObj);
        }

        QJsonObject response;
        response["data"] = jsonArray;
        QJsonDocument doc(response);
        QString jsonResponse = doc.toJson(QJsonDocument::Compact);

        socket->write(jsonResponse.toUtf8());
        socket->flush();

    }

}


