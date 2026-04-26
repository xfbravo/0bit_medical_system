QT  += core gui network serialport charts multimedia multimediawidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    absence.cpp \
    appointment.cpp \
    appointmenthistory.cpp \
    appointmentwindow.cpp \
    case.cpp \
    caseandprescribe.cpp \
    casepreview.cpp \
    chat.cpp \
    chatbubble.cpp \
    doctoraddnewchat.cpp \
    doctorappointment.cpp \
    doctorchatpreview.cpp \
    doctorinfo.cpp \
    doctorwd.cpp \
    findpassword.cpp \
    healthassess.cpp \
    main.cpp \
    message.cpp \
    patientchatpreview.cpp \
    patientwindow.cpp \
    signup.cpp \
    uiStyle.cpp \
    widget.cpp

HEADERS += \
    absence.h \
    appointment.h \
    appointmenthistory.h \
    appointmentwindow.h \
    case.h \
    caseandprescribe.h \
    casepreview.h \
    chat.h \
    chatbubble.h \
    doctoraddnewchat.h \
    doctorappointment.h \
    doctorchatpreview.h \
    doctorinfo.h \
    doctorwd.h \
    findpassword.h \
    healthassess.h \
    message.h \
    patientchatpreview.h \
    patientwindow.h \
    signup.h \
    uiStyle.h \
    widget.h

FORMS += \
    absence.ui \
    appointment.ui \
    appointmenthistory.ui \
    appointmentwindow.ui \
    case.ui \
    caseandprescribe.ui \
    casepreview.ui \
    chat.ui \
    doctoraddnewchat.ui \
    doctorappointment.ui \
    doctorchatpreview.ui \
    doctorinfo.ui \
    doctorwd.ui \
    findpassword.ui \
    healthassess.ui \
    patientchatpreview.ui \
    patientwindow.ui \
    signup.ui \
    widget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    pic.qrc

DISTFILES += \
    pic/registerpic.jpg
