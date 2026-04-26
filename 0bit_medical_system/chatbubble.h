#ifndef CHATBUBBLE_H
#define CHATBUBBLE_H

#include <QWidget>

class ChatBubble : public QWidget
{
    Q_OBJECT
public:
    explicit ChatBubble(const QString &text, bool isMine ,const QString &name="" ,QWidget *parent = nullptr);

signals:

};

#endif // CHATBUBBLE_H
