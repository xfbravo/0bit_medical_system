#ifndef MYTHREAD_H
#define MYTHREAD_H
#include <QThread>
#include <QObject>
#include <QTcpSocket>
#include <QDebug>

#include <message.h>
#include <QSqlQuery>
#include <QSqlDatabase>
#include <QStandardItemModel>

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

class MyThread : public QThread
{
    Q_OBJECT
public:
    explicit MyThread(QTcpSocket *socket, QString username, QString password, int role, QThread *parent = nullptr);
    void run() override;

signals:
    void sendToMainThread(Message msg);

public slots:
    void clientManageSlot();

private:
    QTcpSocket *socket;
    QString username;
    QString password;
    int role;
};

#endif // MYTHREAD_H
