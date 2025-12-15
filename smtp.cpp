#include "smtp.h"

EmailAddress Smtp::stringToEmail(const QString &str)
{
    int p1 = str.indexOf("<");
    int p2 = str.indexOf(">");

    if (p1 == -1)
    {
        // no name, only email address
        return EmailAddress(str);
    }
    else
    {
        return EmailAddress(str.mid(p1 + 1, p2 - p1 - 1), str.left(p1));
    }

}


Smtp::Smtp()
{

}

void Smtp::sendMail(const QString &hostport, const QString &subject, const QString &to, const QString &from, const QString &html,
                    const QString &user,const QString &password, const QStringList &uiattachments, bool ssl, bool auth)
{
    QString host = hostport.section(":",0,0);
    int port =  hostport.section(":",1,1).toInt();

    SmtpClient smtp (host, port, ssl ? SmtpClient::SslConnection : SmtpClient::TcpConnection);

    EmailAddress sender = stringToEmail(from);
    QStringList rcptStringList = to.split(';');
    QTextEdit *texteditor = new QTextEdit(html);
    QString shtml(texteditor->toHtml());

    MimeMessage message;

    message.setSender(sender);
    message.setSubject(subject);

    for (int i = 0; i < rcptStringList.size(); ++i)
         message.addRecipient(stringToEmail(rcptStringList.at(i)));

    MimeHtml content;
    content.setHtml(shtml);

    message.addPart(&content);

    QList<QFile*> files;
    QList<MimeAttachment*> attachments;
    for (int i = 0; i < uiattachments.count(); ++i)
    {
        QFile* file = new QFile(uiattachments.at(i));
        files.append(file);

        MimeAttachment* attachment = new MimeAttachment(file);
        attachments.append(attachment);

        message.addPart(attachment);
    }

    smtp.connectToHost();
    if (!smtp.waitForReadyConnected())
    {
        errorMessage("Connection Failed");
        return;
    }

    if (auth)
    {
        smtp.login(user, password);
        if (!smtp.waitForAuthenticated())
        {
            errorMessage("Authentification Failed");
            return;
        }
    }

    smtp.sendMail(message);
    if (!smtp.waitForMailSent())
    {
        errorMessage("Mail sending failed");
        return;
    }
    else
    {
//        QMessageBox okMessage;
//        okMessage.setText(tr("Электронное письмо было успешно отправлено."));
        //ui->statusBar->showMessage(tr("Электронное письмо было успешно отправлено."));
//        okMessage.exec();
    }

    smtp.quit();

    for (auto file : files) {
        delete file;
    }

    for (auto attachment : attachments) {
        delete attachment;
    }

}

Smtp::~Smtp()
{

}

void Smtp::errorMessage(const QString &message)
{
    QErrorMessage err;

    err.showMessage(message);

    err.exec();
//    emit status( message);
}
