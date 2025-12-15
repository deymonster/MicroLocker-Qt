#-------------------------------------------------
#
# Project created by QtCreator 2023-03-01T12:51:21
#
#-------------------------------------------------

QT       += core gui network dbus

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets serialport

TARGET = MicroLocker
TEMPLATE = app


SOURCES += main.cpp\
        mainwindow.cpp \
    dialog.cpp \
    src/smtpclient.cpp \
    src/quotedprintable.cpp \
    src/mimetext.cpp \
    src/mimeqpformatter.cpp \
    src/mimeqpencoder.cpp \
    src/mimepart.cpp \
    src/mimemultipart.cpp \
    src/mimemessage.cpp \
    src/mimeinlinefile.cpp \
    src/mimehtml.cpp \
    src/mimefile.cpp \
    src/mimecontentformatter.cpp \
    src/mimecontentencoder.cpp \
    src/mimebytearrayattachment.cpp \
    src/mimebase64formatter.cpp \
    src/mimebase64encoder.cpp \
    src/mimeattachment.cpp \
    src/emailaddress.cpp \
    smtp.cpp

# Location of SMTP Library
# unix:!macx:CONFIG(release, debug|release): LIBS += -L . -lSmtpMime
# else:unix:!macx:CONFIG(debug, debug|release): LIBS += -L . -lSmtpMime
#LIBS += -L . -lSmtpMime
#INCLUDEPATH += .
#DEPENDPATH += .

HEADERS  += mainwindow.h \
    dialog.h \
    src/smtpmime_global.h \
    src/smtpclient.h \
    src/quotedprintable.h \
    src/mimetext.h \
    src/mimeqpformatter.h \
    src/mimeqpencoder.h \
    src/mimepart.h \
    src/mimemultipart.h \
    src/mimemessage.h \
    src/mimeinlinefile.h \
    src/mimehtml.h \
    src/mimefile.h \
    src/mimecontentformatter.h \
    src/mimecontentencoder.h \
    src/mimebytearrayattachment.h \
    src/mimebase64formatter.h \
    src/mimebase64encoder.h \
    src/mimeattachment.h \
    src/emailaddress.h \
    src/SmtpMime.h \
    smtp.h

FORMS    += mainwindow.ui \
    COMPortSettings.ui

RESOURCES += \
    MLRes.qrc

CONFIG += exceptions


