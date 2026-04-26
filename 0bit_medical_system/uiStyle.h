#ifndef UISTYLE_H
#define UISTYLE_H

#include <QPushButton>
#include <QGraphicsDropShadowEffect>
#include <QEvent>
#include <QLabel>
#include <QLineEdit>
class HoverShadowFilter : public QObject
{
public:
    explicit HoverShadowFilter(QPushButton* btn);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    QPushButton *button;
    QGraphicsDropShadowEffect *shadow;
};

void setBtn(QPushButton* button);
void setBottomTrans(QLabel* label);
void setRetuBtn(QPushButton* button);
void setColoumn(QLabel* label);
void setInput(QLineEdit* input);
#endif // UISTYLE_H
