#ifndef CASE_H
#define CASE_H
#include "QTcpSocket"
#include <QWidget>
#include<QListWidget>
namespace Ui {
class Case;
}

class Case : public QWidget
{
    Q_OBJECT

public:
    explicit Case(QListWidgetItem *item,QWidget *parent = nullptr);
    ~Case();

private slots:
    void on_returnBtn_clicked();

private:
    Ui::Case *ui;
    QTcpSocket *socket;
    QString username;

signals:
    void back();
};

#endif // CASE_H
