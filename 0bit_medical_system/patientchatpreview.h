#ifndef PATIENTCHATPREVIEW_H
#define PATIENTCHATPREVIEW_H

#include <QWidget>
#include <QTcpSocket>
#include<QListWidget>
namespace Ui {
class PatientChatPreview;
}

class PatientChatPreview : public QWidget
{
    Q_OBJECT

public:
    explicit PatientChatPreview(QTcpSocket *socket,QString username,QWidget *parent = nullptr);
    ~PatientChatPreview();

private slots:
    void on_doctorList_itemClicked(QListWidgetItem *item);

    void on_returnBtn_clicked();

signals:
    void back();

private:
    Ui::PatientChatPreview *ui;
    QTcpSocket *socket;
    QString username;
};

#endif // PATIENTCHATPREVIEW_H
