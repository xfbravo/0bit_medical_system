#ifndef FINDPASSWORD_H
#define FINDPASSWORD_H

#include <uiStyle.h>
#include <QWidget>

namespace Ui {
class FindPassword;
}

class FindPassword : public QWidget
{
    Q_OBJECT

public:
    explicit FindPassword(QWidget *parent = nullptr);
    ~FindPassword();

private slots:
    void on_findBtn_clicked();

    void on_backBtn_clicked();

signals:
    void findPasswordOrBack();

private:
    Ui::FindPassword *ui;
};

#endif // FINDPASSWORD_H
