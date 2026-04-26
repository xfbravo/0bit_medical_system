#ifndef CASEPREVIEW_H
#define CASEPREVIEW_H

#include <QWidget>
#include <QTcpSocket>
#include "message.h"
#include <QDebug>
#include <QListWidget>
namespace Ui {
class CasePreview;
}

class CasePreview : public QWidget
{
    Q_OBJECT

public:
    explicit CasePreview(QTcpSocket *socket,QString username,QWidget *parent = nullptr);
    ~CasePreview();

private slots:
    void on_doctorList_itemClicked(QListWidgetItem *item);

    void on_returnBtn_clicked();

signals:
    void back();

private:
    Ui::CasePreview *ui;
    QTcpSocket *socket;
    QString username;


};

#endif // CASEPREVIEW_H
