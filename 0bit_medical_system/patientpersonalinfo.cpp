#include "patientpersonalinfo.h"
#include "ui_patientpersonalinfo.h"

patientPersonalInfo::patientPersonalInfo(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::patientPersonalInfo)
{
    ui->setupUi(this);
}

patientPersonalInfo::~patientPersonalInfo()
{
    delete ui;
}
