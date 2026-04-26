#include "chatbubble.h"
#include <QHBoxLayout>
#include <QLabel>

ChatBubble::ChatBubble(const QString &text, bool isMine, const QString &name, QWidget *parent) : QWidget(parent)
{
    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(10,5,10,5);

    QFrame *bubble = new QFrame;
    bubble->setFrameShape(QFrame::NoFrame);
    bubble->setObjectName(isMine?"bubbleMine":"bubbleOther");

    auto *bubbleLayout = new QVBoxLayout(bubble);
    bubbleLayout->setContentsMargins(10,6,10,6);

    QLabel *label = new QLabel(text);
    label->setWordWrap(true);
    label->setStyleSheet("background:transparent");
    label->setTextInteractionFlags(Qt::TextSelectableByMouse);
    QFont font = label->font();
    font.setPointSize(12);
    label->setFont(font);
    bubbleLayout->addWidget(label);

    if(isMine){
        QLabel *nameLabel = new QLabel(name);
        nameLabel->setStyleSheet("color:gray;font-size:10pt;");
        nameLabel->setFixedWidth(60);
        layout->addStretch();
        layout->addWidget(bubble);
        layout->addWidget(nameLabel);
    }else{

        QLabel *nameLabel = new QLabel(name);
        nameLabel->setStyleSheet("color:gray;font-size:10pt;");
        nameLabel->setFixedWidth(60);

        layout->addWidget(nameLabel);
        layout->addWidget(bubble);
        layout->addStretch();

    }

    setStyleSheet(
        "#bubbleMine { background-color:#DCF8C6; border-radius:10px;}"
        "#bubbleOther {background-color:#FFFFFF; border:1px solid #E5E5E5; border-radius:10px;}"
    );

}
