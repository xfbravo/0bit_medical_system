#include "widget.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    //init sql
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE","conn1");
        db.setDatabaseName("medical22.db");
        if( !db.open() ) {
            QMessageBox box;
            box.setText("open database fail");
            return false;
        }
        QSqlQuery query(QSqlDatabase::database("conn1"));
        query.exec("create table patients(id integer primary key, username varchar(20), password varchar(20),role varchar(20),name varchar(20),gender varchar(20), phone varchar(20) ,address varchar(20), age varchar(20), emergencyphone varchar(20))");
        query.exec("create table doctors(id integer primary key, username varchar(20), password varchar(20),role varchar(20), name varchar(20),department varchar(20) ,mornsw integer,"
                   "mornew integer, aftnsw integer, aftnew integer)");
        query.exec("create table doctors_absence(username varchar(20), year integer, month integer, day integer, reason varchar(100))");
        query.exec("create table appointments(id integer primary key, patient varchar(20), doctor varchar(20),"
                   "year integer, month integer, day integer, hour integer)");
        query.exec("create table caseandprescribe(id integer primary key,doctor_username varchar(20),patient_id integer,diagnose varchar(100),medicine varchar(100),"
                   "zhuyuanTime varchar(20),zhuyuanWard varchar(20),year integer,month integer, day integer)");
        query.exec("create table doctorphotos(username varchar(20) primary key, imgpath varchar(200) )");

        query.exec("create table doctors_check_in(username varchar(20),check_in_time varchar(50))");

        query.exec("create table chat(sender varchar(20),receiver varchar(20), content varchar(200), status integer)");

        query.exec("create table friend(doctor varchar(20), patient varchar(20), primary key(doctor,patient))");



    Widget w;
    w.show();
    return a.exec();
}
