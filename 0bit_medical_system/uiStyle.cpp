#include "uiStyle.h"

HoverShadowFilter::HoverShadowFilter(QPushButton* btn)
    : QObject(btn), button(btn)
{
    // 阴影效果
    shadow = new QGraphicsDropShadowEffect(btn);
    shadow->setBlurRadius(20);
    shadow->setOffset(0, 4);
    shadow->setColor(QColor(0, 0, 0, 120));
    shadow->setEnabled(false);
    btn->setGraphicsEffect(shadow);
}

bool HoverShadowFilter::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == button) {
        if (event->type() == QEvent::Enter) {
            shadow->setEnabled(true);
        } else if (event->type() == QEvent::Leave) {
            shadow->setEnabled(false);
        }
    }
    return QObject::eventFilter(watched, event);
}

void setBottomTrans(QLabel* label)
{
    label->setStyleSheet("background-color: transparent;");
}

void setBtn(QPushButton *button)
{
    button->setStyleSheet(
        "QPushButton {"
        "    background-color: #99DBEF;"
        "    color: black;"
        "    border: 2px solid #003366;"
        "    border-radius: 8px;"
        "    padding: 6px 12px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #4DA6FF;"
        "}"
    );
    button->installEventFilter(new HoverShadowFilter(button));
}


void setInput(QLineEdit* input)
{
    input->setStyleSheet(
                "QLineEdit{"
                "border: 1px solid ;"
                "border-radius: 8px;"
                "}"
                "QLineEdit:focus{"
                "border: 2px solid gray;"
                "}"
     );
}


void setRetuBtn(QPushButton* button)
{
    button->setGeometry(20,10,201,81);
}

void setColoumn(QLabel* label)
{
    QPixmap pix2(":/pic/blue1.jpg");
    label->setPixmap(pix2.scaled(
                              label->size(),
                              Qt::IgnoreAspectRatio,
                              Qt::SmoothTransformation
                              ));
}
