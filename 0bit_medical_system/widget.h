#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QPainter>
#include <QMessageBox>
#include <QTcpSocket>
#include <QHostAddress>

#include <findpassword.h>
#include <signup.h>
QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QString username = "",QWidget *parent = nullptr);
    ~Widget();

//    void paintEvent(QPaintEvent *event) override{
//            QPainter painter(this);
//            QPixmap background(":/pic/pic/blue.jpg");
//            painter.drawPixmap(this->rect(),background);
//    }



    SignUp *signup;
    FindPassword *findPassword;

private slots:
    void on_login_clicked();

    void on_forgetpwd_clicked();

    void on_signup_clicked();

private:
    Ui::Widget *ui;
    QTcpSocket *socket;
};
#endif // WIDGET_H
