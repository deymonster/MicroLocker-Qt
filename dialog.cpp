#include "dialog.h"
//#include "mainwindow.h"
#include "ui_COMPortSettings.h"
//#include "ui_mainwindow.h"

Dialog::Dialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog)
{
    ui->setupUi(this);
}

Dialog::~Dialog()
{
//    delete ui;
//    delete MainW;
}

void Dialog::StartDialog()
{
//    MainW = new MainWindow;
//    ui->setupUi(this);

    fillPortsParameters();//записать в комбо боксы значения стандартные для порта

    connect(ui->comboBox, SIGNAL(currentIndexChanged(int)),
            this, SLOT(showPortInfo(int)));

    ui->comboBox->clear();
    foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
        QStringList list;
        list << info.portName()
             << info.description()
             << info.manufacturer()
             << info.systemLocation()
             << (info.vendorIdentifier() ? QString::number(info.vendorIdentifier(), 16) : QString())
             << (info.productIdentifier() ? QString::number(info.productIdentifier(), 16) : QString());

        ui->comboBox->addItem(list.first(), list);
    }
}

void Dialog::updatePort()
{
    //    функция чтения настроек порта из файла MicroLocker.ini////////////////////////////////////////////////////////
    Port.name = "";
            if(QFileInfo("MicroLocker.ini").exists())/*проверяем если файл существует*/
            {
                QSettings settings ("MicroLocker.ini",QSettings::IniFormat);
                QStringList sections = settings.childGroups();
                if ( sections.contains("PortSettings", Qt::CaseInsensitive) ) /*если секция найдена читаем настройки порта*/
                {
                  settings.beginGroup("PortSettings");
                  Port.name = settings.value("name").toString();
                  Port.baudRate = settings.value("baudRate").toInt();
                  Port.stringBaudRate = settings.value("stringBaudRate").toString();
                  Port.dataBits = static_cast<QSerialPort::DataBits>(settings.value("dataBits").toInt());
                  Port.stringDataBits = settings.value("stringDataBits").toString();
                  Port.parity = static_cast<QSerialPort::Parity>(settings.value("parity").toInt());
                  Port.stringParity = settings.value("stringParity").toString();
                  Port.stopBits = static_cast<QSerialPort::StopBits>(settings.value("stopBits").toInt());
                  Port.stringStopBits = settings.value("stringStopBits").toString();
                  Port.flowControl = static_cast<QSerialPort::FlowControl>(settings.value("flowControl").toInt());
                  Port.stringFlowControl = settings.value("stringFlowControl").toString();
                  settings.endGroup();

                }
            }
            else{
                //The file doesn't exist
            }
    //конец //////////////////////////////////////////////////////////////////////////////////////////////////////////////
}

Dialog::Settings Dialog::settings()
{
    updatePort();
    return Port;
}

void Dialog::showPortInfo(int idx)
{
    if (idx != -1) {
        QStringList list = ui->comboBox->itemData(idx).toStringList();
        ui->descriptionLabel->setText(tr("Description: %1").arg(list.at(1)));
        ui->manufacturerLabel->setText(tr("Manufacturer: %1").arg(list.at(2)));
        ui->locationLabel->setText(tr("Location: %1").arg(list.at(3)));
        ui->vidLabel->setText(tr("Vendor Identifier: %1").arg(list.at(4)));
        ui->pidLabel->setText(tr("Product Identifier: %1").arg(list.at(5)));
    }
}


void Dialog::fillPortsParameters()
{
    // fill baud rate (is not the entire list of available values,
    // desired values??, add your independently)
    ui->baudRateBox->clear();
    ui->baudRateBox->addItem(QLatin1String("1200"), QSerialPort::Baud1200);
    ui->baudRateBox->addItem(QLatin1String("2400"), QSerialPort::Baud2400);
    ui->baudRateBox->addItem(QLatin1String("4800"), QSerialPort::Baud4800);
    ui->baudRateBox->addItem(QLatin1String("9600"), QSerialPort::Baud9600);
    ui->baudRateBox->addItem(QLatin1String("19200"), QSerialPort::Baud19200);
    ui->baudRateBox->addItem(QLatin1String("38400"), QSerialPort::Baud38400);
    ui->baudRateBox->addItem(QLatin1String("57600"), QSerialPort::Baud57600);
    ui->baudRateBox->addItem(QLatin1String("115200"), QSerialPort::Baud115200);
    ui->baudRateBox->addItem(QLatin1String("Custom"));
    ui->baudRateBox->setCurrentIndex(6);

    // fill data bits
    ui->dataBitsBox->clear();
    ui->dataBitsBox->addItem(QLatin1String("5"), QSerialPort::Data5);
    ui->dataBitsBox->addItem(QLatin1String("6"), QSerialPort::Data6);
    ui->dataBitsBox->addItem(QLatin1String("7"), QSerialPort::Data7);
    ui->dataBitsBox->addItem(QLatin1String("8"), QSerialPort::Data8);
    ui->dataBitsBox->setCurrentIndex(3);

    // fill parity
    ui->parityBox->clear();
    ui->parityBox->addItem(QLatin1String("None"), QSerialPort::NoParity);
    ui->parityBox->addItem(QLatin1String("Even"), QSerialPort::EvenParity);
    ui->parityBox->addItem(QLatin1String("Odd"), QSerialPort::OddParity);
    ui->parityBox->addItem(QLatin1String("Mark"), QSerialPort::MarkParity);
    ui->parityBox->addItem(QLatin1String("Space"), QSerialPort::SpaceParity);

    // fill stop bits
    ui->stopBitsBox->clear();
    ui->stopBitsBox->addItem(QLatin1String("1"), QSerialPort::OneStop);
#ifdef Q_OS_WIN
    ui->stopBitsBox->addItem(QLatin1String("1.5"), QSerialPort::OneAndHalfStop);
#endif
    ui->stopBitsBox->addItem(QLatin1String("2"), QSerialPort::TwoStop);

    // fill flow control
    ui->flowControlBox->clear();
    ui->flowControlBox->addItem(QLatin1String("None"), QSerialPort::NoFlowControl);
    ui->flowControlBox->addItem(QLatin1String("RTS/CTS"), QSerialPort::HardwareControl);
    ui->flowControlBox->addItem(QLatin1String("XON/XOFF"), QSerialPort::SoftwareControl);
}

void Dialog::updateSettings()
{
    Port.name = ui->comboBox->currentText();

    // Baud Rate
    if (ui->baudRateBox->currentIndex() == 4) {
        // custom baud rate
        Port.baudRate = ui->baudRateBox->currentText().toInt();
    } else {
        // standard baud rate
        Port.baudRate = static_cast<QSerialPort::BaudRate>(
                    ui->baudRateBox->itemData(ui->baudRateBox->currentIndex()).toInt());
    }
    Port.stringBaudRate = QString::number(Port.baudRate);

    // Data bits
    Port.dataBits = static_cast<QSerialPort::DataBits>(
                ui->dataBitsBox->itemData(ui->dataBitsBox->currentIndex()).toInt());
    Port.stringDataBits = ui->dataBitsBox->currentText();

    // Parity
    Port.parity = static_cast<QSerialPort::Parity>(
                ui->parityBox->itemData(ui->parityBox->currentIndex()).toInt());
    Port.stringParity = ui->parityBox->currentText();

    // Stop bits
    Port.stopBits = static_cast<QSerialPort::StopBits>(
                ui->stopBitsBox->itemData(ui->stopBitsBox->currentIndex()).toInt());
    Port.stringStopBits = ui->stopBitsBox->currentText();

    // Flow control
    Port.flowControl = static_cast<QSerialPort::FlowControl>(
                ui->flowControlBox->itemData(ui->flowControlBox->currentIndex()).toInt());
    Port.stringFlowControl = ui->flowControlBox->currentText();

}


void Dialog::on_OpenPort_clicked()
{
    updateSettings();//заполнить каждый элемент структуры стандартных значений порта
    if(Port.name=="") {QMessageBox::warning(this, "ВНИМАНИЕ!","Порт не выбран"); return;}

//    mainwin->serial->setPortName(Port.name);
//    if (mainwin->serial->open(QIODevice::ReadWrite)) {
//        if (mainwin->serial->setBaudRate(Port.baudRate)
//                && mainwin->serial->setDataBits(Port.dataBits)
//                && mainwin->serial->setParity(Port.parity)
//                && mainwin->serial->setStopBits(Port.stopBits)
//                && mainwin->serial->setFlowControl(Port.flowControl)) {


//            mainwin->ui->statusBar->showMessage(tr("Подключено к %1 : %2, %3, %4, %5, %6")
//                                       .arg(Port.name).arg(Port.stringBaudRate).arg(Port.stringDataBits)
//                                       .arg(Port.stringParity).arg(Port.stringStopBits).arg(Port.stringFlowControl));

//        } else {
//            mainwin->serial->close();
//            QMessageBox::critical(this, tr("Ошибка"), mainwin->serial->errorString());

//            mainwin->ui->statusBar->showMessage(tr("Ошибка порт не открыт"));
//        }
//    } else {
//        QMessageBox::critical(this, tr("Ошибка"), mainwin->serial->errorString());

//        mainwin->ui->statusBar->showMessage(tr("Ошибка в конфигурации"));

//    }

    //QMessageBox::question(this, "ВНИМАНИЕ!","Порт открыт?");

    QSettings settings("MicroLocker.ini",QSettings::IniFormat);//сохранить в MicroLocker.ini
    settings.beginGroup("PortSettings");
    settings.setValue("name", Port.name);
    settings.setValue("baudRate",Port.baudRate);
    settings.setValue("stringBaudRate",Port.stringBaudRate);
    settings.setValue("dataBits",Port.dataBits);
    settings.setValue("stringDataBits",Port.stringDataBits);
    settings.setValue("parity",Port.parity);
    settings.setValue("stringParity",Port.stringParity);
    settings.setValue("stopBits",Port.stopBits);
    settings.setValue("stringStopBits",Port.stringStopBits);
    settings.setValue("flowControl",Port.flowControl);
    settings.setValue("stringFlowControl",Port.stringFlowControl);
    settings.endGroup();

//            MainW->openSerialPort();
emit signalDialog();


    close();
}
