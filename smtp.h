#ifndef SMTP_H
#define SMTP_H


//#include <QtNetwork/QAbstractSocket>
//#include <QtNetwork/QSslSocket>
//#include <QNetworkConfiguration>

#include <QString>
#include <QTextStream>
#include <QDebug>
#include <QErrorMessage>
#include <QMessageBox>
#include <QByteArray>
#include <QFileDialog>
#include <QTextEdit>
//#include <QFileInfo>
#include "src/SmtpMime.h"


class MainWindow;

class Smtp : public QObject
{
    Q_OBJECT


public:
    Smtp();
    ~Smtp();

    void sendMail(const QString &hostport, const QString &subject, const QString &to, const QString &from, const QString &html,
                  const QString &user,const QString &password, const QStringList &uiattachments, bool ssl=0, bool auth=1);

    static EmailAddress stringToEmail(const QString & str);


signals:
//    void status( const QString &);

private slots:


private:
void errorMessage(const QString & message);

};
#endif
