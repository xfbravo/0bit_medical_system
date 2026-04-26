#include "healthassess.h"
#include "ui_healthassess.h"
#include "QMessageBox"
#include <QtCharts>
#include <uiStyle.h>

healthassess::healthassess(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::healthassess)
{
    ui->setupUi(this);

    setBtn(ui->returnBtn);
    setBtn(ui->pushButton);
    setBtn(ui->startAssessBtn);
    setRetuBtn(ui->returnBtn);
    setColoumn(ui->column);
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
    setBottomTrans(ui->label_2);
    setBottomTrans(ui->label);
    setBottomTrans(ui->in_lung);
    setBottomTrans(ui->in_temp);
    setBottomTrans(ui->in_height);
    setBottomTrans(ui->in_weight);
    setBottomTrans(ui->in_heartrate);
    setBottomTrans(ui->in_bloodpre_low);
    setBottomTrans(ui->in_bloodpre_high);
    setInput(ui->sex);
    setInput(ui->height);
    setInput(ui->weight);
    setInput(ui->heartrate);
    setInput(ui->lung);
    setInput(ui->temp);
    setInput(ui->bloodpre_low);
    setInput(ui->bloodpre_high);
    setBtn(ui->startAssessBtn_2);


    serial = new QSerialPort;

    connect(serial,&QSerialPort::readyRead,this,&healthassess::ReadData);

    ui->column->lower();
    this->setStyleSheet("background-color:#F2F8FC");
    QTimer *timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,[=](){
       ui->timeLabel->setText(QDateTime::currentDateTime().toString("现在是yyyy年MM月dd日hh:mm:ss"));
    });
    timer->start(1000);
    ui->timeLabel->setStyleSheet("background: transparent;");
    ui->welcomeLabel->setStyleSheet("background:transparent");
}

QString healthassess::assessprocess(int height, int weight,
                                    int heartrate, int bloodpre_high,
                                    int bloodpre_low, int lung,
                                    const QString& sex, int temp,
                                    bool heightok, bool weightok, bool heartok,
                                    bool presshighok, bool presslowok,
                                    bool lungok, bool tempok)
{
    QString assessment;

    // 性别验证
    QString Sexstr = sex.trimmed();
    if (Sexstr != "男" && Sexstr != "女") {
        assessment = "请输入“男”或“女”";
        return assessment;
    }

    // 参数有效性验证
    if (!heightok) {
        assessment = "身高请输入整数。";
        return assessment;
    }
    if (!weightok) {
        assessment = "体重请输入整数。";
        return assessment;
    }
    if (!heartok) {
        assessment = "心率请输入整数。";
        return assessment;
    }
    if (!presshighok) {
        assessment = "血压高压请输入整数。";
        return assessment;
    }
    if (!presslowok) {
        assessment = "血压低压请输入整数。";
        return assessment;
    }
    if (!lungok) {
        assessment = "肺活量请输入整数。";
        return assessment;
    }

    if(!tempok){
        assessment = "体温请输入小数";
        return assessment;
    }


    double heightmeter = height / 100.0; // 将身高转换为米
    double bmi = weight / (heightmeter * heightmeter);

    // BMI
    if (bmi < 18.5) {
        assessment += "您的体质指数 (BMI) 为 " + QString::number(bmi, 'f', 1) + "，体重过低，需增加营养\n";
    } else if (bmi >= 18.5 && bmi < 24.9) {
        assessment += "您的体质指数 (BMI) 为 " + QString::number(bmi, 'f', 1) + "，属于正常范围\n";
    } else if (bmi >= 24.9 && bmi < 30.0) {
        assessment += "您的体质指数 (BMI) 为 " + QString::number(bmi, 'f', 1) + "，超重，注意控制饮食，减肥\n";
    } else {
        assessment += "您的体质指数(BMI) 为 " + QString::number(bmi, 'f', 1) + "，肥胖，需严格控制饮食，尽快减肥\n";
    }

    // 肺活量评估
    switch (Sexstr == "男" ? 1 : 2)  {
    case 1:
        if (lung < 3500) {
            assessment += "您的肺活量偏低,需加强锻炼\n";
        } else if (lung >= 3500 && lung <= 5000) {
            assessment += "您的肺活量在正常范围内\n";
        } else {
            assessment += "恭喜您，您的肺活量高于一般水平\n";
        }
        break;
    case 2:
        if (lung < 2500) {
            assessment += "您的肺活量偏低,需加强锻炼\n";
        } else if (lung >= 2500 && lung <= 4000) {
            assessment += "您的肺活量在正常范围内\n";
        } else {
            assessment += "恭喜您，您的肺活量高于一般水平\n";
        }
        break;
    }

    // 血压评估
    if (bloodpre_high < 90 || bloodpre_low < 60) {
        assessment += "您的血压偏低，适当增加水分和盐分摄入，避免久站或突然改变体位\n";
    } else if (bloodpre_high >= 90 && bloodpre_high <= 139 && bloodpre_low >= 60 && bloodpre_low <= 89) {
        assessment += "您的血压在正常范围内\n";
    } else {
        assessment += "您的血压偏高，需限盐、控制体重、戒烟限酒\n";
    }

    // 心率评估
    if (heartrate < 60) {
        assessment += "您的心率过慢\n";
    } else if (heartrate >= 60 && heartrate <= 100) {
        assessment += "您的心率正常\n";
    } else {
        assessment += "您的心率过快\n";
    }

    // 体温评估
    if (temp < 36.1) {
        assessment += "您的体温偏低\n";
    } else if (temp >= 36.1 && temp <= 37.2) {
        assessment += "您的体温正常\n";
    } else {
        assessment += "您的体温偏高\n";
    }

    return assessment;
}

void healthassess::on_startAssessBtn_clicked()
{
    sex = ui->sex->text();
    QString height = ui->height->text();
    QString weight = ui->weight->text();
    QString heartrate = ui->heartrate->text();
    QString bloodpre_high = ui->bloodpre_high->text();
    QString bloodpre_low = ui->bloodpre_low->text();
    QString temp = ui->temp->text();
    QString lung = ui->lung->text();

    // 类型转换，bool 量用于判断转换是否成功
    bool heightok, weightok, heartok, presshighok, presslowok, tempok, lungok;
    intheight=height.toInt(&heightok);
    intweight=weight.toInt(&weightok);
    intheartrate= heartrate.toInt(&heartok);
    intbloodpre_high=bloodpre_high.toInt(&presshighok);
    intbloodpre_low=bloodpre_low.toInt(&presslowok);
    inttemp=temp.toDouble(&tempok);
    intlung=lung.toInt(&lungok);

    QString assessment = assessprocess(intheight, intweight,
                                       intheartrate, intbloodpre_low,
                                       intbloodpre_high, intlung,
                                       sex, inttemp,
                                       heightok, weightok, heartok,
                                       presshighok, presslowok,
                                       lungok, tempok);
    QMessageBox::information(this, "健康评估结果", assessment);
}
healthassess::~healthassess()
{
    delete ui;
}


void healthassess::on_returnBtn_clicked()
{
    emit back();
    this->hide();
}

void healthassess::on_pushButton_clicked()
{
    serial->setPortName("ttyS1");
    serial->setBaudRate(QSerialPort::Baud9600);
    serial->setDataBits(QSerialPort::Data8);
    serial->setParity(QSerialPort::NoParity);
    serial->setStopBits(QSerialPort::OneStop);
    serial->setFlowControl(QSerialPort::NoFlowControl);

    bool info = serial->open(QIODevice::ReadWrite);

    if(info == true){
        qDebug() << "success";
    }else{
        qDebug() << "false";
    }

}

void healthassess::ReadData(){

    qDebug() << "success2";
    QByteArray buf = serial->readAll();
    QString text = QString::fromUtf8(buf).trimmed();
    QRegularExpression resg("sg(\\d+)");
    QRegularExpression retz("tz(\\d+)");
    QRegularExpression rexl("xl(\\d+)");
    QRegularExpression retw("tw(\\d+\\.\\d+)");
    QRegularExpression refhl("fhl(\\d+)");
    QRegularExpression regy("gy(\\d+)");
    QRegularExpression redy("dy(\\d+)");

    QRegularExpressionMatch match1 = resg.match(text);
    QRegularExpressionMatch match2 = retz.match(text);
    QRegularExpressionMatch match3 = rexl.match(text);
    QRegularExpressionMatch match4 = retw.match(text);
    QRegularExpressionMatch match5 = refhl.match(text);
    QRegularExpressionMatch match6 = regy.match(text);
    QRegularExpressionMatch match7 = redy.match(text);

    if(match1.hasMatch()){
        QString height = match1.captured(1);
        ui->height->setText(height);
    }
    if(match2.hasMatch()){
        QString weight = match2.captured(1);
        ui->weight->setText(weight);
    }
    if(match3.hasMatch()){
        QString heart = match3.captured(1);
        ui->heartrate->setText(heart);
    }
    if(match4.hasMatch()){
        QString tw = match4.captured(1);
        ui->temp->setText(tw);
    }
    if(match5.hasMatch()){
        QString fhl = match5.captured(1);
        ui->lung->setText(fhl);
    }
    if(match6.hasMatch()){
        QString gy = match6.captured(1);
        ui->bloodpre_high->setText(gy);
    }
    if(match7.hasMatch()){
        QString dy = match7.captured(1);
        ui->bloodpre_low->setText(dy);
    }

}


void healthassess::on_drawPicBtn_clicked()
{

}

void healthassess::on_startAssessBtn_2_clicked()
{
    if(!radarView){
        qDebug() << "11111111111111";
//        QChart *chart = new QChart();
        QPolarChart *radar = new QPolarChart();

        QStringList labels = {"BMI","肺活量","静息心率", "高压" ,"低压","体温"};
        QVector<double> maxValues = {40,8000,120,200,120,42};
        QVector<double> minValues = {10,1000,40,80,50,34.5};
        QVector<double> userValues = {static_cast<double>(intweight)/((intheight/100.0)*(intheight/100.0)),static_cast<double>(intlung),static_cast<double>(intheartrate),static_cast<double>(intbloodpre_high),static_cast<double>(intbloodpre_low),inttemp};

        QMap<QString,QVector<double>> standardMap;
        standardMap["男"] = {21.5,4500,60,120,80,36.8};
        standardMap["女"] = {21,3200,62,115,75,36.6};

        QString gender = this->ui->sex->text();

        int count = labels.size();

        radar->setTitle(QString("健康指标雷达图"));

        QCategoryAxis *angleAxis = new QCategoryAxis();
        for(int i = 0; i<count; i++){
            double angle = (360.0/count)*i;
            angleAxis->append(labels[i],angle);
        }

        angleAxis->setRange(0,360);
        radar->addAxis(angleAxis,QPolarChart::PolarOrientationAngular);

        QValueAxis *radialAxis = new QValueAxis();
        radialAxis->setRange(0,100);
        radialAxis->setTickCount(6);
        radar->addAxis(radialAxis,QPolarChart::PolarOrientationRadial);

        auto normalize = [&](double value,double min, double max){
            return (value-min)/(max-min)*100;
        };

        // 3. 标准值线
        // ===========================
        QLineSeries *standardSeries = new QLineSeries();
        QVector<double> standardValues = standardMap[gender];
        for (int i = 0; i < count; i++) {
            double normalized = normalize(standardValues[i], minValues[i], maxValues[i]);
            double angle = (360.0 / count) * i;
            standardSeries->append(angle, normalized);
        }
        standardSeries->append(360, normalize(standardValues[0], minValues[0], maxValues[0])); // 闭合
        standardSeries->setName("标准值");
        QPen penStd(Qt::green);
        penStd.setWidth(2);
        standardSeries->setPen(penStd);
        standardSeries->setBrush(QColor(0, 255, 0, 80)); // 半透明填充
        radar->addSeries(standardSeries);
        standardSeries->attachAxis(angleAxis);
        standardSeries->attachAxis(radialAxis);

        // ===========================
        // 4. 用户值线
        // ===========================
        QLineSeries *userSeries = new QLineSeries();
        for (int i = 0; i < count; i++) {
            double normalized = normalize(userValues[i], minValues[i], maxValues[i]);
            double angle = (360.0 / count) * i;
            userSeries->append(angle, normalized);
        }
        userSeries->append(360, normalize(userValues[0], minValues[0], maxValues[0]));
        userSeries->setName("用户输入");
        QPen penUser(Qt::red);
        penUser.setWidth(2);
        userSeries->setPen(penUser);
        userSeries->setBrush(QColor(255, 0, 0, 80));
        radar->addSeries(userSeries);
        userSeries->attachAxis(angleAxis);
        userSeries->attachAxis(radialAxis);

        // ===========================
        // 5. 显示
        // ===========================
        radarView = new QChartView(radar,this);
        radarView->setFixedSize(800,800);
        auto *container = new QWidget();
        auto *layout = new QVBoxLayout(container);
        layout->setContentsMargins(0,0,0,0);
        layout->addWidget(radarView);
        container->show();

    }
}
