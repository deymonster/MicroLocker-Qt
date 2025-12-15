#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>
#include <QSettings>
#include <QMessageBox>
#include <QFileInfo>

namespace Ui {
class Dialog;
}
//class MainWindow;

class Dialog : public QDialog
{
    Q_OBJECT
    
public:
    struct Settings {
        QString name;
        qint32 baudRate;
        QString stringBaudRate;
        QSerialPort::DataBits dataBits;
        QString stringDataBits;
        QSerialPort::Parity parity;
        QString stringParity;
        QSerialPort::StopBits stopBits;
        QString stringStopBits;
        QSerialPort::FlowControl flowControl;
        QString stringFlowControl;
    };
    explicit Dialog(QWidget *parent = 0);
    ~Dialog();
    Settings settings();
    void StartDialog();
    Ui::Dialog *ui;
private:
    //QSerialPortInfo info;
    //QSerialPort *serialPort;
    Settings Port;
    void updateSettings();
    void fillPortsParameters();
    void updatePort();
    //MainWindow *MainW;
signals:
void signalDialog();

private slots:
    void showPortInfo(int idx);

    void on_OpenPort_clicked();
};

#endif // DIALOG_H
