#ifndef MESSAGE_H
#define MESSAGE_H
#include <qiodevice.h>
#include <qdatastream.h>
#include <QDebug>
enum class MessageType : int{

    //注册请求
    REGISTER_REQUEST=0,
    REGISTER_SUCCESS,
    REGISTER_FAILED,

    //登录请求
    LOGIN_REQUEST=10,
    LOGIN_SUCCESS,
    LOGIN_FAILED,

    //预约挂号
    APPOINTMENT_CREATE=20,
    APPOINTMENT_SUCCESS,
    APPOINTMENT_FAILED,

    //
    DOCTOR_APPTS_QUERY=30,
    DOCTOR_APPTS_RESULT,

    //实时沟通相关
    SEND_MESSAGE=40,
    RECEIVE_MESSAGE,
    RECEIVER_OFFLINE,
    SEND_SUCCESS,

    //医生、患者修改个人信息
    CHANGE_INFO_PATIENT=50,
    CHANGE_INFO_DOCTOR,
    CHANGE_INFO_PATIENT_SUCCESS,
    CHANGE_INFO_DOCTOR_SUCCESS,
    CHANGE_INFO_PATIENT_FAILED,
    CHANGE_INFO_DOCTOR_FAILED,

    //退出登录
    QUIT = 60,
    QUIT_SUCCESS,

    //查询医生、患者个人信息
    SEARCH_DOCTOR_INFO=70,
    SEARCH_PATIENT_INFO,
    SEARCH_PATIENT_INFO_SUCCESS,
    SEARCH_PATIENT_INFO_FAILED,
    SEARCH_DOCTOR_INFO_SUCCESS,
    SEARCH_DOCTOR_INFO_FAILED,

    //医生请假
    DOCTOR_ABSENCE_REQUEST=80,
    DOCTOR_ABSENCE_REQUEST_RESULT_SUCCESS,
    DOCTOR_ABSENCE_REQUEST_RESULT_FAILED,
    CHECK_IN_REQUEST,
    CHECK_IN_SUCCESS,
    CHECK_IN_FAILED,
    VIEW_CHECK_IN_HISTORY,
    VIEW_CHECK_IN_HISTORY_SUCCESS,
    VIEW_CHECK_IN_HISTORY_FAILED,

    //医生端发布病例和处方
    CHANGE_CASE_PRE = 90,
    CHANGE_CASE_PRE_SUCCESS,
    CHANGE_CASE_PRE_FAILED,

    //医生端查看预约情况
    VIEW_APPOINTMENT = 100,
    VIEW_APPOINTMENT_SUCCESS,
    VIEW_APPOINTMENT_FAILED,

    UPDATE_IMAGE = 110,
    UPDATE_IMAGE_SUCCESS,
    UPDATE_IMAGE_FAILED,

    //
    PATIENT_CASE_SEARCH = 120,

    AVAILABLE_DOCTOR_SEARCH = 130,

    DOCTOR_SEARCH_CHAT_LIST = 140,
    DOCTOR_ADD_NEW_CHAT,
    DOCTOR_ADD_NEW_CHAT_SUCCESS,
    DOCTOR_ADD_NEW_CHAT_FAIL,
    GET_CONVERSATION_HISTORY,
    RET_CONVERSATION_HISTORY,
    PATIENT_SEARCH_CHAT_LIST,

    PATIENT_SEARCH_APPOINTMENT = 150,

    ERROR_MSG = 1000
};

struct Message{

    MessageType type = MessageType::ERROR_MSG;
    QString username="";
    QString password="";
    int role = 0;
    int receiver_role = 0;
    QString receiver_username="";

    int patientId = 0;
    int doctorId = 0;

    QString info = QString("");
    QString content = "";

    QString age = "";
    QString name = "";
    QString gender = "";
    QString address = "";
    QString phone = "";

    QString department = "";
    int mornStartTime=0;
    int mornEndTime=12;
    int aftnStartTime=13;
    int aftnEndTime=24;

    int absenceYear=2025;
    int absenceMonth=1;
    int absenceDay=1;

    int appointmentYear=2025;
    int appointmentMonth=1;
    int appointmentDay=1;
    int appointmentHour=0;

    QString absenceReason="";

    QString diagnose = ""; // 诊断
    QString medicine = ""; // 药名
    QString zhuyuanTime = "";
    QString zhuyuanWard = "";
    // 请求发出的时间
    int diagnoseyear = 2025;
    int diagnosemonth =1;
    int diagnoseday=1;

    QString imgPath = "";

    QString emergencyPhone = "";



    static QByteArray toBytes(const Message &m){
        QByteArray buf;
        QDataStream out(&buf, QIODevice::WriteOnly);

        out << static_cast<int>(m.type);
        out <<m.username << m.password <<m.role << m.receiver_role << m.receiver_username;
        out <<m.patientId << m.doctorId << m.info <<m.content;
        out << m.age << m.name << m.gender << m.address << m.phone << m.department;
        out << m.mornStartTime << m.mornEndTime << m.aftnStartTime << m.aftnEndTime;
        out << m.absenceYear << m.absenceMonth << m.absenceDay ;
        out << m.appointmentYear << m.appointmentMonth << m.appointmentDay << m.appointmentHour;
        out << m.absenceReason;
        out << m.diagnose << m.medicine << m.zhuyuanTime << m.zhuyuanWard;
        out << m.diagnoseyear << m.diagnosemonth << m.diagnoseday;
        out << m.imgPath << m.emergencyPhone;

        return buf;
    }

    static Message fromBytes(const QByteArray &ba){
        Message m;
        QDataStream in(ba);

        int t;
        in >> t;
        m.type = static_cast<MessageType>(t);
        in >> m.username >> m.password >> m.role>>m.receiver_role >> m.receiver_username;
        in >> m.patientId >> m.doctorId >> m.info >>m.content;
        in >> m.age >> m.name >> m.gender >> m.address >> m.phone >> m.department;
        in >> m.mornStartTime >> m.mornEndTime >> m.aftnStartTime >> m.aftnEndTime;
        in >> m.absenceYear >> m.absenceMonth >> m.absenceDay ;
        in >> m.appointmentYear >> m.appointmentMonth >> m.appointmentDay >> m.appointmentHour;
        in >> m.absenceReason;
        in >> m.diagnose >> m.medicine >> m.zhuyuanTime >> m.zhuyuanWard;
        in >> m.diagnoseyear >> m.diagnosemonth >> m.diagnoseday;
        in >> m.imgPath >> m.emergencyPhone;

        return m;
    }

    void print() const{
        qDebug() << "message:"
                 << "type=" << static_cast<int>(type)
                 << "username=" << username
                 << "password=" << password
                 << "role=" << role
                 <<"patientid=" << patientId
                 <<"doctorid=" << doctorId
                 <<"info=" <<info;
    }

    Message serverReplyMessage(MessageType messageType){
        Message msg;
        msg.type = messageType;
        return msg;
    }
};

#endif // MESSAGE_H
