#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QTcpServer>
#include <QHostAddress>
#include <QNetworkInterface>
#include <QDebug>
#include <QMessageBox>
#include <QTcpSocket>
#include <QIntValidator>
#include <message.h>
#include <mythread.h>
#include <qdatetime.h>

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

    void init();
    void handleLogin(QTcpSocket *client,const Message &msg);
    void handleRegister(QTcpSocket *client,const Message &msg);

private slots:
    void on_linkServer_clicked();
    void onNewConnection();
    void threadMessageHandler(Message msg);


private:
    Ui::Widget *ui;
    QTcpServer *server;
    QHash<QString,QTcpSocket*> table;
};
#endif // WIDGET_H
