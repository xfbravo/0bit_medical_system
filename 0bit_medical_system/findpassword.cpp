#include "findpassword.h"
#include "ui_findpassword.h"

FindPassword::FindPassword(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FindPassword)
{
    ui->setupUi(this);
    this->setStyleSheet("background-color:#F2F8FC;");
    setBtn(ui->backBtn);
    setBtn(ui->validBtn);
    setBtn(ui->findBtn);
    setInput(ui->validationEdit);
    setInput(ui->usernameEdit);
    setInput(ui->mailEdit);
    ui->WhiteWindow->lower();
    ui->WhiteWindow->setStyleSheet(
                "background-color:white;"
                "border-radius: 20px;"
                "border: 1px solid gray;");
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0,0,0,150));
    shadow->setOffset(3,3);
    ui->WhiteWindow->setGraphicsEffect(shadow);
    setBottomTrans(ui->label);
    setBottomTrans(ui->label_2);
    setBottomTrans(ui->label_3);
    setBottomTrans(ui->label_4);
    setBottomTrans(ui->label_5);
    ui->patientBtn->setStyleSheet("background-color: transparent;");
    ui->doctorBtn->setStyleSheet("background-color: transparent;");
}

FindPassword::~FindPassword()
{
    delete ui;
}

void FindPassword::on_findBtn_clicked()
{
    //
    if(true){
        emit findPasswordOrBack();
    }else{

    }
}

void FindPassword::on_backBtn_clicked()
{
    emit findPasswordOrBack();
}
