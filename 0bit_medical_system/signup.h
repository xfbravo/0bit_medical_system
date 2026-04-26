#ifndef SIGNUP_H
#define SIGNUP_H

#include <QWidget>
#include <QMessageBox>
#include "message.h"
#include <QTcpSocket>
#include <QHostAddress>

namespace Ui {
class SignUp;
}

class SignUp : public QWidget
{
    Q_OBJECT

public:
    explicit SignUp(QWidget *parent = nullptr);
    ~SignUp();

    static bool validateUsername(const QString &username);
    static bool validatePassword(const QString &password);

private slots:
    void on_signup_clicked();

    void on_back_clicked();

signals:
    void back();

private:

    Ui::SignUp *ui;
    QTcpSocket *socket;
    static const QRegularExpression USERNAME_REGEX;
    static const QRegularExpression MEDIUM_PASSWORD_REGEX;

};

#endif // SIGNUP_H
