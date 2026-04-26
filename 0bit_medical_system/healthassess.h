#ifndef HEALTHASSESS_H
#define HEALTHASSESS_H

#include <QWidget>
#include <QtSerialPort>
#include <QSerialPortInfo>
#include <QDebug>
#include <QtCharts>

QT_BEGIN_NAMESPACE
namespace Ui { class healthassess; }
QT_END_NAMESPACE

class healthassess : public QWidget
{
    Q_OBJECT

public:
    healthassess(QWidget *parent = nullptr);
    ~healthassess();

private:
    Ui::healthassess *ui;

    QString assessprocess(int height, int weight,
                          int heartrate, int bloodpre_high,
                          int bloodpre_low, int lung,
                          const QString& sex, int temp,
                          bool heightok, bool weightok, bool heartok,
                          bool presshighok, bool presslowok,
                          bool lungok, bool tempaok);

    QString sex;
    int intheight;
    int intweight;
    int intheartrate;
    int intbloodpre_high;
    int intbloodpre_low;
    double inttemp;
    int intlung;

    QSerialPort *serial;
    QChartView *radarView = nullptr;

signals:
    void back();

private slots:
    void on_startAssessBtn_clicked();
    void on_returnBtn_clicked();
    void on_pushButton_clicked();
    void ReadData();
    void on_drawPicBtn_clicked();
    void on_startAssessBtn_2_clicked();
};
#endif // HEALTHASSESS_H
