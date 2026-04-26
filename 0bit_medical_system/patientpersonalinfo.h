#ifndef PATIENTPERSONALINFO_H
#define PATIENTPERSONALINFO_H

#include <QWidget>

namespace Ui {
class patientPersonalInfo;
}

class patientPersonalInfo : public QWidget
{
    Q_OBJECT

public:
    explicit patientPersonalInfo(QWidget *parent = nullptr);
    ~patientPersonalInfo();

private:
    Ui::patientPersonalInfo *ui;
};

#endif // PATIENTPERSONALINFO_H
