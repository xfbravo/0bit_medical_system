#include "chat.h"
#include "ui_chat.h"
#include <QDebug>
#include <QList>
#include <QMessageBox>
#include <QNetworkRequest>
#include <QNetworkAccessManager>
#include <QJsonDocument>
#include <QNetworkReply>
#include <QJsonObject>
#include <QJsonParseError>
#include <QAudioRecorder>
#include <QElapsedTimer>
#include <QTimer>
#include <QAudioFormat>
#include <QAudioInput>
#include <QListWidgetItem>
#include <QGraphicsDropShadowEffect>
#include <uiStyle.h>

Chat::Chat(QTcpSocket *socket,QString username,QString receiverUsername,QString receiverName,QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Chat)
{
    ui->setupUi(this);
    this->setStyleSheet("background-color:#F2F8FC;");
    ui->background->lower();
    ui->tips->setStyleSheet("background:transparent;");

    ui->background->setStyleSheet("background-color:white");

    ui->background->lower();
    ui->background->setStyleSheet(
                "background-color:white;"
                "border-radius: 20px;"
                "border: 1px solid gray;");
    setBtn(ui->back);
    setBtn(ui->pushButton);
    setBtn(ui->sendBtn);

    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0,0,0,150));
    shadow->setOffset(3,3);
    ui->background->setGraphicsEffect(shadow);

    this->setWindowTitle(receiverName);
    this->socket=socket;
    this->username=username;
    this->receiverUsername=receiverUsername;
    Message msg;
    msg.username=username;
    msg.receiver_username=receiverUsername;
    msg.type=MessageType::GET_CONVERSATION_HISTORY;
    socket->write(Message::toBytes(msg));
    qDebug()<<"wait for server to respond...";

    //server respond
    connect(socket,&QTcpSocket::readyRead,this,[=](){
        QByteArray resp=socket->readAll();
        Message msg=Message::fromBytes(resp);
        if(msg.type==MessageType::RET_CONVERSATION_HISTORY)
        {
            QString content=msg.content;
            QList<QString> decodedContent=content.split('$');
            int size = decodedContent.size();
            for(int i=0;i<size-1;i++){
                QList<QString> message =decodedContent[i].split('|');
                QString username=message[0];
                QString sentence=message[1];
                QString you = "You";
                QListWidgetItem *item = new QListWidgetItem(ui->chatText);
                if(username==this->username){
                    ChatBubble *bubble = new ChatBubble(sentence,1,you);
                    item->setSizeHint(bubble->sizeHint());
                    ui->chatText->setItemWidget(item,bubble);
                    ui->chatText->scrollToBottom();

                    //                    ui->conversation->append("\nYou:"+sentence);
                }else if(username==receiverUsername){
                    ChatBubble *bubble = new ChatBubble(sentence,0,receiverName);
                    item->setSizeHint(bubble->sizeHint());
                    ui->chatText->setItemWidget(item,bubble);
                    ui->chatText->scrollToBottom();

                    //                    ui->conversation->append("\n"+receiverName+":"+sentence);
                }

            }
        }else if(msg.type==MessageType::RECEIVE_MESSAGE){
            QString senderUsername=msg.username;
            QString content=msg.content;
            QListWidgetItem *item = new QListWidgetItem(ui->chatText);
            if(senderUsername==receiverUsername){
                ChatBubble *bubble = new ChatBubble(content,0,receiverName);
                item->setSizeHint(bubble->sizeHint());
                ui->chatText->setItemWidget(item,bubble);
                ui->chatText->scrollToBottom();
                //                ui->conversation->append("\n"+receiverName+":"+content);
            }else{
                QMessageBox::information(0,QString("Hint"),QString("你收到一条来自另一用户的消息"));
            }
        }
    });


}

Chat::~Chat()
{
    delete ui;
}

void Chat::on_sendBtn_clicked(){
    QString message=ui->sentence->toPlainText();
    Message msg;
    msg.content=message;
    msg.username=this->username;
    msg.receiver_username=this->receiverUsername;
    msg.type=MessageType::SEND_MESSAGE;
    socket->write(Message::toBytes(msg));
    //    ui->conversation->append("\n"+message);
    QString you = "You";

    QListWidgetItem *item = new QListWidgetItem(ui->chatText);
    ChatBubble *bubble = new ChatBubble(message,1,you);
    item->setSizeHint(bubble->sizeHint());
    ui->chatText->setItemWidget(item,bubble);
    ui->chatText->scrollToBottom();
    ui->sentence->clear();

}

void Chat::on_pushButton_clicked()
{
    QString apiKey = "Y5idDjueiXp7MYnhqpc0X0JP";
    QString secretKey = "1HHN0UytHZFJchLDfjZY9im9ljGREUxu";
    QNetworkAccessManager manager;

    // ===== 1. 配置音频参数 =====
    QAudioFormat format;
    format.setSampleRate(16000);
    format.setChannelCount(1);
    format.setSampleSize(16);
    format.setCodec("audio/pcm");
    format.setByteOrder(QAudioFormat::LittleEndian);
    format.setSampleType(QAudioFormat::SignedInt);

    QAudioDeviceInfo info = QAudioDeviceInfo::defaultInputDevice();
    if (!info.isFormatSupported(format)) {
        format = info.nearestFormat(format);
    }

    // ===== 2. 开始录音保存为PCM =====
    QString pcmFile = "record.pcm";
    QFile pcm(pcmFile);
    if (!pcm.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return;

    QAudioInput audio(info, format);
    audio.start(&pcm);

    // 等待指定时长
    QEventLoop loop;

    QTimer::singleShot(5 * 1000, &loop, [&]() {
        audio.stop();
        pcm.close();
        loop.quit();
    });
    loop.exec();

    // ===== 3. 转换PCM为WAV =====
    QString wavFile = "record.wav";
    QFile wav(wavFile);
    if (!wav.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return ;

    pcm.open(QIODevice::ReadOnly);
    QByteArray pcmData = pcm.readAll();
    pcm.close();

    // 写WAV头（直接内联逻辑）
    int dataSize = pcmData.size();
    int sampleRate = 16000;
    int bitsPerSample = 16;
    int channels = 1;
    int byteRate = sampleRate * channels * bitsPerSample / 8;
    int blockAlign = channels * bitsPerSample / 8;
    int chunkSize = 36 + dataSize;

    QByteArray header;
    header.append("RIFF");
    header.append(reinterpret_cast<const char*>(&chunkSize), 4);
    header.append("WAVE");
    header.append("fmt ");
    int subChunk1Size = 16;
    header.append(reinterpret_cast<const char*>(&subChunk1Size), 4);
    short audioFormat = 1;
    header.append(reinterpret_cast<const char*>(&audioFormat), 2);
    header.append(reinterpret_cast<const char*>(&channels), 2);
    header.append(reinterpret_cast<const char*>(&sampleRate), 4);
    header.append(reinterpret_cast<const char*>(&byteRate), 4);
    header.append(reinterpret_cast<const char*>(&blockAlign), 2);
    header.append(reinterpret_cast<const char*>(&bitsPerSample), 2);
    header.append("data");
    header.append(reinterpret_cast<const char*>(&dataSize), 4);
    wav.write(header);
    wav.write(pcmData);
    wav.close();

    // ===== 4. 获取百度Token =====
    QString token;
    {
        QString url = QString("https://aip.baidubce.com/oauth/2.0/token"
                              "?grant_type=client_credentials"
                              "&client_id=%1"
                              "&client_secret=%2")
                .arg(apiKey, secretKey);

        QUrl qurl(url);


        QNetworkRequest req(qurl);
        QNetworkReply *reply = manager.get(req);

        QEventLoop wait;
        QObject::connect(reply, &QNetworkReply::finished, &wait, &QEventLoop::quit);
        wait.exec();

        QByteArray response = reply->readAll();
        reply->deleteLater();

        QJsonObject json = QJsonDocument::fromJson(response).object();
        token = json["access_token"].toString();
        if (token.isEmpty())
            return;
    }

    // ===== 5. 上传音频进行识别 =====
    QString result;
    {
        QFile file(wavFile);
        if (!file.open(QIODevice::ReadOnly))
            return;
        QByteArray audioData = file.readAll();
        file.close();

        QByteArray base64Data = audioData.toBase64();

        QJsonObject json;
        json["format"] = "wav";
        json["rate"] = 16000;
        json["channel"] = 1;
        json["cuid"] = "testdevice";
        json["token"] = token;
        json["len"] = audioData.size();
        json["speech"] = QString(base64Data);

        QNetworkRequest req(QUrl("https://vop.baidu.com/server_api"));
        req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
        QNetworkReply *reply = manager.post(req, QJsonDocument(json).toJson());

        QEventLoop wait;
        QObject::connect(reply, &QNetworkReply::finished, &wait, &QEventLoop::quit);
        wait.exec();

        QByteArray response = reply->readAll();
        reply->deleteLater();

        QJsonObject resJson = QJsonDocument::fromJson(response).object();
        if (resJson.contains("result")) {
            QStringList results = resJson["result"].toVariant().toStringList();
            if (!results.isEmpty())
                result = results.first();
            ui->sentence->setPlainText(result);
        }
        if (result.isEmpty())
            result = "识别失败：" + QString(response);
    }
    qDebug()<<result;



}

void Chat::on_back_clicked()
{
    receiveMessageDisconnect(socket,this);
    emit back();
    this->close();
}
