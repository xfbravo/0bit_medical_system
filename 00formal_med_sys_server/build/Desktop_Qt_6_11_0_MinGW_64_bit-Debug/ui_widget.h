/********************************************************************************
** Form generated from reading UI file 'widget.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGET_H
#define UI_WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Widget
{
public:
    QLineEdit *ipEdit;
    QLineEdit *portEdit;
    QLabel *label;
    QLabel *label_2;
    QPushButton *linkServer;
    QTextEdit *tips;

    void setupUi(QWidget *Widget)
    {
        if (Widget->objectName().isEmpty())
            Widget->setObjectName("Widget");
        Widget->resize(800, 600);
        ipEdit = new QLineEdit(Widget);
        ipEdit->setObjectName("ipEdit");
        ipEdit->setGeometry(QRect(80, 110, 161, 29));
        portEdit = new QLineEdit(Widget);
        portEdit->setObjectName("portEdit");
        portEdit->setGeometry(QRect(420, 110, 113, 29));
        label = new QLabel(Widget);
        label->setObjectName("label");
        label->setGeometry(QRect(40, 110, 80, 21));
        label_2 = new QLabel(Widget);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(340, 110, 80, 21));
        linkServer = new QPushButton(Widget);
        linkServer->setObjectName("linkServer");
        linkServer->setGeometry(QRect(280, 190, 106, 30));
        tips = new QTextEdit(Widget);
        tips->setObjectName("tips");
        tips->setGeometry(QRect(80, 290, 501, 241));

        retranslateUi(Widget);

        QMetaObject::connectSlotsByName(Widget);
    } // setupUi

    void retranslateUi(QWidget *Widget)
    {
        Widget->setWindowTitle(QCoreApplication::translate("Widget", "Widget", nullptr));
        portEdit->setText(QCoreApplication::translate("Widget", "9999", nullptr));
        label->setText(QCoreApplication::translate("Widget", "ip", nullptr));
        label_2->setText(QCoreApplication::translate("Widget", "\347\253\257\345\217\243\345\217\267", nullptr));
        linkServer->setText(QCoreApplication::translate("Widget", "\345\274\200\345\220\257\346\234\215\345\212\241\345\231\250", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Widget: public Ui_Widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGET_H
