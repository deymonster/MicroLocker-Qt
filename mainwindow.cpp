#include "mainwindow.h"
#include "dialog.h"
#include "smtp.h"
#include "ui_mainwindow.h"
#include <QNetworkInformation>

//#include "ui_COMPortSettings.h"


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{

}



void MainWindow::FormCreate()
{
    //AdminProoved = 1;//для отладки
    settings = new Dialog;
    smtp = new Smtp();
    local_OS = 2;
    #ifdef Q_OS_WIN32
       local_OS = 0;
    #endif

    #ifdef Q_OS_LINUX
            local_OS = 1;
    #endif

    TimerOFFcomputer = new QTimer();
    TimerOFFcomputer->setInterval(5000);
    connect(TimerOFFcomputer, SIGNAL(timeout()), this, SLOT(TimerOFFcomputerTimer()));
    TimerOFFcomputer->start();


    ClearStatusBarTimer = new QTimer();
    ClearStatusBarTimer->setInterval(10000);
    connect(ClearStatusBarTimer, SIGNAL(timeout()), this, SLOT(ClearStatusBarTimerTimer()));
    ClearStatusBarTimer->stop();

    DeadHendTimer = new QTimer();
    DeadHendTimer->setInterval(1000);
    connect(DeadHendTimer, SIGNAL(timeout()), this, SLOT(DeadHendTimerTimer()));
    DeadHendTimer->stop();

    ForEnabledSendEmailTimer = new QTimer();
    ForEnabledSendEmailTimer->setInterval(1000);
    connect(ForEnabledSendEmailTimer, SIGNAL(timeout()), this, SLOT(ForEnabledSendEmailTimerTimer()));
    ForEnabledSendEmailTimer->stop();

    GiveAllParametersTimer = new QTimer();
    GiveAllParametersTimer->setInterval(1000);
    connect(GiveAllParametersTimer, SIGNAL(timeout()), this, SLOT(GiveAllParametersTimerTimer()));
    GiveAllParametersTimer->start();


    TimerViewValues = new QTimer();
    TimerViewValues->setInterval(200);
    connect(TimerViewValues, SIGNAL(timeout()), this, SLOT(TimerViewValuesTimer()));
    TimerViewValues->start();
/*
*/
    AsquisionTimer = new QTimer();
    AsquisionTimer->setInterval(1000);
    connect(AsquisionTimer, SIGNAL(timeout()), this, SLOT(AsquisionTimerTimer()));
    AsquisionTimer->start();

    CheckPassTimer = new QTimer();
    CheckPassTimer->setInterval(1000);
    connect(CheckPassTimer, SIGNAL(timeout()), this, SLOT(CheckPassTimerTimer()));
    CheckPassTimer->start();

    TimerForAutoConnection = new QTimer();
    TimerForAutoConnection->setInterval(1000);
    connect(TimerForAutoConnection, SIGNAL(timeout()), this, SLOT(TimerForAutoConnectionTimer()));
    TimerForAutoConnection->start();

    TimerAlphaUP = new QTimer();
    TimerAlphaUP->setInterval(200);
    connect(TimerAlphaUP, SIGNAL(timeout()), this, SLOT(TimerAlphaUPTimer()));
    TimerAlphaUP->stop();

    TimerAlphaTest = new QTimer();
    TimerAlphaTest->setInterval(8000);
    connect(TimerAlphaTest, SIGNAL(timeout()), this, SLOT(TimerAlphaTestTimer()));
    TimerAlphaTest->stop();

    CheckFirstPortTimer = new QTimer();
    CheckFirstPortTimer->setInterval(100);
    connect(CheckFirstPortTimer, SIGNAL(timeout()), this, SLOT(CheckFirstPortTimerTimer()));
    CheckFirstPortTimer->start();

    Timer1 = new QTimer();
    Timer1->setInterval(800);
    connect(Timer1, SIGNAL(timeout()), this, SLOT(Timer1Timer()));
    Timer1->stop();

    Timer2 = new QTimer();
    Timer2->setInterval(800);
    connect(Timer2, SIGNAL(timeout()), this, SLOT(Timer2Timer()));
    Timer2->stop();

    TimerDeleteMessagesTray = new QTimer();
    TimerDeleteMessagesTray->setInterval(5000);
    connect(TimerDeleteMessagesTray, SIGNAL(timeout()), this, SLOT(TimerDeleteMessagesTrayTimer()));
    TimerDeleteMessagesTray->start();
/*
//    ForServiceDateTimer = new QTimer();
//    ForServiceDateTimer->setInterval(1000);
//    connect(ForServiceDateTimer, SIGNAL(timeout()), this, SLOT(ForServiceDateTimerTimer()));
//    ForServiceDateTimer->stop();

   // connect(ui->actionConfigure, SIGNAL(triggered()), settings, SLOT(show()));
*/

    //ui->setupUi(this);
/*
        QFileInfo check_file("settings.ini");

        if(check_file.exists() && check_file.isFile())
        {
            QMessageBox::question(this, "ВНИМАНИЕ!","Файл настроек найден");
        }
*/


//


    //касаемо трея///////////////////////////////////////////////////////////////////////////////////////////
        if (!QSystemTrayIcon::isSystemTrayAvailable()) {
//            setVisible(true);
            QMessageBox::critical(nullptr, tr("ВНИМАНИЕ!"),tr("В этой операцинной системе не активирован трей.")+EndOfLine()+tr("Обратитесь к Администратору или активируйте самостоятельно!"));
            qApp->quit();
        }

        QIcon icon_tray (":/new/prefix1/Lock4.png");
        m_trayIcon = new QSystemTrayIcon(this);
        m_trayIcon->setIcon(icon_tray);
        m_trayIcon->setToolTip(tr("MicroLocker"));
        connect(
            m_trayIcon,
            SIGNAL( activated( QSystemTrayIcon::ActivationReason ) ),
            SLOT( onTrayIconActivated( QSystemTrayIcon::ActivationReason ) )
        );

        QMenu* menu = new QMenu;
        QAction* about = menu->addAction(tr("О программе"));
        connect(about, SIGNAL( triggered( bool ) ), this, SLOT(on_action_15_triggered()));
        QAction* exitAction = menu->addAction(tr("Выход") );
        connect( exitAction, SIGNAL( triggered( bool ) ), this, SLOT( closeMainWindow() ) );

        m_trayIcon->setContextMenu( menu );

        m_trayIcon->show();

    //end tray//////////////////////////////////////////////////////////////////////////////////////////


    ui->setupUi(this);
    hide();
    ui->Panel1->hide();//скрываем виджет
    ui->Panel2->hide();//скрываем виджет
    ui->Panel3->hide();//скрываем виджет
    ui->Panel5->hide();//скрываем виджет
    ui->Panel7->hide();//скрываем виджет
    ui->Panel9->hide();//скрываем виджет
    ui->Panel10->hide();//скрываем виджет
    ui->Panel11->hide();//скрываем виджет
    ui->Panel12->hide();//скрываем виджет
    ui->Panel13->hide();//скрываем виджет
    ui->Panel14->hide();//скрываем виджет
    ui->Panel16->hide();//скрываем виджет
    ui->RichEdit1->hide();

    LoadFromIniFile(0);//сюда перенес 19-03-2020
    uicbEnableBaloons = ui->cbEnableBaloons->isChecked();
    onShowMessageInTray();
//    emit GiveAllParametersTimerTimer();
//    emit CheckPassTimerTimer();
//    emit TimerForAutoConnectionTimer();
//    emit CheckFirstPortTimerTimer();

    ui->menu_2->menuAction()->setVisible(false);//скрываем пункт меню
    QString os = osVersion();
    QFont font = this->font();
    font.setPointSize(8);
    if(!os.contains("astra")) {this->setFont(font);//можно подбирать индивидуальный стиль в зависимости от операционной системы
        if(os.contains("Windows(unknown)")) isWin10_8 = true;
    }
    //PutApplicationInToAutoRun;
    //FillMyPath;  edtComputer.Text:=GetCompName;

    MyPath =  QCoreApplication::applicationDirPath();


    //**************работа с портом***********************
	serial = new QSerialPort(this);
//    openSerialPort();//открываем порт
    connect(settings,&Dialog::signalDialog,this,&MainWindow::slotMW);//если порт не настроен то вызывается в Dialog после настройки
//     if(!serial->isOpen()) //LineEnabled;
//     {
//         //ShowMessage('Check out СОМ-port settings!');
//         QMessageBox::warning(this, "ВНИМАНИЕ!","Проверь параметры COM-порта!");
//     }
    //****************************************************
     //qsrand(QTime(0,0,0).msecsTo(QTime::currentTime()) + qrand());
     //qsrand (QDateTime::currentMSecsSinceEpoch());
     //RandOffsetH = qrand()%2;
     //RandOffsetM = qrand()%20;
    QRandomGenerator *rng = QRandomGenerator::global();
    RandOffsetH = rng->bounded(2);
    RandOffsetM = rng->bounded(20);

     //btn_PortAvaibleClick(nil);
     //btnCheckInternetConnectionClick(nil);
     if (AutoLocker==true) //WidgetAction(ui->Panel13);//23-04-2020 если автономный замок, то его панель обнаружим
     {
         ui->Panel13->move(0, 0);
         ui->Panel13->removeEventFilter(this);//на этот виджет отслеживания событий
         ui->Panel13->raise();
         ui->Panel13->setVisible(true);
         ui->Panel17->setVisible(false);
         ui->BitBtn7->setVisible(false);
     }


    //    находит элементы окна и добавляет к ним действия/////////////////////////////////////////////////////////////
        QList<QPushButton *> Buttons = MainWindow::findChildren<QPushButton *>();
        for (const auto *but: Buttons)
        {
            if(but->objectName().startsWith("BitBtn")) connect(but, SIGNAL(clicked()), this, SLOT(BitBtnClicked()));
            else connect(but, SIGNAL(clicked()), this, SLOT(slotButtonClicked()));
        }

        QList<QAction *> menus = MainWindow::findChildren<QAction *>();
        for (const auto *me: menus) connect(me, SIGNAL(triggered()), this, SLOT(slotMenuClicked()));


        QList<QRadioButton *> chbox = MainWindow::findChildren<QRadioButton *>();//устанавливаем сигналы на слоты в Panel7
        for (const auto *ch: chbox)
        {
            if(ch->objectName().startsWith("Rb_1_")) connect(ch, SIGNAL(clicked()), this, SLOT(Rb_1_1Click()));
            else if(ch->objectName().startsWith("Rb_2_")) connect(ch, SIGNAL(clicked()), this, SLOT(Rb_2_1Click()));
            else if(ch->objectName().startsWith("Rb_3_")) connect(ch, SIGNAL(clicked()), this, SLOT(Rb_3_1Click()));
            else if(ch->objectName().startsWith("Rb_4_")) connect(ch, SIGNAL(clicked()), this, SLOT(Rb_4_1Click()));
        }

    //   конец///////////////////////////////////////////////////////////////////////////////////////////////////////


    //setWindowIcon(QIcon(":/new/prefix1/Lock4.ico"));
    //Устанавливаем стартовую позицию//////////////
    ui->Panel17->setGeometry(0, 0, ui->Panel17->width(), ui->Panel17->height());//поднять выше
    setGeometry(0, 0, 869, 680);//Устанавливаем размеры окна по умолчанию
    //QRect rc = QApplication::desktop()->screenGeometry();
    //      show();
    //    move((rc.width() - width())/2, (rc.height() - height())/2);//окно по середине
    //end///////////////////////////
    QScreen *screen = QGuiApplication::primaryScreen();
    if (screen) {
        QRect rc = screen->availableGeometry();
        show();
        move((rc.width() - width()) / 2, (rc.height() - height()) /2);
    } else {
        show();
    }


    setUnifiedTitleAndToolBarOnMac(true);


ui->Shape_Sleep1->installEventFilter(this);//для клика по шейпу
ui->Shape_Sleep2->installEventFilter(this);
ui->Shape_Sleep3->installEventFilter(this);
ui->Shape_Sleep4->installEventFilter(this);
ui->Shape_Sleep5->installEventFilter(this);

ui->Sh_1_1->installEventFilter(this);
ui->Sh_1_2->installEventFilter(this);
ui->Sh_1_3->installEventFilter(this);

ui->Sh_2_1->installEventFilter(this);
ui->Sh_2_2->installEventFilter(this);
ui->Sh_2_3->installEventFilter(this);

ui->Sh_3_1->installEventFilter(this);
ui->Sh_3_2->installEventFilter(this);
ui->Sh_3_3->installEventFilter(this);

ui->Sh_4_1->installEventFilter(this);
ui->Sh_4_2->installEventFilter(this);
ui->Sh_4_3->installEventFilter(this);


   //QString str = "border-top-left-radius: 10px border-top-right-radius: 0 border-bottom-left-radius: 10px border-bottom-right-radius: 0";
   //ui->label_3->setStyleSheet("QLabel { background-color : black; color : white; border: 2px solid grey; border-radius: 1px}");
   //
}

MainWindow::~MainWindow()
{

    serial->close();
    delete serial;
    delete smtp;

    SaveToIniFile(0);



    delete ui;
    delete settings;


}
//касаемо трея///////////////////////
void MainWindow::closeEvent( QCloseEvent* event ) {
    closeMainWindow();
        event->ignore();
}

void MainWindow::closeMainWindow()
{
    //hide();
    //onShowMessageInTray();
    //QMessageBox::warning(this, "ВНИМАНИЕ!", "<FONT COLOR = '#000000'>Отменить закрытие программы?. </FONT> \n");
    //QMessageBox::question(this, "ВНИМАНИЕ!","Отменить закрытие программы?");

    if (AdminProoved==false)
       {
       //ShowMessage('Только с правами админа!');

       QMessageBox::information(this, tr("ВНИМАНИЕ!"),tr("Только с правами админа"));
       setVisible(1);
       onShowMessageInTray();//Ic(1,Application.Icon);  // Добавляем значок в трей
       hide();  // Скрываем программу
       //ShowWindow(Application.Handle,SW_HIDE);  // Скрываем кнопку с TaskBar'а
       return;
       }


      QMessageBox msgBox;
      msgBox.setWindowTitle(tr("ВНИМАНИЕ!"));
      msgBox.setText(tr("Отменить закрытие программы?"));
      msgBox.setIcon(QMessageBox::Warning);
      msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
      msgBox.setButtonText(QMessageBox::Yes,tr("Да"));
      msgBox.setButtonText(QMessageBox::No,tr("Нет"));
      msgBox.setDefaultButton(QMessageBox::Yes);
      msgBox.setEscapeButton(QMessageBox::Yes);

      if (msgBox.exec()==QMessageBox::Yes)
      {
         setVisible(1);
        onShowMessageInTray();//Ic(1,Application.Icon);  // Добавляем значок в трей
         hide();  // Скрываем программу
      }
      else
      {
             qApp->quit();
      }
    //auto res = QMessageBox::question(
    //            this,
    //           tr("ВНИМАНИЕ!"),
    //            tr("Отменить закрытие программы?"),
    //            QMessageBox::Yes | QMessageBox::No,
    //            QMessageBox::Yes
    //            );
    //if (res == QMessageBox::Yes){
    //    setVisible(true);
    //    onShowMessageInTray();
    //} else {
    //    qApp->quit();
    //}


}


void MainWindow::changeEvent(QEvent* event)
{
    if(event->type() == QEvent::WindowStateChange)
    {
        if(isMinimized())
        {
            hide();
            onShowMessageInTray();
            event->ignore();
        }
    }
    return QMainWindow::changeEvent(event);
}

void MainWindow::onTrayIconActivated( QSystemTrayIcon::ActivationReason reason ) {
    switch( reason ) {
    case QSystemTrayIcon::Trigger:
        setVisible( !isVisible() );
        if(isVisible())
        {
            qApp->setActiveWindow(this);
            this->showNormal();
        }
        break;

    default:
        break;
    }
}

void MainWindow::onShowMessageInTray(QString ss) {
    if(!uicbEnableBaloons) m_trayIcon->showMessage("MicroLocker", ss, QSystemTrayIcon::Information, 1000);
}
 //end tray//////////////////////////


void MainWindow::defaultWidgetCentral(QWidget *obj)//ставим окошки по середине внутри главного
{
        show();
        obj->move((width() - obj->width())/2, (height() - obj->height())/2);//окно по середине
}


/*
void MainWindow::mousePressEvent(QMouseEvent* events)
{

    if(events->buttons() & Qt::LeftButton)
        {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(events);
            statusBar()->showMessage(QString("Mouse move (%1,%2)").arg(mouseEvent->pos().x()).arg(mouseEvent->pos().y()));
        }
}
*/

bool MainWindow::eventFilter(QObject *obj, QEvent *event)//чтобы двигать виджетами внутри окна
{
   QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event); 

  if(event->type() == QEvent::MouseButtonPress)
  {
      QString objName = ((QLabel*)obj)->objectName();
      if(objName=="Shape_Sleep1"||objName=="Shape_Sleep2"||objName=="Shape_Sleep3"||objName=="Shape_Sleep4"||objName=="Shape_Sleep5")
       {
          Shape_Sleep1MouseDown(obj);
          return 0;
       }
      if(objName.contains("Sh_1_"))
      {
          MakeHiestByte(obj,&Te_internal_rgb);return 0;
      }
      else if(objName.contains("Sh_2_"))
      {
          MakeHiestByte(obj,&Te_spider_1_rgb);return 0;
      }
      else if(objName.contains("Sh_3_"))
      {
          MakeHiestByte(obj,&Dust_1_rgb);return 0;
      }
      else if(objName.contains("Sh_4_"))
      {
          MakeHiestByte(obj,&Dust_2_rgb);return 0;
      }

      ((QWidget*)obj)->raise();
      drag_pos_ = mouseEvent->globalPos();
      setCursor( QCursor( Qt::SizeAllCursor ) );


  }

  if (obj->objectName().startsWith("Panel"))
  {
      if (event->type() == QEvent::MouseMove)
      {
          if( drag_pos_ != QPoint() )
          {
              QPoint WdPos = ((QWidget*)obj)->pos();
              if (WdPos.x()<=0) WdPos.setX(0);
              if (WdPos.y()<=0) WdPos.setY(0);
              ((QWidget*)obj)->move( WdPos + ( mouseEvent->globalPos() - drag_pos_ ) );
              drag_pos_ = mouseEvent->globalPos();

          }
      }
      if(event->type() == QEvent::MouseButtonRelease)
      {
          drag_pos_ = QPoint();
          unsetCursor();

      }
  }
  return QWidget::eventFilter(obj,event);
}

void MainWindow::WidgetAction(QWidget *obj)
{
   defaultWidgetCentral(obj);
   obj->installEventFilter(this);//устанавливаем на этот виджет отслеживания событий
   obj->raise();
   obj->setVisible(true);
}

//цитата из интернета
//В процессе создания этой программы я столкнулся с проблемой.
//Библиотека QSerialPort не гарантирует, что полученное сообщение придет сразу.В основном это происходит по частям.
//Иногда это приходит полностью.Но это не гарантия.Я попытался решить эту проблему, предоставив сообщению код.
//Я сохранял каждое полученное сообщение в буфере. Всякий раз, когда я сохраняю сообщение в своем буфере, я выполняю поиск своего кода в буфере.
//Если оно найдено, я отображаю часть сообщения до тех пор, пока не появится код. И я удаляю это сообщение из буфера.
//Если оно не найдено, я продолжаю сохранять полученное сообщение в буфере

void MainWindow::MyPortRxChar()
{
//    QString code = "0x7777";
//    int codeSize = code.size();
//    QByteArray dataBA = serial->readAll();
//    ui->MyTerminalRE->moveCursor (QTextCursor::End);
//    ui->MyTerminalRE->insertPlainText(dataBA);
//    ui->MyTerminalRE->moveCursor (QTextCursor::End);


//    QString data(dataBA);
//    buffer.append(data);
//    int index = buffer.indexOf(code);
//    if(index != -1){
//       QString message = buffer.mid(0,index);
//       //ui->textBrowser->setTextColor(Qt::blue); // Receieved message's color is blue.
//       ui->MyTerminalRE->insertPlainText(message);
//       buffer.remove(0,index+codeSize);
//    }






    NaPrieme = true;
    LedRxON();



//    MyPort.ReadStrAsync(str,Count,op);
//    str = QString::fromStdString(serial->readAll().toStdString());
//    str = QString::fromLocal8Bit(serial->readAll());

//    ShowTerminalString.resize(str.length());
    //теперь прочтённые строчки запихиваем в массив очереди
    //дабы не переполнить входной буфер COM-порта
    ///for o:=1 to Count do PushfP(str[o]);//в буфер 1024 чаров
      if (WasUpdatedRx)  ShowTerminalString.append(serial->readAll());
                      else ShowTerminalString = serial->readAll();
       WasUpdatedRx = true;
     NaPrieme = false;   LedRxOFF();





}

//void MainWindow::writeData()
//{
//    QString message = ui->PutCommand1->text();
//    serial->write(message.toUtf8());
//}
void MainWindow::slotMW()
{
   openSerialPort();//открываем порт
}

void MainWindow::handleError(QSerialPort::SerialPortError error)
{
    if (error == QSerialPort::ResourceError) {
        QMessageBox::critical(this, tr("Критическая ошибка"), serial->errorString());
        closeSerialPort();
    }
}

void MainWindow::closeSerialPort()
{
    serial->close();
    MyPort_Connected = 0;
    ui->statusBar->showMessage(tr("Порт закрыт"));
}

void MainWindow::openSerialPort()
{   
    try
    {
    Dialog::Settings p = settings->settings();
   if(p.name == "") return;/*если сохранилось без имени не подключаемся*/

    if(serial->isOpen()) serial->close();
    serial->setPortName(p.name);
    if (serial->open(QIODevice::ReadWrite)) {
        if (serial->setBaudRate(p.baudRate)
                && serial->setDataBits(p.dataBits)
                && serial->setParity(p.parity)
                && serial->setStopBits(p.stopBits)
                && serial->setFlowControl(p.flowControl)) {
                //connect(serial, SIGNAL(readyRead()), this, SLOT(MyPortRxChar()));//ставим слот на ожидания данных от порта
                //connect(serial, SIGNAL(error(QSerialPort::SerialPortError)), this,
                //        SLOT(handleError(QSerialPort::SerialPortError)));//ставим слот если что то случится во время работы
                connect(serial, &QSerialPort::readyRead, this, &MainWindow::MyPortRxChar);


            ui->statusBar->showMessage(tr("Подключено к %1 : %2, %3, %4, %5, %6")
                                       .arg(p.name).arg(p.stringBaudRate).arg(p.stringDataBits)
                                       .arg(p.stringParity).arg(p.stringStopBits).arg(p.stringFlowControl));
                                        MyPort_Connected = 1;
        } else {
            serial->close();
            QMessageBox::critical(this, tr("Ошибка"), serial->errorString());
            MyPort_Connected = 0;
            ui->statusBar->showMessage(tr("Ошибка порт не открыт"));
        }
    } else {
        QMessageBox::critical(this, tr("Ошибка"), serial->errorString());
        MyPort_Connected = 0;
        ui->statusBar->showMessage(tr("Ошибка в конфигурации COM порта"));
    }
    }
    catch(...)
    {
        QMessageBox::critical(this, tr("Ошибка"), tr("Серьёзная ошибка связаная с портом.")+EndOfLine()+tr("Перезагрузите комп."));
    }
}

void MainWindow::slotButtonClicked()//сюда попадаем при клике на кнопки
{
    QString str = ((QPushButton*)sender())->objectName();

    if(str=="Button3") WidgetAction(ui->Panel2);

    else if(str=="Button2") /*открывает окно настройки портов*/
    {
//        if(settings == NULL) settings = new Dialog;
        if(serial->isOpen()) closeSerialPort();
        settings->StartDialog();
//        settings->setAttribute(Qt::WA_DeleteOnClose);
        settings->setModal(true);
        settings->exec();
    //    frm->show();
    //frm->ui->label->setText("seryu");
    }
//    else if(str=="GoButton1")//первая команда отправить
//    {
//        writeData();
//    }

    else if(str=="btnSMTPFastEmail") btnSMTPFastEmailClick();//отправка почтового сообщения тест
    else if(str=="doCloseDown")doCloseDownClick();
    else if(str=="btnON_Off_Line") btnON_Off_LineClick();
    else if(str=="btn_GiveTele") btn_GiveTeleClick();
    else if(str=="btn_GiveNumber") btn_GiveNumberClick();
    else if(str=="btnGiveVersion") btnGiveVersionClick();
    else if(str=="btnGiveWhoIsAutor") btnGiveWhoIsAutorClick();
    else if(str=="btn_WriteNumber") btn_WriteNumberClick(sender());//////
    else if(str=="btn_GiveMaximums") btn_GiveMaximumsClick();
    else if(str=="btnReadRGBs") btnReadRGBsClick();
    else if(str=="btnGiveTimeWithoutAquision") btnGiveTimeWithoutAquisionClick();
    else if(str=="btnGiveIDofComp") btnGiveIDofCompClick();
    else if(str=="btnSynchroniseDateTime") btnSynchroniseDateTimeClick();
    else if(str=="btn_GiveTimes") btn_GiveTimesClick();
    else if(str=="btn_Give_Journal_Times") btn_Give_Journal_TimesClick();
    else if(str=="btnGiveTheTimeWithoutAnswer") btnGiveTheTimeWithoutAnswerClick();
    else if(str=="btnGiveSerNum") btnGiveSerNumClick();
    else if(str=="btnGiveMailAddress") btnGiveMailAddressClick();
    else if(str=="btnClearLocalMax") btnClearLocalMaxClick();
    else if(str=="btnGiveNumberOfComputerON") btnGiveNumberOfComputerONClick();
    else if(str=="btnGiveNumberOfComputerCRACK") btnGiveNumberOfComputerCRACKClick();
    else if(str=="btnGiveNumberOfComputerCLOSE") btnGiveNumberOfComputerCLOSEClick();
    else if(str=="Button16") Button16Click();
    else if(str=="Dollar1"||str=="Dollar2"||str=="Dollar3") Dollar1Click(sender());
    else if(str=="GoButton1"||str=="GoButton2"||str=="GoButton3") GoButton1Click(sender());
    else if(str=="CalcCS1"||str=="CalcCS2"||str=="CalcCS3") CalcCS1Click(sender());
    else if(str=="ClearButton") ClearButtonClick();
    else if(str=="btn_About") WidgetAction(ui->Panel3);
    else if(str=="btnPassAgree") btnPassAgreeClick();
    else if(str=="btnPassCansel") btnPassCanselClick();
    else if(str=="btnChangeNarabotkaTime") btnChangeNarabotkaTimeClick();
    else if(str=="btn_LoadMaximumsFromFile") btn_LoadMaximumsFromFileClick();
    else if(str=="btn_SaveMaximumsToFile") btn_SaveMaximumsToFileClick();
    else if(str=="Button31") Button31Click();
    else if(str=="Button30") Button30Click();
    else if(str=="btnTurnOnOffAllSensors") btnTurnOnOffAllSensorsClick();
    else if(str=="doReboot") doRebootClick();
    else if(str=="btn_GiveStatusen") btn_GiveStatusenClick();
    else if(str=="btnLoadRGBs") btnLoadRGBsClick();
    else if(str=="btnWriteRGBs") btnWriteRGBsClick();
    else if(str=="btnSaveRGBs") btnSaveRGBsClick();
    else if(str=="btn_Open") btn_OpenClick();
    else if(str=="btn_Close") btn_CloseClick();
    else if(str=="btnWriteAdminPass") btnWriteAdminPassClick();
    else if(str=="btnWriteSerNum") btnWriteSerNumClick();
    else if(str=="btnWriteMailAddress") btnWriteMailAddressClick();
    else if(str=="btnGIVE_ALL_PARAMETERS") btnGIVE_ALL_PARAMETERSClick();
    else if(str=="btnWriteTimeWithoutAsquision") btnWriteTimeWithoutAsquisionClick();
    else if(str=="Button35") Button35Click();
    else if(str=="btnTestBaloon") btnTestBaloonClick();
    else if(str=="Button1") Button1Click();
    else if(str=="Button4") Button4Click();
    else if(str=="Button5") Button5Click();
    else if(str=="btn_Naka4ka") btn_Naka4kaClick();
    else if(str=="btn_FullWorking") btn_FullWorkingClick();
    else if(str=="btn_AutoLocker") btn_AutoLockerClick();
    else if(str=="btn_WriteMaximums") btn_WriteMaximumsClick();
    else if(str=="btnClearWasCrack") btnClearWasCrackClick();
    else QMessageBox::warning(this, tr( "ВНИМАНИЕ!"),tr( "Не назначено") );
}
/*
void MainWindow::mailSent(QString status)
{
    if(status == "Message sent")
        QMessageBox::warning( this, tr( "SMTP client" ), tr( "Сообщение отправлено\n\n" ) );
}
*/


void MainWindow::slotMenuClicked()//только для меню
{
    QString str = ((QAction*)sender())->objectName();
    if(str=="action_7") WidgetAction(ui->Panel9);
    else if(str=="action_8") WidgetAction(ui->Panel7);
    else if(str=="action_9") WidgetAction(ui->Panel10);
    else if(str=="action_10") WidgetAction(ui->Panel13);
    else if(str=="action_11") WidgetAction(ui->Panel11);
    else if(str=="action_12") WidgetAction(ui->Panel12);
    else if(str=="action_13") WidgetAction(ui->Panel14);
    else if(str=="action_14") WidgetAction(ui->Panel16);
    else if(str=="action") User1Click(); //action User1
    else if(str=="action_2") Admin1Click();//action_2 Admin1
    else if(str=="action_3") N17Click();//action_3 N17 N28
    else if(str=="action_5") N10Click();//action_5 N10
    else if(str=="action_6") N13Click();//action_6 N13
    else if(str=="action_4") N9Click();//action_4 N9
}

QString MainWindow::code(QString in, QString key)//Код шифрующей функции
{
    int szin = in.size();
    int szkey = key.size();
    for(int i = 0,t = 0; i < szin; i++,t++)
    {
        in[i] = QChar(in.toUtf8().data()[i] ^ key.toUtf8().data()[t]);
        if(t >= szkey) t = 0;
    }
    return in;
}

QString MainWindow::MakeStingToString(QString stin)
{
    QString ss;
        int o,le;
        uchar abb[256];
    //23-04-2020
    le = stin.length();
    if (le==0) return NULL;
    ss = stin;
    for (o=0; o<le; o++)
        {
        abb[o] = uchar(ss.toUtf8().data()[o])+1;
        ss[o] = char(abb[o]);
        }
    return ss;
}

QString MainWindow::MakeStringToSting(QString strin)
{
    QString ss;
        int o,le;
        uchar abb[256];
     //23-04-2020
    le = strin.length();
    if (le==0) return NULL;
    ss = strin;
    for (o=0; o<le; o++)
        {
        abb[o] = uchar(ss.toUtf8().data()[o])-1;
        ss[o] = char(abb[o]);
        }
    return ss;

}

void MainWindow::BitBtnClicked()
{
    QString str = ((QPushButton*)sender())->objectName();

     if(str=="BitBtn8")//окно настройки уведомлений сохранить
     {
         QString key = QCryptographicHash::hash("Секретное_слово",QCryptographicHash::Md5).toHex();
         QString out=tr("");
         QSettings settings("MicroLocker.ini",QSettings::IniFormat);//сохранить в MicroLocker.ini
         settings.beginGroup("NetSettings");
         settings.setValue("edtServerName", "http://rosinka-saratov.ru/mmm/index.php");
         settings.setValue("edtMailTo", ui->edtMailTo->text());
         settings.setValue("edtMailToCopy","eaglefeder@yandex.ru");
         settings.setValue("edtMessage", ui->edtMessage->text());
         settings.setValue("edtMessageGut", ui->edtMessageGut->text());
         settings.setValue("edtHttpAddr", "http://localhost/");
         settings.setValue("edtHost","");
         settings.setValue("edtPort","");
         settings.setValue("edtLogin","");
         settings.setValue("edtPasswort","");
         settings.setValue("cbProxy","1");
         out = code(ui->edtMailFrom->text(),key);
         settings.setValue("edtMailFrom",out);
         out = code(ui->edtSMTPLogin->text(),key);
         settings.setValue("edtSMTPLogin",out);
         out = code(ui->edtSMTPPasswort->text(),key);
         settings.setValue("edtSMTPPasswort",out);
         out = code(ui->edtSMTP_ServerName->text(),key);
         settings.setValue("edtSMTP_ServerName",out);
         settings.setValue("rbSMTP","0");
         settings.setValue("rbHTTP","1");
         settings.setValue("edtSMTP_ServerPort",ui->edtSMTP_ServerPort->text());
         settings.setValue("SSL",ui->SSL->isChecked());
         settings.setValue("auth",ui->auth->isChecked());
         settings.endGroup();

         settings.beginGroup("MailSettings");
         settings.setValue("cbGlobalEnabledMail",ui->cbGlobalEnabledMail->isChecked());
         settings.setValue("cbCanSendEmailByDeadHendTimer",ui->cbCanSendEmailByDeadHendTimer->isChecked());
         settings.setValue("cbCanCyclicSend",ui->cbCanCyclicSend->isChecked());
         settings.setValue("cbCanSendLastJournal",ui->cbCanSendLastJournal->isChecked());
         settings.setValue("cbMakeMailLog","0");
         settings.setValue("cbSendSimplyOrWithTwoFiles","0");
         settings.setValue("cbCanSendAboutServiceDate","0");
         settings.setValue("edtDeadHand",ui->edtDeadHand->text());
         settings.setValue("edtPauseUntilCanToSendEmaill",ui->edtPauseUntilCanToSendEmaill->text());
         settings.setValue("cbCanWriteMessageAboutSend",ui->cbCanWriteMessageAboutSend->isChecked());
         settings.setValue("cbCanWriteMessageAboutTempPower","1");
         settings.setValue("cb_InverseCrackSensor","0");
         settings.setValue("cb_EnableToHandleDisabledCrackSensor","1");
         settings.setValue("cb_CanSendMessageInverseCrackSensor","1");
         settings.setValue("cb_CanSendMessageEnableToHandleDisabledCrackSensor","1");
         settings.setValue("cb_EnableMessageWithCrackCount","1");
         settings.endGroup();
     }
     else if(str=="BitBtn5") //окно настройки таймеров сохранить
     {
         QSettings settings("MicroLocker.ini",QSettings::IniFormat);//сохранить в MicroLocker.ini
         settings.beginGroup("DatesAndTimes");
         settings.setValue("E_DT0", ui->E_DT0->text());
         settings.setValue("E_DT1", ui->E_DT1->text());
         settings.setValue("E_DT2", ui->E_DT2->text());
         settings.setValue("E_DT3", ui->E_DT3->text());
         settings.setValue("E_DT4", ui->E_DT4->text());
         settings.setValue("E_DT1", "13");
         settings.setValue("E_DT7", ui->E_DT7->text());
         settings.setValue("E_DT8", ui->E_DT8->text());
         settings.setValue("E_DT9", ui->E_DT9->text());
         settings.setValue("E_DT10", ui->E_DT10->text());
         settings.setValue("E_DT6", ui->E_DT6->text());
         settings.setValue("E_DT12", ui->E_DT12->text());
         settings.setValue("E_DT13", ui->E_DT13->text());
         settings.setValue("E_DT14", ui->E_DT14->text());
         settings.setValue("E_DT15", ui->E_DT15->text());
         settings.setValue("E_DT11", ui->E_DT11->text());
         settings.setValue("E_DT17", "03");
         settings.setValue("E_DT18", "16");
         settings.setValue("E_DT19", "11");
         settings.setValue("E_DT20", "30");
         settings.setValue("E_DT16", "08");
         settings.setValue("E_DT22", ui->E_DT22->text());
         settings.setValue("E_DT23", ui->E_DT23->text());
         settings.setValue("E_DT24", ui->E_DT24->text());
         settings.setValue("E_DT25", ui->E_DT25->text());
         settings.setValue("E_DT21", ui->E_DT21->text());
         settings.setValue("E_DT27", ui->E_DT27->text());
         settings.setValue("E_DT28", ui->E_DT28->text());
         settings.setValue("E_DT29", ui->E_DT29->text());
         settings.setValue("E_DT30", ui->E_DT30->text());
         settings.setValue("E_DT26", ui->E_DT26->text());
         settings.setValue("E_DT32", ui->E_DT32->text());
         settings.setValue("E_DT33", ui->E_DT33->text());
         settings.setValue("E_DT34", ui->E_DT34->text());
         settings.setValue("E_DT35", ui->E_DT35->text());
         settings.setValue("E_DT31", ui->E_DT31->text());
         settings.setValue("E_DT37", ui->E_DT37->text());
         settings.setValue("E_DT38", ui->E_DT38->text());
         settings.setValue("E_DT39", ui->E_DT39->text());
         settings.setValue("E_DT40", ui->E_DT40->text());
         settings.setValue("E_DT36", ui->E_DT36->text());
         settings.setValue("E_DT41", ui->E_DT41->text());
         settings.setValue("E_DT42", ui->E_DT42->text());
         settings.setValue("E_DT43", ui->E_DT43->text());
         settings.setValue("E_DT44", ui->E_DT44->text());
         settings.setValue("E_DT45", ui->E_DT45->text());
         settings.setValue("E_DT46", ui->E_DT46->text());
         settings.setValue("E_DT47", ui->E_DT47->text());
         settings.setValue("E_DT48", ui->E_DT48->text());
         settings.setValue("E_DT49", ui->E_DT49->text());
         settings.setValue("E_DT50", ui->E_DT50->text());
         settings.setValue("E_DT51", "13");
         settings.setValue("E_DT52", "10");
         settings.setValue("E_DT53", "14");
         settings.setValue("E_DT54", "11");
         settings.endGroup();
     }
     else if(str=="BitBtn6")//окно настроек сохранить
     {
         QSettings settings("MicroLocker.ini",QSettings::IniFormat);//сохранить в MicroLocker.ini
         settings.beginGroup("Service");
         settings.setValue("LE_Version", ui->LE_Version->text());
         settings.setValue("LE_Time_Reset", ui->LE_Time_Reset->text());
         settings.setValue("LE_ID_Comp", ui->LE_ID_Comp->text());
         settings.setValue("LE_TimeNoAswer", ui->LE_TimeNoAswer->text());
         settings.setValue("LE_SerNum", ui->LE_SerNum->text());
         settings.setValue("LE_MailAddress", ui->LE_MailAddress->text());
         settings.setValue("Superstring", "eaglefeder@yandex.ru");
         settings.endGroup();
     }
}


void MainWindow::on_action_15_triggered()
{
    WidgetAction(ui->Panel3);
}


void MainWindow::N17Click()
{
    WidgetAction(ui->Panel5);
    ui->Label6->setText("Почтовый адрес админа");
    ui->edAskAddress->setText("");
    Panel5Tag = 8;//ничей порол не вводим
    ui->edAskAddress->setFocus();
    if (Blink) ui->edAskAddress->setEchoMode(QLineEdit::EchoMode::Password); else ui->edAskAddress->setEchoMode(QLineEdit::EchoMode::Password);
    if (SuperAdminProoved)  ui->edAskAddress->setEchoMode(QLineEdit::EchoMode::Password);
}

void MainWindow::N10Click()
{
    WidgetAction(ui->Panel5);
    ui->Label6->setText("Новый пароль администратора");
    ui->edAskAddress->setText("");
    Panel5Tag = 4;//показали кнопке Применить, чей пароль вводим
    ui->edAskAddress->setFocus();
    if (Blink) ui->edAskAddress->setEchoMode(QLineEdit::EchoMode::Password); else ui->edAskAddress->setEchoMode(QLineEdit::EchoMode::Password);
    if (SuperAdminProoved)  ui->edAskAddress->setEchoMode(QLineEdit::EchoMode::Password);
}

void MainWindow::N13Click()
{
    if ((AdminProoved==false)&&(UserProoved==false)) QMessageBox::warning(this, tr( "ВНИМАНИЕ!"),tr( "Ни один из пользователей не авторизован!") );
    AdminProoved = false;
    UserProoved = false;
    ui->Panel4->setVisible(true);//01-04-2020
}

void MainWindow::N9Click()
{
    if ((AdminProoved)||(UserProoved))
       {
    WidgetAction(ui->Panel5);
    ui->Label6->setText("Новый пароль пользователя");
    Panel5Tag = 3;//показали кнопке Применить, чей пароль вводим
    ui->edAskAddress->setText("");
    ui->edAskAddress->setFocus();
    if (Blink) ui->edAskAddress->setEchoMode(QLineEdit::EchoMode::Password); else ui->edAskAddress->setEchoMode(QLineEdit::EchoMode::Password);
    if (SuperAdminProoved)  ui->edAskAddress->setEchoMode(QLineEdit::EchoMode::Password);
    }
}

void MainWindow::User1Click()
{
    WidgetAction(ui->Panel5);
    ui->Label6->setText("Пароль пользователя");
    Panel5Tag = 1;//показали кнопке Применить, чей пароль вводим
    ui->edAskAddress->setText("");
    ui->edAskAddress->setFocus();
    if (Blink) ui->edAskAddress->setEchoMode(QLineEdit::EchoMode::Password); else ui->edAskAddress->setEchoMode(QLineEdit::EchoMode::Password);
    if (SuperAdminProoved)  ui->edAskAddress->setEchoMode(QLineEdit::EchoMode::Password);
}

void MainWindow::Admin1Click()
{
    WidgetAction(ui->Panel5);
    ui->Label6->setText("Пароль администратора");
    ui->edAskAddress->setText("");
    Panel5Tag = 2;//показали кнопке Применить, чей пароль вводим
    ui->edAskAddress->setFocus();
    if (Blink) ui->edAskAddress->setEchoMode(QLineEdit::EchoMode::Password); else ui->edAskAddress->setEchoMode(QLineEdit::EchoMode::Password);
    if (SuperAdminProoved)  ui->edAskAddress->setEchoMode(QLineEdit::EchoMode::Password);
}

QString MainWindow::EndOfLine()
{
    // Returns string of going on new line
    QString ss;
    switch (local_OS)
    {
        case 0: ss = "\x0D\x0D\x0A"; break;
        case 1: ss = "\x0D"; break;
        case 2: ss = "\n"; break;
    }
    return ss;
}

void MainWindow::ShowBaloo(QStringList st)
{
   if(!ui->cbEnableBaloons->isChecked()){
    if(isWin10_8) m_trayIcon->showMessage("MicroLocker", st.at(st.count()-1), QSystemTrayIcon::Information, 5000);
    else m_trayIcon->showMessage("MicroLocker", st.join("\n"), QSystemTrayIcon::Information, 5000);}
}

QString MainWindow::wgtClBg(QLabel *obj)
{
    QString snt = obj->styleSheet();
    int var;
    for (var = 18; var < snt.length(); ++var) {
        if(snt.at(var)==';') break;
    }
    return snt.mid(18, var-18);
}

bool MainWindow::turnOnOffLed(QLabel *obj, QString color)
{
    if(obj==NULL) return 0;
    bool r;
    QString su;
    QString snt = obj->styleSheet();
    int var;
    for (var = 18; var < snt.length(); ++var) {
        if(snt.at(var)==';') break;
    }
    //snt.data()[]
    su = snt.mid(18, var-18);
    if(color!="")
    {
        snt.replace(18,var-18,color);//а тут просто ставим цвет
        obj->setStyleSheet(snt);
    }
    if(clGreen==su||clMaroon==su||clBlue==su||clPurple==su||su=="green"||su=="maroon"||su=="navy") r=false;
        else r=true;
    return r;
}




//дальше тупа пытаюсь перевести код из делфи но не факт



void MainWindow::TimerOFFcomputerTimer()
{
    if(serial->isOpen()==false) return;//только когда получена инфа от микры, а то в сохраненной переменной будет Blocking...
    if(ui->cbEnableShutDownComputerAtTimeTable->isChecked()==false) return;//17-12-2018
    if(!turnOnOffLed(ui->Shape6))//не Blocking //без второго параметра просто проверка
    {
        ForComputerOFF_Conter = 0;
        return;
    }
    ForComputerOFF_Conter++;//inc()
    if (ForComputerOFF_Conter<=3) ShowVessageInStatusBarNow(tr("Готовимся к выключению компьютера [")+QString::number(ForComputerOFF_Conter)+"]");
    if (ForComputerOFF_Conter>3)
    {
       SaveToIniFile(0);
       TimerOFFcomputer->stop();
       doCloseDownClick(0);
       //ShowMessage('ShutOff...');
       QMessageBox::information(this, "ВНИМАНИЕ!","Выключение компа");
    }
}


void MainWindow::ShowVessageInStatusBarNow(QString ss)
{
  QString vv;
  vv = ss;
  if(vv.length()>200)
  {
//      vv.resize(200-3);
      vv.chop(3);
      vv = vv + "...";
  }
  ui->statusBar->showMessage(vv);
  ClearStatusBarTimer->start();
}


void MainWindow::ClearStatusBarTimerTimer()
{
    ClearStatusBarTimer->stop();
    ui->statusBar->showMessage("");
}

void MainWindow::DeadHendTimerTimer()
{
    int aa;

    ui->La_DeadHandConter->setVisible((ForDeadHendConter>10));
    ui->La_DeadHandConter->setText("["+QString::number(ForDeadHendConter)+"]сек.");//16-07-2018
    ForDeadHendConter++;
    aa = (60*ui->edtDeadHand->text().toInt());
    if (ForDeadHendConter==(aa-1))        //16-07-2018
       { //однократно шлём тут
       if (ui->cbCanSendEmailByDeadHendTimer->isChecked())
          {
//          SendMail(edtSMTP_ServerName.Text+':'+edtSMTP_ServerPort.Text,//26-01-2019
//             'NITRINO_MICRO->Report SN: '+LE_SerNum.Text,
//             edtMailTo.Text,
//             {edtMailToCopy.Text}'',
//             edtMailFrom.Text,
//             'Нет связи с ПАК!',
//             edtMessage.Text,
//             edtSMTPLogin.Text,
//             edtSMTPPasswort.Text,0,0,0,0,0);


       //    connect(smtp, SIGNAL(status(QString)), this, SLOT(mailSent(QString)));
           if(prepSend()) return;
           smtp->sendMail(ui->edtSMTP_ServerName->text()+":"+ui->edtSMTP_ServerPort->text(),//порт цепляем через двоеточие 25-01-2019
                          "NITRINO_MICRO->Report SN: "+ui->LE_SerNum->text(), //'тема письма',
                          ui->edtMailTo->text() ,  //'имя получателя<[email protected]>'
                          ui->edtMailFrom->text(), //'имя отправителя<[email protected]>'
                          tr("Нет связи с ПАК!").toHtmlEscaped(),//'тело письма'
                          ui->edtSMTPLogin->text(),//'логин'
                          ui->edtSMTPPasswort->text(),//'пароль'
                          uiatt,//загрузка файлов
                          ui->SSL->isChecked(),//ssl
                          ui->auth->isChecked());//auth
          }
       ShowBaloo(STRLST);
       }
    if (ForDeadHendConter>=aa){
       if (ui->cbCanCyclicSend->isChecked()) ForDeadHendConter=0; else ForDeadHendConter=aa;}//повторять или не повторять мыло о молчании ПАК

}

void MainWindow::ForEnabledSendEmailTimerTimer()
{
    //int va; QString ss;

    ForEnabledSendEmailConter++;
    ui->LA_ForEnabledSendEmailConter->setText("[" + QString::number(ForEnabledSendEmailConter) + "]");

    int pauseSec = ui->edtPauseUntilCanToSendEmaill->text().toInt();
    if (pauseSec <=0 )
        pauseSec = 1;

    int tickSec = ForEnabledSendEmailTimer->interval() / 1000;
    if (tickSec <= 0)
        tickSec = 1;

    int limitTicks = tickSec * pauseSec;

    if (ForEnabledSendEmailConter < limitTicks ){
        IcanToAnalyseColors = false;
        return;
    }

    ForEnabledSendEmailConter = limitTicks;
    IcanToAnalyseColors = true;

    if (!MakeMessageForSMTP()){
        return;
    }

    if (StringAlrm == StringAlrm_old) {
        return;
    }

    if (!smtp) {
        qDebug() << "ForEnabledSendEmailTimerTimer smtp is null, skip";
        return;
    }

    if (prepSend()) {
        return;
    }

    QString ss = ui->edtMessage->text()
                + EndOfLine()
                + StringAlrm
                + ui->edtMessageGut->text()
                + EndOfLine()
                 + StringReport;

    smtp->sendMail(
        ui->edtSMTP_ServerName->text() + ":" + ui->edtSMTP_ServerPort->text(),
        "NITRINO_MICRO->Report SN" + ui->LE_SerNum->text(),
        ui->edtMailTo->text(),
        ui->edtMailFrom->text(),
        ss.toHtmlEscaped(),
        ui->edtSMTPLogin->text(),
        ui->edtSMTPPasswort->text(),
        uiatt,
        ui->SSL->isChecked(),
        ui->auth->isChecked()

    );
    ShowBaloo(STRLST); // пока заготовка
    StringAlrm_old = StringAlrm;

    //ForEnabledSendEmailConter++;
    //va = QString::number(ForEnabledSendEmailTimer->interval()/1000*ui->edtPauseUntilCanToSendEmaill->text().toInt(), 'f', 0).toInt();//в тиках таймера время ожидания
    //if (ForEnabledSendEmailConter >= va)
    //   {
    //   ForEnabledSendEmailConter = va;      //сюда зашли, - можно уже отсылать
    //   IcanToAnalyseColors = true;//23-04-2020
    //   if (MakeMessageForSMTP()==true){//если алармы присуствуют
    //   if (StringAlrm!=StringAlrm_old) //и если не повтор
    //      {
    //      ss = ui->edtMessage->text()+EndOfLine()+StringAlrm+ui->edtMessageGut->text()+EndOfLine()+StringReport;//23-11-2019

//          SendMail(edtSMTP_ServerName.Text+':'+edtSMTP_ServerPort.Text,//порт цепляем через двоеточие 25-01-2019
//             'NITRINO_MICRO->Report SN: '+LE_SerNum.Text,
//             edtMailTo.Text,
//             {edtMailToCopy.Text}'',
//             edtMailFrom.Text,
//             {edtMeesageGut.Text}ss,
//             edtMessage.Text,
//             edtSMTPLogin.Text,
//             edtSMTPPasswort.Text,0,0,0,0,0);
//if(prepSend()) return;
          //smtp->sendMail(ui->edtSMTP_ServerName->text()+":"+ui->edtSMTP_ServerPort->text(),//порт цепляем через двоеточие 25-01-2019
          //               "NITRINO_MICRO->Report SN: "+ui->LE_SerNum->text(), //'тема письма',
          //               ui->edtMailTo->text() ,  //'имя получателя<[email protected]>'
          //               ui->edtMailFrom->text(), //'имя отправителя<[email protected]>'
          //               ss.toHtmlEscaped(),//'тело письма'
          //               ui->edtSMTPLogin->text(),//'логин'
          //              ui->edtSMTPPasswort->text(),//'пароль'
          //               uiatt,//загрузка файлов
          //               ui->SSL->isChecked(),//ssl
          //               ui->auth->isChecked());//auth
          //ShowBaloo(STRLST);//пока заготовка

          //}

       //StringAlrm_old = StringAlrm;}
       //} else IcanToAnalyseColors = false;//23-04-2020;
    //ui->LA_ForEnabledSendEmailConter->setText("["+QString::number(ForEnabledSendEmailConter)+"]");

}

void MainWindow::GiveAllParametersTimerTimer()
{
    forAllParametersTimer++;
    if (forAllParametersTimer>=11)
       {
       btnGIVE_ALL_PARAMETERSClick();
       GiveAllParametersTimer->stop();
       forAllParametersTimer = 0;
       ///////????ForServiceDateTimer.Enabled:=True;//запуск таймера проверки даты обслуживания и отсылки мыла
       }
}

void MainWindow::TimerViewValuesTimer()
{
    //ui->menu_2->setEnabled(0);
    ui->menu_2->menuAction()->setVisible(((AdminProoved==true) || (UserProoved==true)));
    //ui->menu_2->setHidden(1);
//    ui->menu_2->setVisible

//    ui->menu_2->setTitle("");

      if (!serial->isOpen()) return;//таймер отображения значений
    if (!AutoLocker)
      {
      ui->LabeledEdit1->setText(QTime::currentTime().toString("HH:mm:ss"));

      ui->LE_Te1->setText(QString::number(T1/100.));
      ui->LE_Te2->setText(QString::number(T2/10.));
      ui->LE_Dust1->setText(QString::number(Dust1/10.));
      ui->LE_Dust2->setText(QString::number(Dust2/10.));

      if (T1_local_max<T1) T1_local_max = T1;
      if (T2_local_max<T2) T2_local_max = T2;
      if (Dust1_local_max<Dust1) Dust1_local_max = Dust1;
      if (Dust2_local_max<Dust2) Dust2_local_max = Dust2;

      ui->LA_T1_local_max->setText(QString::number(T1_local_max/100.));
      ui->LA_T2_local_max->setText(QString::number(T2_local_max/10.));
      ui->LA_Dust1_local_max->setText(QString::number(Dust1_local_max/10.));
      ui->LA_Dust2_local_max->setText(QString::number(Dust2_local_max/10.));

      ui->Label49->setText(QString::number(Dust_Zero1));
      ui->Label50->setText(QString::number(Dust_Zero2));
      ui->LE_ValueOfOpenCloseSensor->setText(tr("0x") + QString::number(ValueSensor,16).toUpper());

         SetColorOfShape("Sh_GAS_FLAG",Statuss,1);
         SetColorOfShape("Shape",Regim1,0);
         SetColorOfShape("Shape_Sleep",DatOFF_0,2);
         SetColorOfShape("Shape_Dust",BreakDown0,1);

         SetColorOfShapeAndLabel("Sh_PORTB","LA_PORTB",BitsPorogs0,1);
         SetColorOfShapeAndLabel("Sh_PORTC","LA_PORTC",BitsPorogs1,1);
      } else
         {
         //для замка Stand Alone 18-03-2020
        /* если я это не видел значит этого нет
         le_SysTime.Text:=IntToStr(SYS_TIME);//18-03-2020
         le_ValuePWM.Text:=IntToHex(Locker_ValuePWM,2);
         le_PWMold.Text:=IntToHex(Locker_ValuePWM_old,2);
         le_ValueSensor.Text:=IntToHex(Locker_ValueSensor,2);
         le_NakachkaConter.Text:=IntToStr(Locker_NakachkaConter);
        */
         SetColorOfShape("Sha_GAS_FLAG",Locker_GAS_FLAG0,1);
         SetColorOfShape("Sha",Locker_PORTA,0);
         SetColorOfShape("Sha_PORTB",Locker_PORTB,2);
         SetColorOfShape("Sha_PORTC",Locker_PORTC,3);
         }

}

void MainWindow::AsquisionTimerTimer()
{
    QPushButton *bubu;
    //QPushButton* bubu = new QPushButton ("&Click me", this);
    Blink = !Blink;
    //LA_LockNumberCount.Caption:=IntToStr(LockerNumberConter);если я это не видел значит этого нет
    CheckToSendSpecialNumber();
    CheckSpecialNumber();
    if (!serial->isOpen()) return;//

    if (AutoLocker) {//20-03-2020
    if (GiveAllParameters == true)
    {
        switch ( AllParameterConter ) {
        case 0:
          btn_GiveTeleClick(); ShowVessageInStatusBarNow("Дай телеметрию");
          break;
        case 1:
        case 2:
        case 3:
          // Code
          break;
        case 4:
          btn_GiveNumberClick(); ShowVessageInStatusBarNow("Номер"); //21-04-2020
          break;
        case 5:
          btnGiveVersionClick(); ShowVessageInStatusBarNow("Дай версию прошивки");
          break;
        case 6:
          btnGiveWhoIsAutorClick();
          break;
        case 7:
        case 8:
          // Code
          break;
        case 9:
          if (NeedToSetUpNumber)  {
              bubu = new QPushButton ("", this);
              bubu->setObjectName("0"); //bubu.Tag = 0;
              btn_WriteNumberClick(bubu);
              bubu->destroyed();
          }//21-04-2020
          break;
        case 10:
          btn_GiveTeleClick(); ShowVessageInStatusBarNow("Дай телеметрию еще разок");
          break;
        case 11:
          DelalProverku = false;//разрешил проверку, которая вызывается из Asq...Timer
          break;
        case 12:
            AllParameterConter = 13;
          btnSMTPFastEmailClick(NULL);//20-03-2020
                if ((ui->cbGlobalEnabledMail->isChecked()) && (ui->cbCanWriteMessageAboutSend->isChecked())) ShowVessageInStatusBarNow("Отправка первого сообщения...");
          break;
        default:
            GiveAllParameters = false;
            AllParameterConter = 0;
            ui->cbAutoAsquision->setChecked(1);//и включили автоопрос тут

          break;
        }
        AllParameterConter++;
        return;
    }
    }

    if (AutoLocker==false) {//20-03-2020
    if (GiveAllParameters==true)
    {
        switch ( AllParameterConter ) {
        case 0:
          btn_GiveMaximumsClick(); ShowVessageInStatusBarNow("Запрос максимумов");
          break;
        case 1:
          btn_GiveTeleClick(); ShowVessageInStatusBarNow("Дай телеметрию");
          break;
        case 2:
          btnReadRGBsClick(); ShowVessageInStatusBarNow("Запрос свойств RGB");//03-07-2018
          break;
        case 3:
          btnGiveVersionClick(); ShowVessageInStatusBarNow("Дай версию прошивки");
          break;
        case 4:
          btnGiveTimeWithoutAquisionClick(); ShowVessageInStatusBarNow("Запрос времени без опроса");
          break;
        case 5:
          btnGiveWhoIsAutorClick(); /* ShowVessageInStatusBarNow('Автор прошивки'); */
          break;
        case 6:
          btnGiveIDofCompClick(); ShowVessageInStatusBarNow("Запрос ID девайса");
          break;
        case 7:
          btnSynchroniseDateTimeClick(); ShowVessageInStatusBarNow("Синхронизация времён");  //вместо ОК тут номерок Number
          break;
        case 8:
          btn_GiveTimesClick(); ShowVessageInStatusBarNow("Запрос всех времён");
          break;
        case 9:
          btn_Give_Journal_TimesClick(); ShowVessageInStatusBarNow("Запрос журнала времён");//02-11-2020
          break;
        case 10:
          btnGiveTheTimeWithoutAnswerClick(); ShowVessageInStatusBarNow("Запрос времени без ответов");
          break;
        case 11:
          btnGiveSerNumClick(); ShowVessageInStatusBarNow("Дай серийный номер");//21-06-2018
          break;
        case 12:
          btnGiveMailAddressClick(); ShowVessageInStatusBarNow("Дай суперстроку");//24-01-2019
          break;
        case 13:
          btn_GiveTeleClick(); ShowVessageInStatusBarNow("Дай телеметрию еще разок");
          break;
        case 14:
          SendShortCommand(1,ui->ComboBox1->currentText().toInt()); ShowVessageInStatusBarNow("Запрос статусов");
          break;
        case 15:
          btnClearLocalMaxClick(); ShowVessageInStatusBarNow("Очистка локальных максимумов");
          if (NeedToSetUpNumber) {
              bubu = new QPushButton ("", this);
              bubu->setObjectName("0"); //bubu.Tag = 0;
              btn_WriteNumberClick(bubu);
              bubu->destroyed();
          }//06-04-2020
          break;
        case 16:
          btnGiveNumberOfComputerONClick(); ShowVessageInStatusBarNow("Чтение количества включений компьютера");
          break;
        case 17:
          btnGiveNumberOfComputerCRACKClick(); ShowVessageInStatusBarNow("Чтение количества открытий крышки корпуса компьютера");
          break;
        case 18:
          btnGiveNumberOfComputerCLOSEClick(); ShowVessageInStatusBarNow("Чтение количества закрытий крышки корпуса компьютера");
          break;
        case 19:
          btn_GiveNumberClick();//06-04-2020
          DelalProverku = false;//разрешил проверку, которая вызывается из Asq...Timer
          AllParameterConter = 20;
                if (turnOnOffLed(ui->Sh_GAS_FLAG2)) btnSMTPFastEmailClick(NULL);//требует проверки не факт
                else if (ui->cbCanSendLastJournal->isChecked()) btnSMTPFastEmailClick(NULL);
                if ((ui->cbGlobalEnabledMail->isChecked())&&(ui->cbCanWriteMessageAboutSend->isChecked())) ShowVessageInStatusBarNow("Отправка первого сообщения...");
          break;

        default:
            GiveAllParameters = false;
            AllParameterConter = 0;
            ui->cbAutoAsquision->setChecked(true);//и включили автоопрос тут
          break;
        }
        AllParameterConter++;
        return;
    }
    }

    if (ui->cbAutoAsquision->isChecked()==false) return;//разрешение опроса

    if (Blink) SendShortCommand(6,ui->ComboBox1->currentText().toInt()); else SendShortCommand(1,ui->ComboBox1->currentText().toInt());

}

void MainWindow::CheckPassTimerTimer()
{
    CheckingPazzfort();
    if (AdminProoved) ui->la_Admin->setText("A"); else ui->la_Admin->setText("_");
      if (UserProoved)  ui->la_User->setText("U"); else ui->la_User->setText("_");

      ui->btnChangeNarabotkaTime->setEnabled(SuperAdminProoved);//23-10-2018
      ui->btnWriteSerNum->setVisible(SuperAdminProoved);//23-10-2018
      //ui->La_Autor.Visible:=gbBaloon.Visible;//23-10-2018
      ui->LA_Trying->setVisible(SuperAdminProoved);//23-11-2019
      ui->btnGiveWhoIsAutor->setVisible(SuperAdminProoved);//23-10-2018
      ui->btnWriteAdminPass->setVisible(SuperAdminProoved);//25-01-2019
      ui->btn_GiveTele->setVisible(SuperAdminProoved);//25-11-2019
      ui->btn_GiveStatusen->setVisible(SuperAdminProoved);
      ui->la_User->setVisible(SuperAdminProoved);
      ui->la_Admin->setVisible(SuperAdminProoved);
      ui->LabeledEdit1->setVisible(SuperAdminProoved);
      ui->label->setVisible(SuperAdminProoved);
      if (AutoLocker==false) ui->btn_Naka4ka->setVisible(false);            //09-04-2020
      if (AutoLocker==true)  ui->btn_Naka4ka->setVisible(SuperAdminProoved);//09-04-2020
      ui->Panel1->setVisible(SuperAdminProoved);//09-04-2020

      ui->action_7->setVisible(AdminProoved);//N21//09-04-2020
      ui->action_8->setVisible(AdminProoved);//N22.//09-04-2020
      ui->action_9->setVisible(AdminProoved);//N23.//09-04-2020
      ui->action_11->setVisible(AdminProoved);//N25.//09-04-2020
      ui->action_12->setVisible(AdminProoved);//N26.//09-04-2020
      ui->action_13->setVisible(AdminProoved);//N27.//09-04-2020
      ui->action_14->setVisible(AdminProoved);//N29.//09-04-2020


      if (SuperAdminProoved==false) //09-04-2020
         {
         if (AutoLocker==false) setWindowTitle(tr("NITRINOnet Light Micro ") + tr("V1.01 - Полный режим работы NITRINOnet Light Micro"));
         if (AutoLocker==true)  setWindowTitle(tr("NITRINOnet Light Micro ") + tr("V1.01 - Автономный режим работы замка"));
         }
      if (AutoLocker==false)  ui->LA_AutoLocker->setText(tr("Полный режим работы NITRINOnet Light Micro"));
                          else ui->LA_AutoLocker->setText(tr("Автономный режим работы замка"));
      if (AutoLocker==true)
         {
         //ui->Shape1.Brush.Color:=ui->Sha1.Brush.Color;?????????????
         //ui->Shape2.Brush.Color:=ui->Sha2.Brush.Color;??????????????
         //Panel4.BringToFront;
         } else
             {
             //Panel4.BringToFront;
      }
}

void MainWindow::TimerForAutoConnectionTimer()
{
    //таймер для автоконнекта.
    TimerAutoConnectConter++;
    if (TimerAutoConnectConter>=30)
       {
       TimerForAutoConnection->stop();
       TimerAutoConnectConter = 0;
       openSerialPort();//открываем порт
//        if(!serial->isOpen()) //LineEnabled;
//        {
//            QMessageBox::warning(this, "ВНИМАНИЕ!","Проверь параметры COM-порта!");
//        }
       PortName = serial->portName();
       CheckExistingCOMport();//08-04-2017 проверка существования СОМ-порта
       if (COMportExist==true)   //если существует, то соединились
          {
          btnON_Off_LineClick(NULL); ShowVessageInStatusBarNow("COM-port опознан");
          }
//          else {ShowVessageInStatusBarNow("COM-port не найден!");}
       }

}

void MainWindow::TimerAlphaUPTimer()
{
    AlphaConter++;
    /*
    if (Phase1)
    {
    //ui->La_Blend_Value->setText("Launcher "+QString::number(AlphaConter)+" Blend: "+QString::number(BalooForm.AlphaBlendValue)+" Heigth: "+QString::number(He+80)+" Form Heigth: "+QString::number(BalooForm.Height));

    //if AlphaConter>=35 then
    if ((BalooForm.AlphaBlendValue+6)>=255)
       {
       AlphaConter = 0;
       Phase1 = false; Phase2 = true;
       //TimerAlphaUP.Enabled:=False;
       //BalooForm.TimerAlphaDOWN.Enabled:=True;
       } else BalooForm.AlphaBlendValue:=BalooForm.AlphaBlendValue+6;
    }

    if (Phase2)
    {
    La_Blend_Value.Caption:='N I T R I N O '+IntToStr(AlphaConter)+' Blend: '+IntToStr(BalooForm.AlphaBlendValue);

    //BalooForm.Update;
    //if AlphaConter>=64+5 then
    if (BalooForm.AlphaBlendValue-3)<=20 then
       {
       AlphaConter = 0;
       TimerAlphaUp.Enabled = false;
       BalooForm.Visible = false;
       Phase2 = false;
       } else BalooForm.AlphaBlendValue:=BalooForm.AlphaBlendValue-3;
    }
    */
}

void MainWindow::TimerAlphaTestTimer()
{

    //- тестовый 8-секундный таймер для инициации списка для балона и вызова ShowBaloo()
    return;
    ShowBaloo(STRLST);
    //на вкладке "Служебная информация" - для тестирования заведен флажок cbShowBaloon
    //и кнопка для вызова  для тестирования в интерфейсе
    //при активном окне - работать ими - при свернутом в трей - запущен тестовый таймер 8c=5c+3c

}

void MainWindow::CheckFirstPortTimerTimer()
{
    //label 1,2,3;
//    const auto CRLF ='\r\n';
//    const auto ESC  ='0x1B';
//    const auto CTRLZ='0x1A';
    int LeFP;
         QString tt,ForTele;
         QByteArray ss;
         int o,u,RX_Length,CheckSumma;
         uchar ReceiveRS485Address;//06-10-2009
         uchar coommaanndd;//10-10-2019


    ///////inc(SYS_TIME);//////////////////
    if (NaPeredache) return;
    if (WasUpdatedRx)
       {//обновление окна терминала по глобальным переменным ShowTerminalString и WasUpdatedRx
        try
        {
        AnalyseString.append(ShowTerminalString);//05-06-2009
        ss = ShowDataString(ShowTerminalString);
        WasUpdatedRx = false;
        if (ui->DumpEnabled->isChecked())
           { //работаем с терминалами
           if (ui->MyTerminalRE->document()->lineCount()>=1999) ui->MyTerminalRE->document()->clear();
           if (ui->MemoDEC->document()->lineCount()>=1999) ui->MemoDEC->document()->clear();
           if (ui->MemoSTR->document()->lineCount()>=1999) ui->MemoSTR->document()->clear();
           ui->MyTerminalRE->appendPlainText(ss);    ui->Label9->setText("Line: "+QString::number(ui->MyTerminalRE->document()->lineCount()));
           ss = ShowDECString(ShowTerminalString);
           ui->MemoDEC->appendPlainText(ss);
           ss = ShowSTRString(ShowTerminalString);
           ui->MemoSTR->appendPlainText(ss);
           }
        }
        catch(...)
        {
        //ничего не делаем, чтобы не потерять эту строчку, т.е. не сбрасываем
        //WasUpdatedRx, чтобы в OnRxChar просто добавить к невыведенной строке
        //ShowTerminalString новую из порта
        }
       }
    try
    {
    /*1:не знаю что это*/ LeFP = AnalyseString.length();//LengthFP;


    if (LeFP<5) return;//если коротенький, то вышли (минимум=AA 55 Len Comm CS)
        while  (AnalyseString.indexOf(QByteArray::fromHex("AA55"))!=-1)
       {
        //if Length(AnalyseString)<5 then exit;
    //пакетики считаем между CRLF-ми только не в режиме ДАННЫХ
    //если пакет=ОК, то текущая команда = None

     if (!BeginPacket)
        {
        SynchroPosition = AnalyseString.indexOf(QByteArray::fromHex("AA55"));
        if (SynchroPosition==-1) { AnalyseString.clear(); return;}
        if (AnalyseString.length()<5) return;
        BeginPacket = true; //нашли предполагаемое начало пакета
        }
        u = SynchroPosition;
        //проверим длину
        u = u+2;
        RX_Length = uchar(AnalyseString.at(u)); //длину посылки положили
     if (RX_Length>70)
        {   //сбой длины пакета
        AnalyseString = AnalyseString.mid(u,AnalyseString.length()-u+1);//откусили слева синхро
        BeginPacket = false;
        tt = ShowDataString(AnalyseString);//просто посмотреть
        ShowMessageInCaption("Packet Size falled!");
        continue;//продолжаем искать синхру
        }
     if ((RX_Length)>(AnalyseString.length()-u+1)) return;//из порта меньше, чем ожидаемая посылка

     AnalyseString =  AnalyseString.mid(u,AnalyseString.length()-u+1);//откусили слева синхро
     CheckSumma = 0; ss.clear();    tt.clear();
     for (o=0; o<RX_Length; o++)
         {
         ss.append(AnalyseString.at(o));//взяли байтик
         CheckSumma = CheckSumma ^ uchar((ss[o]));
         }
         tt = ShowDataString(AnalyseString);//просто посмотреть
         ui->DataLatch->setText(tt+"  "+QString::number(CheckSumma));
         tt = ShowDataString(ShowTerminalString);
     if (CheckSumma!=0)
        {
        BeginPacket = false;
        ShowMessageInCaption("Check Summ falled!");
        //AnalyseString:=Copy(AnalyseString,RX_Length+1,Length(AnalyseString)-RX_Length);
        //continue;
        }
     // WriteBottomPanel(ss);
      BeginPacket = false;//всё - теперь обработаем и выйдем
      AnalyseString = AnalyseString.mid(RX_Length,AnalyseString.length()-RX_Length);


    //***************пошёл разбор команд**********************
      if ((uchar(ss[1])==0x22)||(uchar(ss[1])==0x33)||(uchar(ss[1])==0x08)||(uchar(ss[1])==0x44)||(uchar(ss[1])==0x48)||(uchar(ss[1])==0x82)||(uchar(ss[1])==0x17)) //пришла телеметрия - надо распихать
         {
         coommaanndd = uchar(ss[1]);//команду притарили

         ForDeadHendConter = 0;//23-11-2019

         ReceiveRS485Address = uchar(ss[2]);//06-10-2009 схватили сетевой аддресс
         ss = ss.mid(2,RX_Length-2/*+1*/);

         tt = ShowDataString(ss);

         if (ReceiveRS485Address==uchar(ui->ComboBox1->currentText().toInt())) //если адрес совпал...
         {
         if (coommaanndd==0x82)
            {//18-03-2020 это теле с замка
            SYS_TIME = (uchar(ss[1]) << 24)|(uchar(ss[2]) << 16)|(uchar(ss[3]) << 8)|(uchar(ss[4]) << 0);
            Locker_ValuePWM = (uchar(ss[5]));
            Locker_ValuePWM_old = (uchar(ss[6]));
            Locker_ValueSensor = (uchar(ss[7]));
            Locker_GAS_FLAG0 = (uchar(ss[8]));
            Locker_PORTA = (uchar(ss[9]));
            Locker_PORTB = (uchar(ss[10]));
            Locker_PORTC = (uchar(ss[11]));
            Locker_NakachkaConter = (uchar(ss[12]));

            //AutoLocker:=True;
            }

         if ((coommaanndd!=0x08)&&(coommaanndd!=0x17))
            {//25-11-2019 в этой команде плата не шлёт эти переменные
            SYS_TIME = (uchar(ss[1]) << 24)|(uchar(ss[2]) << 16)|(uchar(ss[3]) << 8)|(uchar(ss[4]) << 0);
            Regim0 = uchar(ss[5]);
            Regim1 = uchar(ss[6]);
            Statuss = uchar(ss[7]);
            }

         if (coommaanndd==0x22)
            {
            T1 =         (uchar(ss[8]) << 8)|(uchar(ss[9]) << 0);
            T2 =         (uchar(ss[10]) << 8)|(uchar(ss[11]) << 0);
            Dust1 =      (uchar(ss[12]) << 8)|(uchar(ss[13]) << 0);
            Dust2 =      (uchar(ss[14]) << 8)|(uchar(ss[15]) << 0);
            Dust_Zero1 = (uchar(ss[16]) << 8)|(uchar(ss[17]) << 0);
            Dust_Zero2 = (uchar(ss[18]) << 8)|(uchar(ss[19]) << 0);
            ValueSensor =(uchar(ss[20]) << 8)|(uchar(ss[21]) << 0);
            ui->LA_Trying->setText(QString::number(uchar(ss[22])));
            }

         if (coommaanndd==0x33)
            {
            T1_max1 = (uchar(ss[8]) << 8)|(uchar(ss[9]) << 0);
            T1_max2 = (uchar(ss[10]) << 8)|(uchar(ss[11]) << 0);
            T1_max3 = (uchar(ss[12]) << 8)|(uchar(ss[13]) << 0);
            T1_max4 = (uchar(ss[14]) << 8)|(uchar(ss[15]) << 0);

            T2_max1 = (uchar(ss[16]) << 8)|(uchar(ss[17]) << 0);
            T2_max2 = (uchar(ss[18]) << 8)|(uchar(ss[19]) << 0);
            T2_max3 = (uchar(ss[20]) << 8)|(uchar(ss[21]) << 0);
            T2_max4 = (uchar(ss[22]) << 8)|(uchar(ss[23]) << 0);

            Dust1_max1 = (uchar(ss[24]) << 8)|(uchar(ss[25]) << 0);
            Dust1_max2 = (uchar(ss[26]) << 8)|(uchar(ss[27]) << 0);
            Dust1_max3 = (uchar(ss[28]) << 8)|(uchar(ss[29]) << 0);
            Dust1_max4 = (uchar(ss[30]) << 8)|(uchar(ss[31]) << 0);

            Dust2_max1 = (uchar(ss[32]) << 8)|(uchar(ss[33]) << 0);
            Dust2_max2 = (uchar(ss[34]) << 8)|(uchar(ss[35]) << 0);
            Dust2_max3 = (uchar(ss[36]) << 8)|(uchar(ss[37]) << 0);
            Dust2_max4 = (uchar(ss[38]) << 8)|(uchar(ss[39]) << 0);
            ShowMaximums();
            }
          if (coommaanndd==0x44)
          {
         DatOFF_0 = uchar(ss[8]);
//         {Stat_Spider:=byte(ss[9]);
//         Stat_Dust:=  byte(ss[10]);}
         BreakDown0 =  uchar(ss[11]);
//         {Stat_Vibro:= byte(ss[12]);
//         Stat_Global_OFF:=byte(ss[13]);}
         BitsPorogs0 = uchar(ss[14]);
         BitsPorogs1 = uchar(ss[15]);
//         {Dust_Type:=byte(ss[16]);}
         NumberOfComputerCRACK = ((uchar(ss[17])) << 8) + uchar(ss[18]);
         NumberOfComputerCLOSE = ((uchar(ss[19])) << 8) + uchar(ss[20]);
         ShowStatusen();
         }
         if (coommaanndd==0x48)
         {
         Te_internal_rgb =     (uchar(ss[3+5]) << 24)+(uchar(ss[4+5]) << 16)+(uchar(ss[5+5]) << 8)+(uchar(ss[6+5]) << 0);
         Te_spider_1_rgb =     (uchar(ss[7+5]) << 24)+(uchar(ss[8+5]) << 16)+(uchar(ss[9+5]) << 8)+(uchar(ss[10+5]) << 0);
         Dust_1_rgb =     (uchar(ss[11+5]) << 24)+(uchar(ss[12+5]) << 16)+(uchar(ss[13+5]) << 8)+(uchar(ss[14+5]) << 0);
         Dust_2_rgb =     (uchar(ss[15+5]) << 24)+(uchar(ss[16+5]) << 16)+(uchar(ss[17+5]) << 8)+(uchar(ss[18+5]) << 0);

         ShowRGBs();
         }
          if (coommaanndd==0x08)
         {
         Day_MADE = uchar(ss[5]); Month_MADE = uchar(ss[6]); Year_MADE = uchar(ss[7]);
         Hour_MADE = uchar(ss[8]); Minute_MADE = uchar(ss[9]);

         Day_ON = uchar(ss[10]); Month_ON = uchar(ss[11]); Year_ON = uchar(ss[12]);
         Hour_ON = uchar(ss[13]); Minute_ON = uchar(ss[14]);

         Day_CRACK = uchar(ss[15]); Month_CRACK = uchar(ss[16]); Year_CRACK = uchar(ss[17]);
         Hour_CRACK = uchar(ss[18]); Minute_CRACK = uchar(ss[19]);

         Day_REPARE = uchar(ss[20]); Month_REPARE = uchar(ss[21]); Year_REPARE = uchar(ss[22]);
         Hour_REPARE = uchar(ss[23]); Minute_REPARE = uchar(ss[24]);

         delta_ON_Day = uchar(ss[25]); delta_ON_Month = uchar(ss[26]); delta_ON_Year = uchar(ss[27]);
         delta_ON_Hour = uchar(ss[28]); delta_ON_Minute = uchar(ss[29]);

         delta_WORK_Day = uchar(ss[30]); delta_WORK_Month = uchar(ss[31]); delta_WORK_Year = uchar(ss[32]);
         delta_WORK_Hour = uchar(ss[33]); delta_WORK_Minute = uchar(ss[34]);

         Day_NOW = uchar(ss[35]); Month_NOW = uchar(ss[36]); Year_NOW = uchar(ss[37]);
         Hour_NOW = uchar(ss[38]); Minute_NOW = uchar(ss[39]);

         Day_NextON = uchar(ss[40]); Month_NextON = uchar(ss[41]); Year_NextON = uchar(ss[42]);
         Hour_NextON = uchar(ss[43]); Minute_NextON = uchar(ss[44]);

         NumberOfComputerON = (uchar(ss[45]) << 8)|(uchar(ss[46]) << 0);//28-06-2019
         ShowTimes();   ShowMessageInCaption("Receved Times..." + tt);
         }

         if (coommaanndd==0x17)  //дата порогов 02-11-2020
         {
         Day_4Level_T1 =uchar(ss[5]); Month_4Level_T1 =uchar(ss[6]);Year_4Level_T1 =uchar(ss[7]);
         Hour_4Level_T1 =uchar(ss[8]);Minute_4Level_T1 =uchar(ss[9]);

         Day_4Level_T2 =uchar(ss[10]);Month_4Level_T2 =uchar(ss[11]);Year_4Level_T2 =uchar(ss[12]);
         Hour_4Level_T2 =uchar(ss[13]);Minute_4Level_T2 =uchar(ss[14]);

         Day_4Level_Dust1 =uchar(ss[15]);Month_4Level_Dust1 =uchar(ss[16]);Year_4Level_Dust1 =uchar(ss[17]);
         Hour_4Level_Dust1 =uchar(ss[18]);Minute_4Level_Dust1 =uchar(ss[19]);

         Day_4Level_Dust2 =uchar(ss[20]);Month_4Level_Dust2 =uchar(ss[21]);Year_4Level_Dust2 =uchar(ss[22]);
         Hour_4Level_Dust2 =uchar(ss[23]);Minute_4Level_Dust2 =uchar(ss[24]);


         ShowTimes();   ShowMessageInCaption("Receved 4-th Level Times..." + tt);
         }

         }


         ShowMessageInCaption("Receved telemetry..." + tt);  ForTele ="";

         tt = ShowDataString(ForTele.toUtf8());

         if (ss=="") break;
         continue;
         } //********конец теле********

      if (uchar(ss[1])==0x06)//пришлo дай теле
         {
         ss = ss.mid(1,RX_Length-1+1);//отрезали команду и контрольную сумму
         tt = ShowDataString(ss);






         ShowMessageInCaption("GiveTele...");

         if (ss =="") break;
         continue;
         } //

      if (uchar(ss[1])==0x34)//пришлa version
         {
         ss =ss.mid(2,RX_Length-1+1);//отрезали команду и контрольную сумму
         tt =ShowDataString(ss);
         ShowMessageInCaption("Version...");
         ss =ss.mid(1,19);
         ui->LE_Version->setText(ss);
         //ui->LA_Version->setText(ss);//19-03-2020
         if (ss=="") break;
         continue;
         }
      if (uchar(ss[1])==0x45)//пришлa SerNum
         {
         ss = ss.mid(1,RX_Length-1);//отрезали команду и контрольную сумму
         tt = ShowDataString(ss);
         ShowMessageInCaption("Serial Number...");
         ss = ss.mid(2,20);
         ui->LE_SerNum->setText(ss);
         if (ss=="")  break;
         continue;
         }
      if (uchar(ss[1])==0x70)//пришлый Number //02-04-2020
         {
         ss = ss.mid(3,RX_Length-4);//отрезали команду и контрольную сумму
         tt = ShowDataString(ss);
         ShowMessageInCaption("Serial Number......");
         LockerNumberFromLine = (uchar(ss[0]) << 24)|(uchar(ss[1]) << 16)|(uchar(ss[2]) << 8)|(uchar(ss[3]) << 0);
         if (LockerNumberFromLine==0)
                                   {
                                   NeedToSetUpNumber = true;//нужно установить номер
                                   LockerNumberConter = 102;//инит контер
                                   SaveToIniFile(1);//выборочно в ини
                                   }
         LockerNumberCS = CalcCRC16(MakeStringFromDWord(LockerNumberFromLine));
         //ui->LE_Number->setText(IntToHex(LockerNumberFromLine,8));
         if (ss=="") break;
         continue;
         }
      if (uchar(ss[1])==0x60)//пришлa адрес мыльный
         {
         ss = ss.mid(2,RX_Length-2);//отрезали команду и контрольную сумму
         tt = ShowDataString(ss);
         ShowMessageInCaption("Superstring...");
         ui->LE_MailAddress->setText(ss);
         if (ss=="")  break;
         continue;
         }

      if (uchar(ss[1])==0x20)//пришлo OK
         {
         ss = ss.mid(1,RX_Length-1+1);//отрезали команду и контрольную сумму
         tt = ShowDataString(ss);
         ShowMessageInCaption("OK...");

         if (ss=="") break;
         continue;
         } //********конец ОК********
      if ((uchar(ss[1])==0x21)||(uchar(ss[1])==0x41)) //пришлo ERROR
         {
         ss = ss.mid(1,RX_Length-1+1);//отрезали команду и контрольную сумму
         tt = ShowDataString(ss);
         ShowMessageInCaption("ERROR...");
         if (ss=="") break;
         continue;
         } //********конец егог********
      if (uchar(ss[1])==0x2C)//пришлo message
         {
         ss = ss.mid(3,RX_Length-4);//отрезали команду и контрольную сумму
         tt = ShowDataString(ss);
         ui->La_Autor->setText(ss);
         //ui->LA_Version->setText(ss);//19-03-2020
         ShowMessageInCaption("Message...");
         //MessageFromLine(ss);
         if (ss=="") break;
         continue;
         }//********конец мессаги********
      if (uchar(ss[1])==0x24) //пришлo Word
         {
         ss = ss.mid(2,RX_Length-2);//отрезали команду и контрольную сумму
         tt = ShowDataString(ss);

         if (CurrentAddres==2)
            {
            ui->LE_Time_Reset->setText(QString::number(((uchar(ss[1])) << 8) + uchar(ss[2])));
            }
         if (CurrentAddres==3)
            {
            ui->LE_ID_Comp->setText(QString::number(((uchar(ss[1])) << 8) + uchar(ss[2])));
            }
//         {
//         if CurrentAddres=4 then
//            begin
//            JournalCount:=((byte(ss[2])) shl 8) + byte(ss[3]);
//            LE_JournalCount.Text:=IntToStr(JournalCount);
//            end; }
         if (CurrentAddres==5)
            {
            ui->LE_TimeNoAswer->setText(QString::number(((uchar(ss[1])) << 8) + uchar(ss[2])));
            }
//         {if CurrentAddres=7 then
//            begin
//            Light_Sensor:=((byte(ss[2])) shl 8) + byte(ss[3]);
//            LE_Light_Sensor.Text:=IntToStr(Light_Sensor);
//            end;
//         if CurrentAddres=9 then
//            begin
//            JournalHead:=((byte(ss[2])) shl 8) + byte(ss[3]);
//            LE_JournalHead.Text:=IntToStr(JournalHead);
//            end; }
         if (CurrentAddres==16) //28-06-2019
            {
            NumberOfComputerON = ((uchar(ss[1])) << 8) + uchar(ss[2]);
            ui->LE_NumberOfComputerON->setText(QString::number(NumberOfComputerON));
            }   // {
//         if CurrentAddres=17 then //09-07-2019
//            begin
//            T1_1_Porog:=((byte(ss[2])) shl 8) + byte(ss[3]);
//            LE_1_Porog.Text:=FloatToStr(T1_1_Porog/10);
//            Label159.Caption:='БП порог 1 ('+ FloatToStr(T1_1_Porog/10) +')';
//            end;
//         if CurrentAddres=18 then //09-07-2019
//            begin
//            T1_2_Porog:=((byte(ss[2])) shl 8) + byte(ss[3]);
//            LE_2_Porog.Text:=FloatToStr(T1_2_Porog/10);
//            Label160.Caption:='БП порог 2 ('+ FloatToStr(T1_2_Porog/10) +')';
//            end;
//         if CurrentAddres=19 then //09-07-2019
//            begin
//            T1_3_Porog:=((byte(ss[2])) shl 8) + byte(ss[3]);
//            LE_3_Porog.Text:=FloatToStr(T1_3_Porog/10);
//            Label161.Caption:='БП порог 3 ('+ FloatToStr(T1_3_Porog/10) +')';
//            end;     }
         if (CurrentAddres==20) //27-08-2019
            {
            NumberOfComputerCRACK = ((uchar(ss[1])) << 8) + uchar(ss[2]);
            ui->LE_NumberOfComputerCRACK->setText(QString::number(NumberOfComputerCRACK));
            }
         if (CurrentAddres==21) //27-08-2019
            {
            NumberOfComputerCLOSE = ((uchar(ss[1])) << 8) + uchar(ss[2]);
            ui->LE_NumberOfComputerCLOSE->setText(QString::number(NumberOfComputerCLOSE));
            }

         ShowMessageInCaption("Word...");
         //MessageFromLine(ss);
         if (ss=="") break;
         continue;
         }



       }
    }
    catch(...)
    {
    ShowMessageInCaption("Synchronization fallt");
    }
}

void MainWindow::Timer1Timer()
{
    LedRxOFF(); Timer1->stop();
}

void MainWindow::Timer2Timer()
{
    LedTxOFF(); Timer2->stop();
}

void MainWindow::TimerDeleteMessagesTrayTimer()
{
    if(STRLST.count()>6)
    {
        QStringList LST;
        for(int i = 3; i<STRLST.count(); i++)
        {
            LST.append(STRLST.at(i));
        }
        STRLST = LST;
    }
}


void MainWindow::SaveToIniFile(uchar ffllaagg)
{
    QSettings settings("MicroLocker.ini",QSettings::IniFormat);//сохранить в MicroLocker.ini

    settings.beginGroup("Basic");
    settings.setValue("cbEnableShutDownComputerAtTimeTable", ui->cbEnableShutDownComputerAtTimeTable->isChecked());
    settings.setValue("cbEnableCOMonMessage", ui->cbEnableCOMonMessage->isChecked());
    settings.setValue("cbEnableBaloons", ui->cbEnableBaloons->isChecked());
    settings.setValue("AutoLocker", AutoLocker);//19-03-2020
    settings.endGroup();

    settings.beginGroup("Sensors");
    settings.setValue("Regim0", Regim0);
    settings.setValue("Regim1", Regim1);
    settings.endGroup();
}


void MainWindow::doCloseDownClick(bool Sender)
{

    //QHostInfo info = QHostInfo::fromName(QHostInfo::localHostName());
    if (Sender!=0)
    {
        int t =  QMessageBox::question(this, tr("Внимание!"),tr("Подтверди выключение ПК ")+QHostInfo::localHostName());
        if (t==QMessageBox::No) return;
    }
    #ifdef Q_OS_WIN32
        //QProcess::startDetached(tr("shutdown -s -f -c \"Запланированная остановка\" -t 10 -m ")+QHostInfo::localHostName());
        QProcess::startDetached("shutdown -s -f -t 00");
    #endif

    #ifdef Q_OS_LINUX
        //Для современных GNU/Linux
         //Создаем соединение с системной шиной D-Bus
        QDBusInterface logind{"org.freedesktop.login1", "/org/freedesktop/login1", "org.freedesktop.login1.Manager", QDBusConnection::systemBus()};
        const auto message = logind.callWithArgumentList(QDBus::Block, "CanPowerOff", {});
        QDBusPendingReply< QString > canPowerOff = message;
        Q_ASSERT(canPowerOff.isFinished());
        if (canPowerOff.isError()) {
            const auto error = canPowerOff.error();
            qWarning().noquote()
                    << QDBusInterface::tr("Asynchronous call finished with error: %1 (%2)")
                       .arg(error.name(), error.message());
            return;
        }
        if (canPowerOff.value() == "yes") {
            QDBusPendingReply<> powerOff = logind.callWithArgumentList(QDBus::Block, "PowerOff", {true, });
            Q_ASSERT(powerOff.isFinished());
            if (powerOff.isError()) {
                const auto error = powerOff.error();
                qWarning().noquote()
                        << QDBusInterface::tr("Asynchronous call finished with error: %1 (%2)")
                           .arg(error.name(), error.message());
                return;
            }
        } else {
            qCritical().noquote()
                    << QCoreApplication::translate("poweroff", "Can't power off: CanPowerOff() result is %1")
                       .arg(canPowerOff.value());
            return;
        }
    #endif


}

void MainWindow::btnON_Off_LineClick(bool Sender)
{
    if (AdminProoved==false && Sender!=0)
    {
        QMessageBox::information(this, tr("ВНИМАНИЕ!"),tr("Только с правами админа"));
        return;
    }
    try
    {
        if(Sender!=0)
        {
            if(serial->isOpen()) closeSerialPort();
            else openSerialPort();
        }

        if (serial->isOpen())
        {
            if (ui->cbEnableCOMonMessage->isChecked())//23-04-2020
            {
               m_trayIcon->showMessage("MicroLocker", "COM-порт открыт", QSystemTrayIcon::Information, 5000);
            }
        }

        serial->isOpen() ? DeadHendTimer->start() : DeadHendTimer->stop();
        serial->isOpen() ? ForEnabledSendEmailTimer->start() : ForEnabledSendEmailTimer->stop();
        if (ForEnabledSendEmailTimer->isActive())
        {//для разрешухи отсылки писем
            StringAlrm = ""; StringAlrm_old = ""; ForEnabledSendEmailConter = 0;
        }
        if (serial->isOpen()) GiveAllParametersTimer->start();//запустили таймер, по которому запросим все параметры
        else GiveAllParametersTimer->stop();
        if (serial->isOpen()) turnOnOffLed(ui->LedLine, clLime); else turnOnOffLed(ui->LedLine, clGreen);
        if (serial->isOpen()) MyPort_TriggersOnRxChar = true;
        CanSendResetWasCrackCommand = true;//25-11-2019 флаг возможности сброса WasCrack
    }
    catch(...)
    {
        QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("Проверь параметры СОМ-порта"));
        //closeSerialPort();
        //throw;  // перекидываем объект исключения дальше
    }
}

void MainWindow::btnSMTPFastEmailClick(bool Sender)
{
    Q_UNUSED(Sender);
    if (prepSend())
        return;

    if (!smtp) {
        QMessageBox::critical(this, tr("SMTP"), tr("SMTP-клиент не инициализирован."));
        return;
    }
    QString ss;

    if(ui->SSL->isChecked())
    {
          //ShowVessageInStatusBarNow(tr("Версия SSL: "+QSslSocket::sslLibraryBuildVersionString()));
         if(!QSslSocket::supportsSsl())
         {
             QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("SSL не поддерживается, отсуствуют файлы libcrypto-1_1, libssl-1_1"));
         }
    }

    if (AutoLocker)
        ss = tr("Автономный режим работы замка")+EndOfLine();
    else
        ss = tr("Полный режим работы NITRINOnet Light Micro")+EndOfLine(); //23-04-2020 в начала мессаги сообщаем вид работы

    if (MakeMessageForSMTP() == false)
        ss = ui->edtMessageGut->text() + EndOfLine() + ss + StringReport;
    else
        ss = ui->edtMessage->text() + EndOfLine()
             + ss
             + StringAlrm
             + EndOfLine()
             + StringReport;

    smtp->sendMail(
        ui->edtSMTP_ServerName->text() +":" + ui->edtSMTP_ServerPort->text(), //
        "NITRINO_MICRO->Report SN: " + ui->LE_SerNum->text(),
        ui->edtMailTo->text(),
        ui->edtMailFrom->text(),
        ss.toHtmlEscaped(),
        ui->edtSMTPLogin->text(),
        ui->edtSMTPPasswort->text(),
        uiatt,
        ui->SSL->isChecked(),
        ui->auth->isChecked()

        );

                                //ss:=edtMessage.Text+#13+#10+StringAlrm+edtMessageGut.Text+#13+#10+StringReport;
    //RichEdit1.Lines.Clear; RichEdit1.Lines.Add(ss);
//    SendMail(edtSMTP_ServerName.Text+':'+edtSMTP_ServerPort.Text,//порт цепляем через двоеточие 25-01-2019 'почтовый сервер',
//             'NITRINO_MICRO->Report SN: '+LE_SerNum.Text, //'тема письма',
//             edtMailTo.Text, //'имя получателя<[email protected]>'
//             {edtMailToCopy.Text}'',
//             edtMailFrom.Text, //'имя отправителя<[email protected]>'
//             {edtMeesageGut.Text}ss,//'тело письма'
//             edtMessage.Text, // ''
//             edtSMTPLogin.Text, //'логин'
//             edtSMTPPasswort.Text,0,0,0,0,0);//'пароль'
//if(prepSend()) return;

    //smtp->sendMail(ui->edtSMTP_ServerName->text()+":"+ui->edtSMTP_ServerPort->text(),//порт цепляем через двоеточие 25-01-2019
    //               "NITRINO_MICRO->Report SN: "+ui->LE_SerNum->text(), //'тема письма',
    //              ui->edtMailTo->text() ,  //'имя получателя<[email protected]>'
    //               ui->edtMailFrom->text(), //'имя отправителя<[email protected]>'
    //               ss.toHtmlEscaped(),//'тело письма'
    //               ui->edtSMTPLogin->text(),//'логин'
    //               ui->edtSMTPPasswort->text(),//'пароль'
    //               uiatt,//загрузка файлов
    //               ui->SSL->isChecked(),//ssl
    //               ui->auth->isChecked());//auth
}

void MainWindow::btn_GiveTeleClick()
{

    if (!AutoLocker) SendShortCommand(0x06,ui->ComboBox1->currentText().toInt());
                      else SendShortCommand(0x86,ui->ComboBox1->currentText().toInt());//19-03-2020

}

void MainWindow::btn_GiveNumberClick()
{
    SendShortCommand(0x70,ui->ComboBox1->currentText().toInt());//01-04-2020
}

void MainWindow::btnGiveVersionClick()
{
    SendShortCommand(0x34,ui->ComboBox1->currentText().toInt());//запрос строки (версия прошивки)
}

void MainWindow::btnGiveWhoIsAutorClick()
{
    SendShortCommand(50,ui->ComboBox1->currentText().toInt());//спросить, кто автор
}

void MainWindow::btn_WriteNumberClick(QObject *Sender)//сменить НОМЕР  01-04-2020
{
    QString ss; bool boo;uchar Da,Mo,Ye,Ho;
    try
    {
        NeedToSetUpNumber = false;//06-04-2020
        //qsrand (QDateTime::currentMSecsSinceEpoch());
        QRandomGenerator *rng = QRandomGenerator::global();
        //if (((QPushButton*)Sender)->objectName() == "0") LockerNumber = qrand()%0xFFFFFFFF; else LockerNumber = 0;
        if (((QPushButton*)Sender)->objectName() == "0") LockerNumber = rng->bounded(quint32(0xFFFFFFFF));
        else
            LockerNumber = 0;

    Da = uchar(((LockerNumber) >> 24)&0xFF);
    Mo = uchar(((LockerNumber) >> 16)&0xFF);
    Ye = uchar(((LockerNumber) >> 8)&0xFF);
    Ho = uchar(((LockerNumber) >> 00)&0xFF);
    }
    catch (...)
    {
        QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("Проверь формат номера (6 символов)!"));
        //throw;
        return;
    }


    if (!serial->isOpen()) return;
    while (NaPrieme)  {QCoreApplication::processEvents();}//ждём, так как уже что-то пришло
    boo = false;
    if (AsquisionTimer->isActive())  boo = true;
    if (boo)  { AsquisionTimer->start();}

    if (NaPeredache)  return;//значит, щаз более важная передача

       try
       {
       //ss = QString(0xAA)+QString(0x55)+QString(0x08)+QString(0x71)+QString(ui->ComboBox1->currentText().toInt())+
       //    QString(Da)+QString(Mo)+QString(Ye)+QString(Ho)+
       //    QString(0x08 ^ 0x71 ^ ui->ComboBox1->currentText().toInt() ^ Da ^ Mo ^ Ye ^ Ho);
       QByteArray frame;

       frame.append(char(0xAA));
       frame.append(char(0x55));
       frame.append(char(0x08));
       frame.append(char(0x71));

       frame.append(char(ui->ComboBox1->currentText().toInt()));

       frame.append(char(Da));
       frame.append(char(Mo));
       frame.append(char(Ye));
       frame.append(char(Ho));

       uchar chk = 0x08 ^ 0x71 ^ uchar(ui->ComboBox1->currentText().toInt()) ^ Da ^ Mo ^ Ye ^ Ho;
       frame.append(char(chk));


       serial->write(ss.toUtf8());

       }
       catch (...)
       {
       QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("98 Что-то с передачей данных"));
       return;
       }
    ss = ShowDataString(ss.toUtf8()); setWindowTitle(ss);
    if (boo)  AsquisionTimer->start();
}

void MainWindow::btn_GiveMaximumsClick()
{
//    {if (AdminProoved=False)AND(Sender<>nil) then
//       begin
//       ShowMessage('Только с правами админа! (1)');
//       exit;
//       end; }
    SendShortCommand(2,ui->ComboBox1->currentText().toInt());//запрос максимумов
}

void MainWindow::btnReadRGBsClick()
{
//    {if (AdminProoved=False)AND(Sender<>nil) then
//       begin
//       ShowMessage('Только с правами админа! (72)');
//       exit;
//       end;  }
    SendShortCommand(0x48,ui->ComboBox1->currentText().toInt());//запрос максимумов
}

void MainWindow::btnGiveTimeWithoutAquisionClick()
{
    CurrentAddres = 2;
    ReadWord(CurrentAddres);//запрос времени без опроса от компа
}

void MainWindow::btnGiveIDofCompClick()
{
    CurrentAddres = 3;
    ReadWord(CurrentAddres);//запрос ID
}

void MainWindow::btnSynchroniseDateTimeClick()//синхронизировать время
{
    QString ss,zz; bool boo; uchar Da,Mo,Ye,Ho,Mi,We; QDateTime DateTime;

//    {if (AdminProoved=False)AND(Sender<>nil) then
//       begin
//       ShowMessage('Только с правами админа! (8)');
//       exit;
//       end;  }
    ss = QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm:ss");
    if (ss.length()<19)
       {
       zz = ss.mid(0,11); ss.remove(0,11);
       ss = zz+"0"+ss;
       }
    Da = ss.mid(0,2).toInt();
    Mo = ss.mid(3,2).toInt();
    Ye = ss.mid(8,2).toInt();
    Ho = ss.mid(11,2).toInt();
    Mi = ss.mid(14,2).toInt();
    DateTime = QDateTime::currentDateTime(); We = DateTime.date().day();//день недели заполнили
    if (!serial->isOpen()) return;
    while (NaPrieme) {QCoreApplication::processEvents();}//ждём, так как уже что-то пришло
    boo = false;
    if (AsquisionTimer->isActive()) boo = true;
    if (boo) { AsquisionTimer->stop(); }

    if (NaPeredache) return;//значит, щаз более важная передача

       try
       {
       //ss = QString(0xAA)+QString(0x55)+QString(0x0A)+QString(0x19)+QString(ui->ComboBox1->currentText().toInt())+
       //    QString(Da)+QString(Mo)+QString(Ye)+QString(Ho)+QString(Mi)+QString(We)+
       //   QString(0x0A ^ 0x19 ^ ui->ComboBox1->currentText().toInt() ^ Da ^ Mo ^ Ye ^ Ho ^ Mi ^ We);
       QByteArray packet;

       packet.append(char(0xAA));
       packet.append(char(0x55));
       packet.append(char(0x08));
       packet.append(char(0x19));

       packet.append(char(ui->ComboBox1->currentText().toInt()));

       packet.append(char(Da));
       packet.append(char(Mo));
       packet.append(char(Ye));
       packet.append(char(Ho));
       packet.append(char(Mi));
       packet.append(char(We));

       serial->write(packet);
       }
       catch (...)
       {
        QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("67 Что-то с передачей данных"));
        return;
        //throw;
       }
    ss = ShowDataString(ss.toUtf8()); setWindowTitle(ss);
    if (boo) AsquisionTimer->start();

}

void MainWindow::btn_GiveTimesClick()
{
    SendShortCommand(0x08,ui->ComboBox1->currentText().toInt());//запрос времен
}

void MainWindow::btn_Give_Journal_TimesClick()
{
    SendShortCommand(0x17,ui->ComboBox1->currentText().toInt());//запрос журнала порогов
}

void MainWindow::btnGiveTheTimeWithoutAnswerClick()
{
    CurrentAddres = 5;
    ReadWord(CurrentAddres);//запрос времени без ответов от датчиков
}

void MainWindow::btnGiveSerNumClick()
{
    SendShortCommand(0x45,ui->ComboBox1->currentText().toInt());//запрос строки серийного номера
}

void MainWindow::btnGiveMailAddressClick()
{
    SendShortCommand(0x60,ui->ComboBox1->currentText().toInt());//запрос адреса админа из железки
}

void MainWindow::btnClearLocalMaxClick()
{
    T1_local_max = 0; T2_local_max = 0; Dust1_local_max = 0; Dust2_local_max = 0;
}

void MainWindow::btnGiveNumberOfComputerONClick()
{
    CurrentAddres = 16;
    ReadWord(CurrentAddres);
}

void MainWindow::btnGiveNumberOfComputerCRACKClick()
{
    CurrentAddres = 20;
    ReadWord(CurrentAddres);
}

void MainWindow::btnGiveNumberOfComputerCLOSEClick()
{
    CurrentAddres = 21;
    ReadWord(CurrentAddres);
}

bool MainWindow::MakeMessageForSMTP()//18-11-2019
{
    uchar o;QLabel *sh;bool boolT1,boolT2,boolD1,boolD2,boolCrack,boolWasCrack,boolWrongOpenClose,boolSomeBD, boolSomeDatOff;
        QString ss;

    Result = false;
    StringAlrm = "";
    StringReport = "";//23-11-2019
    boolSomeBD = false;
    boolSomeDatOff = false;//21-04-2020
    boolT1 = false;boolT2 = false;boolD1 = false; boolD2 = false;
    boolCrack = false;
    boolWrongOpenClose = false;
    boolWasCrack = Result;//тут итак фалсе, но так, чтобы компилер не ругался, что Resutl не используется
//    STRLST.Clear;//заготовка для балона

    if ((AutoLocker==true)&&(serial->isOpen()==true)) //22-04-2020
    {
       if (turnOnOffLed(ui->Shape1)) { ss ="Замок открыт";StringReport = StringReport+ss+EndOfLine();onShowMessageInTray(ss);} else//23-11-2019
       if (turnOnOffLed(ui->Shape2)) { ss ="Замок закрыт";StringReport = StringReport+ss+EndOfLine();onShowMessageInTray(ss);}// else//23-11-2019
                                         //begin ss:='Неопределенное состояние замка';StringReport:=StringReport+ss+#13+#10;end;

       Result = false;
       if (IcanToAnalyseColors==true)//23-04-2020
       {
//       {   if OldColor1<>(Shape1.Brush.Color=clLime) then
//             begin
//             StringAlrm:='';
//             Result:=True;
//             end;          }
       }
       OldColor1 = wgtClBg(ui->Shape1);
       return Result;
    }

    if (turnOnOffLed(ui->Sh_GAS_FLAG1))
       {
       boolCrack = true;//прям щас кряк
       ss = tr("Проникновение! Корпус открывали ")+ui->LE_NumberOfComputerCRACK->text()+tr(" раз(а)");
       StringAlrm = StringAlrm+ss+EndOfLine();
       STRLST.append(ss);//ui->plainTextEdit->appendPlainText(STRLST.join("\n"));
       }
    if (turnOnOffLed(ui->Sh_GAS_FLAG2))
       {
       boolWasCrack = true;//был кряк при отключенном питании
       ss = tr("Было проникновение ")+ui->E_DT11->text()+":"+ui->E_DT12->text()+":"+ui->E_DT13->text()+"-"+ui->E_DT14->text()+":"+ui->E_DT15->text();
       StringAlrm = StringAlrm+ss+EndOfLine();
       STRLST.append(ss);
       }
    if (turnOnOffLed(ui->Sh_GAS_FLAG3))
       {
       boolWrongOpenClose = true;//что-то не то с замком
       ss = tr("Сбой работы замка");
       StringAlrm = StringAlrm+ss+EndOfLine();//23-11-2019
       STRLST.append(ss);
        }
    if (turnOnOffLed(ui->Shape_Dust1))
       {
       boolSomeBD = true;//обрыв присутствует
       ss = tr("Обрыв датчика Т1");
       StringAlrm = StringAlrm+ss+EndOfLine();//25-11-2019
       STRLST.append(ss);
        }
    if (turnOnOffLed(ui->Shape_Dust2))
       {
       boolSomeBD = true;//обрыв присутствует
       ss = tr("Обрыв датчика Т2");
       StringAlrm = StringAlrm+ss+EndOfLine();//25-11-2019
       STRLST.append(ss);
        }
    if (turnOnOffLed(ui->Shape_Dust3))
       {
       boolSomeBD = true;//обрыв присутствует
       ss =tr("Обрыв датчика Пыль1");
       StringAlrm = StringAlrm+ss+EndOfLine();//25-11-2019
       STRLST.append(ss);
        }
    if (turnOnOffLed(ui->Shape_Dust4))
       {
       boolSomeBD = true;//обрыв присутствует
       ss = tr("Обрыв датчика Пыль2");
       StringAlrm = StringAlrm+ss+EndOfLine();//25-11-2019
       STRLST.append(ss);
        }
     if (turnOnOffLed(ui->Shape_Sleep1))
       {
       //{boolSomeDatOff:=True;}//датчик выключен
       ss = tr("Датчик Т1 отключен");
       //{StringAlrm:=StringAlrm+ss+#13+#10;}//21-04-2020
       StringReport = StringReport+ss+EndOfLine();
       STRLST.append(ss);
        }
    if (turnOnOffLed(ui->Shape_Sleep2))
       {
       //{boolSomeDatOff:=True;}//датчик выключен
       ss = tr("Датчик Т2 отключен");
       //{StringAlrm:=StringAlrm+ss+#13+#10;}//21-04-2020
       StringReport = StringReport+ss+EndOfLine();
       STRLST.append(ss);
       }
    if (turnOnOffLed(ui->Shape_Sleep3))
       {
       //{boolSomeDatOff:=True;}//датчик выключен
       ss = tr("Датчик Пыли1 отключен");
       //{StringAlrm:=StringAlrm+ss+#13+#10;}//21-04-2020
       StringReport = StringReport+ss+EndOfLine();
       STRLST.append(ss);
       }
    if (turnOnOffLed(ui->Shape_Sleep4))
       {
       //{boolSomeDatOff:=True;}//датчик выключен
       ss = tr("Датчик Пыли2 отключен");
       //{StringAlrm:=StringAlrm+ss+#13+#10;}//21-04-2020
       StringReport = StringReport+ss+EndOfLine();
       STRLST.append(ss);
       }
    if (turnOnOffLed(ui->Shape_Sleep5))
       {
       //звук выключен (просто для сведения...)
       ss = tr("Звук выключен");
       //{StringAlrm:=StringAlrm+ss+#13+#10;}//21-04-2020
       StringReport = StringReport+ss+EndOfLine();
       STRLST.append(ss);
       }
     if (turnOnOffLed(ui->Shape1)) { ss =tr("Замок открыт"); StringReport = StringReport+ss+EndOfLine();} //23-11-2019
     else if (turnOnOffLed(ui->Shape2)) { ss =tr("Замок закрыт"); StringReport = StringReport+ss+EndOfLine();} //23-11-2019
                                     else { ss = tr("Платы замка нет"); StringReport = StringReport+ss+EndOfLine();}

     for(o=4; o>=1; o--)
        {
        sh = findChild<QLabel *>("Sh_PORTB" + QString::number(o));
        if (sh==NULL) continue;
        if (turnOnOffLed(sh))
           {
           boolT1 = true;//есть какая-то авария...
           if (o==4) {ss = tr("Экстренное выключение ПК (Т1)"); StringAlrm = StringAlrm+ss+EndOfLine(); STRLST.append(ss);break;}
           if (o==3) {ss = tr("Требуется срочная остановка эксплуатации ПК (Т1)");StringAlrm = StringAlrm+ss+EndOfLine();STRLST.append(ss);break;}
           if (o==2) {ss = tr("Неблагоприятный режим эксплуатации ПК (Т1)");StringAlrm = StringAlrm+ss+EndOfLine();STRLST.append(ss);break;}
           if (o==1) {ss = tr("Необходимо сделать ТО компьютера (Т1)"); StringAlrm = StringAlrm+ss+EndOfLine();STRLST.append(ss);break;}
           }
        }
    if (!turnOnOffLed(ui->Shape_Sleep1))//21-04-2020
       {
       StringReport = StringReport+tr("Т1 = ")+QString::number(T1/100.)+EndOfLine();
       }
    for(o=8; o>=5; o--)
        {
        sh = findChild<QLabel *>("Sh_PORTB" + QString::number(o));
        if (sh==NULL) continue;
        if (turnOnOffLed(sh))
           {
           boolT2 = true;//есть какая-то авария...
           if (o==8) {ss =tr("Экстренное выключение ПК (Т2)"); StringAlrm = StringAlrm+ss+EndOfLine();STRLST.append(ss);break;}
           if (o==7) {ss =tr("Требуется срочная остановка эксплуатации ПК (Т2)"); StringAlrm = StringAlrm+ss+EndOfLine();STRLST.append(ss);break;}
           if (o==6) {ss =tr("Неблагоприятный режим эксплуатации ПК (Т2)"); StringAlrm = StringAlrm+ss+EndOfLine();STRLST.append(ss);break;}
           if (o==5) {ss =tr("Необходимо сделать ТО компьютера (Т2)"); StringAlrm = StringAlrm+ss+EndOfLine();STRLST.append(ss);break;}
           }
        }
    if (!turnOnOffLed(ui->Shape_Sleep2))//21-04-2020
       {
       StringReport = StringReport+tr("Т2 = ")+QString::number(T2/10.)+EndOfLine();
       }
    for(o=4; o>=1; o--)
        {
        sh = findChild<QLabel *>("Sh_PORTC" + QString::number(o));
        if (sh==NULL) continue;
        if (turnOnOffLed(sh))
           {
           boolD1 = true;//есть какая-то авария...
           if (o==4) {ss = tr("Экстренное выключение ПК (Пыль1)");StringAlrm = StringAlrm+ss+EndOfLine();STRLST.append(ss);break;}
           if (o==3) {ss = tr("Требуется срочная остановка эксплуатации ПК (Пыль1)");StringAlrm = StringAlrm+ss+EndOfLine();STRLST.append(ss);break;}
           if (o==2) {ss = tr("Неблагоприятный режим эксплуатации ПК (Пыль1)");StringAlrm = StringAlrm+ss+EndOfLine();STRLST.append(ss);break;}
           if (o==1) {ss = tr("Необходимо сделать ТО компьютера (Пыль1)");StringAlrm = StringAlrm+ss+EndOfLine();STRLST.append(ss);break;}
            }
        }
    if (!turnOnOffLed(ui->Shape_Sleep3))//21-04-2020
       {
       StringReport = StringReport+tr("Пыль1 = ")+QString::number(Dust1/10.)+EndOfLine();
       }
    for(o=8; o>=5; o--)
        {
        sh = findChild<QLabel *>("Sh_PORTC" + QString::number(o));
        if (sh==NULL) continue;
        if (turnOnOffLed(sh))
           {
           boolD2 = true;//есть какая-то авария...
           if (o==8) { ss = tr("Экстренное выключение ПК (Пыль2)");StringAlrm = StringAlrm+ss+EndOfLine();STRLST.append(ss);break;}
           if (o==7) { ss = tr("Требуется срочная остановка эксплуатации ПК (Пыль2)");StringAlrm = StringAlrm+ss+EndOfLine();STRLST.append(ss);break;}
           if (o==6) { ss = tr("Неблагоприятный режим эксплуатации блока питания (Пыль2)");StringAlrm = StringAlrm+ss+EndOfLine();STRLST.append(ss);break;}
           if (o==5) { ss = tr("Необходимо сделать ТО блока питания (Пыль2)");StringAlrm = StringAlrm+ss+EndOfLine();STRLST.append(ss);break;}
           }
        }
    if (!turnOnOffLed(ui->Shape_Sleep4))//21-04-2020
       {
       StringReport = StringReport+tr("Пыль2 = ")+QString::number(Dust2/10.)+EndOfLine();
       }
    Result = boolT1 || boolT2 || boolD1 || boolD2 || boolCrack || boolWasCrack || boolWrongOpenClose || boolSomeBD || boolSomeDatOff;//собрали воедино
    ui->RichEdit1->clear();
    ui->RichEdit1->appendPlainText("**************"+EndOfLine()+StringAlrm);
    ui->RichEdit1->appendPlainText("~~~~~~~~~~~~~~"+EndOfLine()+StringAlrm);
    return Result;
}

void MainWindow::Button16Click()
{
    int u;
    u = ui->LabeledEdit21->text().toInt();
    if (u<200) u = 200;
    if (u>2000) u = 2000;
    AsquisionTimer->setInterval(u);
}

void MainWindow::Dollar1Click(QObject *Sender)
{
    QLineEdit *tin;
    tin = new QLineEdit();
      if (((QPushButton*)Sender)->objectName()=="Dollar1") { tin = ui->PutCommand1;}
      if (((QPushButton*)Sender)->objectName()=="Dollar2") { tin = ui->PutCommand2;}
      if (((QPushButton*)Sender)->objectName()=="Dollar3") { tin = ui->PutCommand3;}
      tin->setText(tin->text()+" 0x"); tin->setFocus();
      tin->setCursorPosition(tin->text().length());//это такая хитрость, чтобы при setfocus не было
      //выделения текста, иначе нуна лишний раз тыкнуться в поле ввода
}

void MainWindow::GoButton1Click(QObject *Sender)
{
    QString ss,ssv,tt;
        int o;
        QLineEdit *te;
        bool TextMode;//22-01-2013
        if (!serial->isOpen()) return;
    te = new QLineEdit();       TextMode = false;
    if (((QPushButton*)Sender)->objectName()=="GoButton1") { te = ui->PutCommand1;if (ui->cbT1Enabled->isChecked())  TextMode = true;}
    if (((QPushButton*)Sender)->objectName()=="GoButton2") { te = ui->PutCommand2;if (ui->cbT2Enabled->isChecked())  TextMode = true;}
    if (((QPushButton*)Sender)->objectName()=="GoButton3") { te = ui->PutCommand3;if (ui->cbT3Enabled->isChecked())  TextMode = true;}
    ss = te->text().trimmed();
    try
    {
    tt = "";
    if (TextMode==false)
    while (ss!="")
          {
          o = ss.indexOf(" ");/*находим пробел и его позицию*/      if (o==-1) o = ss.length()+1;
        //o endPos - startPos первый символ до пробела
          ssv = ss.section(' ', 0,0);     tt = tt+char(ssv.toInt(0, 16));
          //ssv = Copy(ss,1,o-1);/*не знаю чё*/
          ss.remove(0, o); ss = ss.trimmed();
          }
    if (TextMode==true)
       {
       while (ss!="")
           {
           o = 1;
           if (ss[o]!='{') { tt = tt+ss[o]; ss.remove(0, 1); continue;}
           if (ss[o]=='{')
              {//{26} - формат для посылки числа - в фигурных скобках
              ssv = ss.section('}', 0,0); //взяли число
              tt = tt+char(ssv.toInt(0, 16));
              ss.remove(0, ss.indexOf("}"));
              }
           }
       }
       ManualCommandSend(tt);
    }
    catch(...)
    {
    ShowMessageInCaption("Wrong format of manual command");
    }
}

void MainWindow::ManualCommandSend(QString ss)
{
     //отличие от SendAny - здесь не подставляется синхра
    if (!serial->isOpen()) return;
       NaPeredache = true;
       //WriteBottomPanel(ss);
       try
       {
       serial->write(ss.toUtf8());
       }
       catch(...)
       {
       serial->reset();//???
       }
       NaPeredache = false;
}

void MainWindow::ShowMessageInCaption(QString ss)
{
     if (SuperAdminProoved==true)
        {
        setWindowTitle(ss);
     }
}

void MainWindow::CalcCS1Click(QObject *Sender)
{
    int o,oo,u;
        QString ss,ssv;
        QLineEdit *tin,*tout;
      tin = new QLineEdit(); tout = new QLineEdit();
      if (((QPushButton*)Sender)->objectName()=="CalcCS1") { tin = ui->PutCommand1; tout = ui->CSString1;}
      if (((QPushButton*)Sender)->objectName()=="CalcCS2") { tin = ui->PutCommand2; tout = ui->CSString2;}
      if (((QPushButton*)Sender)->objectName()=="CalcCS3") { tin = ui->PutCommand3; tout = ui->CSString3;}
      o = tin->cursorPosition(); oo = tin->selectedText().length();
      //ss = Copy(tin.Text,o+1,oo);//не знаю как это работает
      ss = tin->selectedText();
      ss = ss.trimmed();//03-09-2013

    try
    {
    if (ui->cbCRC16->isChecked())
       {//здесь модбасовское вычисление ЦРЦ
       oo = 0xFFFF;
       while (ss!="")
          {
          o = ss.indexOf(" ");
          if (o==-1)  o = ss.length()+1;
          ssv = ss.section(' ', 0,0);//не знаю может так ssv = Copy(ss,1,o-1);
          oo = oo ^ ssv.toInt(0,16);//не знаю как в хексе?
          ss.remove(0, o);
          ss = ss.trimmed();
          for (u=0; u<=7; u++) {if ((oo & 1)==1)  oo = (oo >> 1) ^ 0xA001;
                                            else oo =(oo >> 1);}
          }
       tout->setText("0x"+QString::number((ushort(oo))&0xFF, 16).toUpper()+" 0x"+QString::number((ushort(oo)>>8)&0xFF, 16).toUpper());
       }
       else
       {
       oo = 0;
       while (ss!="")
          {
          o = ss.indexOf(" ");
          if (o==-1)  o = ss.length()+1;
          ssv = ss.section(' ', 0,0);//не знаю может так ssv = Copy(ss,1,o-1);
          oo = oo ^ ssv.toInt(0,16);//не знаю как в хексе?
          ss.remove(0, o);
          ss = ss.trimmed();
          }
       tout->setText("0x"+QString::number(oo, 16).toUpper());
       }

    tin->setFocus();
    //tin->selectedText();
    tin->setCursorPosition(tin->text().length());
    tin->setText(tin->text()+" "+tout->text());
    tin->setCursorPosition(tin->text().length());//это такая хитрость, чтобы при setfocus не было
    //выделения текста, иначе нуна лишний раз тыкнуться в поле ввода
    }
    catch(...)
    {
    tout->setText("Error");
      }
}

void MainWindow::ClearButtonClick()
{
    ui->MyTerminalRE->clear();ui->MemoDEC->clear();ui->MemoSTR->clear();
}

void MainWindow::rabu1Click()
{
    QRect R;
    R = ui->MyTerminalRE->geometry();
    R.setWidth(413);
    R.setX(8);
    ui->MyTerminalRE->setGeometry(R);

    R = ui->LaHEX->geometry();
    R.setX(8);
    ui->LaHEX->setGeometry(R);

    R = ui->MemoDEC->geometry();
    R.setWidth(200);
    R.setX(8+413+3);
    ui->MemoDEC->setGeometry(R);

    R = ui->LaDEC->geometry();
    R.setX(ui->MemoDEC->geometry().x());
    ui->LaDEC->setGeometry(R);

    R = ui->MemoSTR->geometry();
    R.setWidth(200);
    R.setX(8+413+3+200+3);
    ui->MemoSTR->setGeometry(R);

    R = ui->LaSTR->geometry();
    R.setX(ui->MemoSTR->geometry().x());
    ui->LaSTR->setGeometry(R);
}

void MainWindow::rabu2Click()
{
    QRect R;
    R = ui->MyTerminalRE->geometry();
    R.setWidth(200);
    R.setX(8);
    ui->MyTerminalRE->setGeometry(R);

    R = ui->LaHEX->geometry();
    R.setX(8);
    ui->LaHEX->setGeometry(R);

    R = ui->MemoDEC->geometry();
    R.setWidth(413);
    R.setX(8+200+3);
    ui->MemoDEC->setGeometry(R);

    R = ui->LaDEC->geometry();
    R.setX(ui->MemoDEC->geometry().x());
    ui->LaDEC->setGeometry(R);

    R = ui->MemoSTR->geometry();
    R.setWidth(200);
    R.setX(8+413+3+200+3);
    ui->MemoSTR->setGeometry(R);

    R = ui->LaSTR->geometry();
    R.setX(ui->MemoSTR->geometry().x());
    ui->LaSTR->setGeometry(R);
}

void MainWindow::rabu3Click()
{
    QRect R;
    R = ui->MyTerminalRE->geometry();
    R.setWidth(200);
    R.setX(8);
    ui->MyTerminalRE->setGeometry(R);

    R = ui->LaHEX->geometry();
    R.setX(8);
    ui->LaHEX->setGeometry(R);

    R = ui->MemoDEC->geometry();
    R.setWidth(200);
    R.setX(8+200+3);
    ui->MemoDEC->setGeometry(R);

    R = ui->LaDEC->geometry();
    R.setX(ui->MemoDEC->geometry().x());
    ui->LaDEC->setGeometry(R);

    R = ui->MemoSTR->geometry();
    R.setWidth(413);
    R.setX(8+200+3+200+3);
    ui->MemoSTR->setGeometry(R);

    R = ui->LaSTR->geometry();
    R.setX(ui->MemoSTR->geometry().x());
    ui->LaSTR->setGeometry(R);
}

void MainWindow::btnPassAgreeClick()
{
    //Применить пароль како-то
    btnPassAgreeTag = 20; ui->Panel5->setVisible(false);
}

void MainWindow::btnPassCanselClick()
{
    ui->Panel5->setVisible(false);
}

void MainWindow::btnChangeNarabotkaTimeClick()
{
    SendShortCommand(0x47,ui->ComboBox1->currentText().toInt());
}

void MainWindow::btn_LoadMaximumsFromFileClick()
{
    try
    {
    if(QFileInfo("Maximums.ini").exists())/*проверяем если файл существует*/
    {
        QSettings settings ("Maximums.ini",QSettings::IniFormat);
        QStringList sections = settings.childGroups();
        if ( sections.contains("Maximums", Qt::CaseInsensitive) ) /*если секция найдена читаем настройки порта*/
        {
          settings.beginGroup("Maximums");
          ui->LE_T1_Porog1->setText(settings.value("LE_T1_Porog1").toString());
          ui->LE_T1_Porog2->setText(settings.value("LE_T1_Porog2").toString());
          ui->LE_T1_Porog3->setText(settings.value("LE_T1_Porog3").toString());
          ui->LE_T1_Porog4->setText(settings.value("LE_T1_Porog4").toString());

          ui->LE_T2_Porog1->setText(settings.value("LE_T2_Porog1").toString());
          ui->LE_T2_Porog2->setText(settings.value("LE_T2_Porog2").toString());
          ui->LE_T2_Porog3->setText(settings.value("LE_T2_Porog3").toString());
          ui->LE_T2_Porog4->setText(settings.value("LE_T2_Porog4").toString());

          ui->LE_Dust1_Porog1->setText(settings.value("LE_Dust1_Porog1").toString());
          ui->LE_Dust1_Porog2->setText(settings.value("LE_Dust1_Porog2").toString());
          ui->LE_Dust1_Porog3->setText(settings.value("LE_Dust1_Porog3").toString());
          ui->LE_Dust1_Porog4->setText(settings.value("LE_Dust1_Porog4").toString());

          ui->LE_Dust2_Porog1->setText(settings.value("LE_Dust2_Porog1").toString());
          ui->LE_Dust2_Porog2->setText(settings.value("LE_Dust2_Porog2").toString());
          ui->LE_Dust2_Porog3->setText(settings.value("LE_Dust2_Porog3").toString());
          ui->LE_Dust2_Porog4->setText(settings.value("LE_Dust2_Porog4").toString());
          settings.endGroup();

        }
    }
    }
    catch(...)
    {
    QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("84 Maximums.ini не прочтён"));
    }
}

void MainWindow::btn_SaveMaximumsToFileClick()
{
    try
    {
    QSettings settings("Maximums.ini",QSettings::IniFormat);//сохранить в MicroLocker.ini
    settings.beginGroup("Maximums");
    settings.setValue("LE_T1_Porog1",ui->LE_T1_Porog1->text());
    settings.setValue("LE_T1_Porog2",ui->LE_T1_Porog2->text());
    settings.setValue("LE_T1_Porog3",ui->LE_T1_Porog3->text());
    settings.setValue("LE_T1_Porog4",ui->LE_T1_Porog4->text());

    settings.setValue("LE_T2_Porog1",ui->LE_T2_Porog1->text());
    settings.setValue("LE_T2_Porog2",ui->LE_T2_Porog2->text());
    settings.setValue("LE_T2_Porog3",ui->LE_T2_Porog3->text());
    settings.setValue("LE_T2_Porog4",ui->LE_T2_Porog4->text());

    settings.setValue("LE_Dust1_Porog1",ui->LE_Dust1_Porog1->text());
    settings.setValue("LE_Dust1_Porog2",ui->LE_Dust1_Porog2->text());
    settings.setValue("LE_Dust1_Porog3",ui->LE_Dust1_Porog3->text());
    settings.setValue("LE_Dust1_Porog4",ui->LE_Dust1_Porog4->text());

    settings.setValue("LE_Dust2_Porog1",ui->LE_Dust2_Porog1->text());
    settings.setValue("LE_Dust2_Porog2",ui->LE_Dust2_Porog2->text());
    settings.setValue("LE_Dust2_Porog3",ui->LE_Dust2_Porog3->text());
    settings.setValue("LE_Dust2_Porog4",ui->LE_Dust2_Porog4->text());
    settings.endGroup();
    }
    catch(...)
    {
    QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("74 Не удалось сохранить Maximums.ini возможно стоит защита на запись"));
    }
}

void MainWindow::Button31Click()
{
    SendShortCommand(0x50,ui->ComboBox1->currentText().toInt());
}

void MainWindow::Button30Click()
{
    SendShortCommand(0x51,ui->ComboBox1->currentText().toInt());
}

void MainWindow::btnTurnOnOffAllSensorsClick()
{
    SendShortCommand(0x52,ui->ComboBox1->currentText().toInt());
}

void MainWindow::doRebootClick(bool Sender)
{

    //QHostInfo info = QHostInfo::fromName(QHostInfo::localHostName());
    if (Sender!=0)
    {
        int t =  QMessageBox::question(this, tr("Внимание!"),tr("Подтверди перезагрузку ПК ")+QHostInfo::localHostName());
        if (t==QMessageBox::No) return;
    }
    #ifdef Q_OS_WIN32
        //QProcess::startDetached(tr("shutdown -s -f -c \"Запланированная остановка\" -t 10 -m ")+QHostInfo::localHostName());
        QProcess::startDetached("shutdown -r -f -t 00");
    #endif

    #ifdef Q_OS_LINUX
        QDBusInterface logind{"org.freedesktop.login1", "/org/freedesktop/login1", "org.freedesktop.login1.Manager", QDBusConnection::systemBus()};
        const auto message = logind.callWithArgumentList(QDBus::Block, "CanReboot", {});
        QDBusPendingReply< QString > CanReboot = message;
        Q_ASSERT(CanReboot.isFinished());
        if (CanReboot.isError()) {
            const auto error = CanReboot.error();
            qWarning().noquote()
                    << QDBusInterface::tr("Asynchronous call finished with error: %1 (%2)")
                       .arg(error.name(), error.message());
            return;
        }
        if (CanReboot.value() == "yes") {
            QDBusPendingReply<> Reboot = logind.callWithArgumentList(QDBus::Block, "Reboot", {true, });
            Q_ASSERT(Reboot.isFinished());
            if (Reboot.isError()) {
                const auto error = Reboot.error();
                qWarning().noquote()
                        << QDBusInterface::tr("Asynchronous call finished with error: %1 (%2)")
                           .arg(error.name(), error.message());
                return;
            }
        } else {
            qCritical().noquote()
                    << QCoreApplication::translate("Reboot", "Can't Reboot: CanReboot() result is %1")
                       .arg(CanReboot.value());
            return;
        }
    #endif

}

void MainWindow::btn_GiveStatusenClick()
{
//    {if (AdminProoved=False)AND(Sender<>nil) then
//       begin
//       ShowMessage('Только с правами админа! (45)');
//       exit;
//       end; }
    if (AutoLocker)  return;//19-03-2020
    SendShortCommand(01,ui->ComboBox1->currentText().toInt());//запрос всех статусов
}

void MainWindow::btnLoadRGBsClick()
{
    QStringList *SLM;  QString fn; QFileDialog *OpenDialog1;
    OpenDialog1 = new QFileDialog();
    SLM = new QStringList();
    try
    {
    OpenDialog1->setDirectory(MyPath+ tr("/_RGB"));
    if (OpenDialog1->exec())  { fn = OpenDialog1->selectedFiles().join("\n"); SLM->append(fn.split("\n"));}
    if (SLM->length()<2)   {delete SLM; return;}


         Te_internal_rgb = uint(QString(SLM->at(0).mid(1,SLM->at(0).length()-1)).toLongLong());
         Te_spider_1_rgb = uint(QString(SLM->at(1).mid(1,SLM->at(1).length()-1)).toLongLong());
         Dust_1_rgb = uint(QString(SLM->at(2).mid(1,SLM->at(2).length()-1)).toLongLong());
         Dust_2_rgb = uint(QString(SLM->at(3).mid(1,SLM->at(3).length()-1)).toLongLong());

      ShowRGBs();
    }
    catch(...)
    {
    ShowVessageInStatusBarNow(tr("Сбой загрузки свойств из файла: ")+fn);
    }
    if (SLM!=NULL)
       {
       delete SLM;
        ShowVessageInStatusBarNow(tr("Список свойств загружен из файла: ")+fn);
    }
}

void MainWindow::btnWriteRGBsClick()
{
    QString ss,tt; bool boo; uchar o,xo,le;

//    {if (AdminProoved=False)AND(Sender<>nil) then
//       begin
//       ShowMessage('Только с правами админа! (73)');
//       exit;
//       end; }
    if (!serial->isOpen()) return;
    while (NaPrieme)  {QCoreApplication::processEvents();}//ждём, так как уже что-то пришло
    boo = false;
    if (AsquisionTimer->isActive()) boo = true;
    if (boo) { AsquisionTimer->stop();}

    if (NaPeredache) return;//значит, щаз более важная передача

       try
       {
       le = 4*4+1+1+1+1; //длину руками посчитали!!!!
       //ss = QString(0xAA)+QString(0x55)+QString(le)+

       //  QString(0x49)+QString(uchar(ui->ComboBox1->currentText().toInt()))+

       //  QString((Te_internal_rgb >> 24)&0xFF)+ QString((Te_internal_rgb >> 16)&0xFF)+ QString((Te_internal_rgb >> 8)&0xFF)+ QString((Te_internal_rgb >> 0)&0xFF)+
       //  QString((Te_spider_1_rgb >> 24)&0xFF)+ QString((Te_spider_1_rgb >> 16)&0xFF)+ QString((Te_spider_1_rgb >> 8)&0xFF)+ QString((Te_spider_1_rgb >> 0)&0xFF)+

       //QString((Dust_1_rgb >> 24)&0xFF)+      QString((Dust_1_rgb >> 16)&0xFF)+      QString((Dust_1_rgb >> 8)&0xFF)+      QString((Dust_1_rgb >> 0)&0xFF)+
       //QString((Dust_2_rgb >> 24)&0xFF)+      QString((Dust_2_rgb >> 16)&0xFF)+      QString((Dust_2_rgb >> 8)&0xFF)+      QString((Dust_2_rgb >> 0)&0xFF);


       //    xo =(le ^ 0x49 ^ uchar(ui->ComboBox1->currentText().toInt()));
       //    for (o=6; o<=(6+le-4); o++){
       //        xo = xo ^ uchar(ss.toLocal8Bit().data()[o]);}
       //   ss = ss+QString(xo);
       //tt = ShowDataString(ss.toUtf8()); setWindowTitle(tt);       //Edit5.Text:=tt;
       //serial->write(ss.toUtf8());
       QByteArray frame;
       frame.reserve(2 + 1 +1 + 1 + 4*4 +1);

       frame.append(char(0xAA));
       frame.append(char(0x55));
       frame.append(char(le));
       frame.append(char(0x49));
       frame.append(char(uchar(ui->ComboBox1->currentText().toInt())));

       auto appendRgb = [&frame](quint32 rgb){
           frame.append(char((rgb >> 24) & 0xFF));
           frame.append(char((rgb >> 16) & 0xFF));
           frame.append(char((rgb >> 8) & 0xFF));
           frame.append(char((rgb >> 0) & 0xFF));
       };
       appendRgb(Te_internal_rgb);
       appendRgb(Te_spider_1_rgb);
       appendRgb(Dust_1_rgb);
       appendRgb(Dust_2_rgb);

       uchar xo = le ^ 0x49 ^ uchar(ui->ComboBox1->currentText().toInt());
       for (int o = 6; o <= (6 + le - 4); ++o){
           xo ^= uchar(frame[o]);
       }
       frame.append(char(xo));
       QString tt = ShowDataString(frame.toHex(' ').toUpper());
       setWindowTitle(tt);
       serial->write(frame);
       }
       catch(...)
       {
        QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("77 Что-то с передачей данных"));
        return;
       }
    if (boo) AsquisionTimer->start();
}

void MainWindow::btnSaveRGBsClick()
{
    QStringList *TSG; QString ss;

    TSG = new QStringList();

    TSG->append(QString::number(Te_internal_rgb)+";" );
    TSG->append( QString::number(Te_spider_1_rgb)+";" );

    TSG->append( QString::number(Dust_1_rgb)+";" );
    TSG->append( QString::number(Dust_2_rgb)+";" );

    ss = MakeFileNameFromDateTime();
    ss = "RGB_"+ss+".csv";

    QFile file(MyPath+"/_RGB/"+ss);
    if(!file.exists()) QDir().mkpath(MyPath+"/_RGB/");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream stream( &file );
        for (int i = 0; i < TSG->size(); ++i)
          stream << TSG->at(i) << '\n';
        file.close();
       ShowVessageInStatusBarNow("Список текущих свойств сохранен в файл: "+ss);
    }else ShowVessageInStatusBarNow("Список не сохранён: ");

    //TSG.SaveToFile(MyPath+"\\_RGB\\"+ss);

    delete TSG;
}

void MainWindow::btn_OpenClick()
{
    QString ss;

    SendShortCommand(0xB8,0);
    ss = tr("Пользователь открыл замок: ") + QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm:ss");//23-11-2019  13-10-2020
    if ((UserProoved==true)&&(AdminProoved==false)){//под юзером замыслили открыть комп
//    SendMail(edtSMTP_ServerName.Text+':'+edtSMTP_ServerPort.Text,//порт цепляем через двоеточие 25-01-2019
//             'NITRINO_MICRO->Report SN: '+LE_SerNum.Text,
//             edtMailTo.Text,
//             {edtMailToCopy.Text}'',
//             edtMailFrom.Text,
//             {edtMeesageGut.Text}ss,
//             edtMessage.Text,
//             edtSMTPLogin.Text,
//             edtSMTPPasswort.Text,0,0,0,0,0);
if(prepSend()) return;
        smtp->sendMail(ui->edtSMTP_ServerName->text()+":"+ui->edtSMTP_ServerPort->text(),//порт цепляем через двоеточие 25-01-2019
                       "NITRINO_MICRO->Report SN: "+ui->LE_SerNum->text(), //'тема письма',
                       ui->edtMailTo->text() ,  //'имя получателя<[email protected]>'
                       ui->edtMailFrom->text(), //'имя отправителя<[email protected]>'
                       ss.toHtmlEscaped(),//'тело письма'
                       ui->edtSMTPLogin->text(),//'логин'
                       ui->edtSMTPPasswort->text(),//'пароль'
                       uiatt,//загрузка файлов
                       ui->SSL->isChecked(),//ssl
                       ui->auth->isChecked());//auth
    }
}

void MainWindow::btn_CloseClick()
{
    QString ss;

    SendShortCommand(0xA7,0);
    ss = "Пользователь закрыл замок: " + QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm:ss");//13-10-2020
    if ((UserProoved==true)&&(AdminProoved==false)){//под юзером замыслили открыть комп
//    SendMail(edtSMTP_ServerName.Text+':'+edtSMTP_ServerPort.Text,//порт цепляем через двоеточие 25-01-2019
//             'NITRINO_MICRO->Report SN: '+LE_SerNum.Text,
//             edtMailTo.Text,
//             {edtMailToCopy.Text}'',
//             edtMailFrom.Text,
//             {edtMeesageGut.Text}ss,
//             edtMessage.Text,
//             edtSMTPLogin.Text,
//             edtSMTPPasswort.Text,0,0,0,0,0);
        if(prepSend()) return;
        smtp->sendMail(ui->edtSMTP_ServerName->text()+":"+ui->edtSMTP_ServerPort->text(),//порт цепляем через двоеточие 25-01-2019
                       "NITRINO_MICRO->Report SN: "+ui->LE_SerNum->text(), //'тема письма',
                       ui->edtMailTo->text() ,  //'имя получателя<[email protected]>'
                       ui->edtMailFrom->text(), //'имя отправителя<[email protected]>'
                       ss.toHtmlEscaped(),//'тело письма'
                       ui->edtSMTPLogin->text(),//'логин'
                       ui->edtSMTPPasswort->text(),//'пароль'
                       uiatt,//загрузка файлов
                       ui->SSL->isChecked(),//ssl
                       ui->auth->isChecked());//auth
    }
}

void MainWindow::btnWriteAdminPassClick()
{
//    {if (AdminProoved=False)AND(Sender<>nil) then
//       begin
//       ShowMessage('Только с правами админа! (31)');
//       exit;
//       end;}
    WriteWord(3,ui->LE_ID_Comp->text().toInt());
}

void MainWindow::btnWriteSerNumClick()
{
    QString ss; bool boo; uchar Da,Mo,Ye,Ho,Mi,Vi;
        //сменить дату последнего обслуживания
//    {if (AdminProoved=False)AND(Sender<>nil) then
//       begin
//       ShowMessage('Только с правами админа! (71)');
//       exit;
//       end;  }
    try
    {
    ss = ui->LE_SerNum->text();
    Da = uchar(ss.toLocal8Bit().data()[1]);
    Mo = uchar(ss.toLocal8Bit().data()[2]);
    Ye = uchar(ss.toLocal8Bit().data()[3]);
    Ho = uchar(ss.toLocal8Bit().data()[4]);
    Mi = uchar(ss.toLocal8Bit().data()[5]);
    Vi = uchar(ss.toLocal8Bit().data()[6]);
    }
    catch(...)//Except
    {
    QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("Проверь формат номера (6 символов)!"));
    return;
    }

    if (!serial->isOpen()) return;
    while(NaPrieme){QCoreApplication::processEvents();}//ждём, так как уже что-то пришло
    boo = false;
    if (AsquisionTimer->isActive())  boo = true;
    if (boo) { AsquisionTimer->stop();}

    if (NaPeredache) return;//значит, щаз более важная передача

       try
       {
       //ss = QString(0xAA)+QString(0x55)+QString(0x0A)+QString(0x46)+QString(ui->ComboBox1->currentText().toInt())+
       //    QString(Da)+QString(Mo)+QString(Ye)+QString(Ho)+QString(Mi)+QString(Vi)+
       //    QString(0x0A ^ 0x46 ^ ui->ComboBox1->currentText().toInt() ^ Da ^ Mo ^ Ye ^ Ho ^ Mi ^ Vi);
       //serial->write(ss.toUtf8());
       QByteArray frame;

       uchar dev = uchar(ui->ComboBox1->currentText().toInt());

       frame.append(char(0xAA));
       frame.append(char(0x55));
       frame.append(char(0x0A));
       frame.append(char(0x46));

       frame.append(char(Da));
       frame.append(char(Mo));
       frame.append(char(Ye));
       frame.append(char(Ho));
       frame.append(char(Mi));
       frame.append(char(Vi));

       uchar chk =
               0x0A
             ^ 0x46
             ^ dev
             ^ Da
             ^ Mo
             ^ Ye
             ^ Ho
             ^ Mi
             ^ Vi;
       frame.append(char(chk));
       serial->write(frame);
       }
       catch(...)
       {
        QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("11 Что-то с передачей данных"));
        return;
       }
       ss = ShowDataString(ss.toUtf8()); setWindowTitle(ss);

       if (boo) AsquisionTimer->start();
}

void MainWindow::btnWriteMailAddressClick()
{
    QString ss,tt;bool boo; uchar le,xo,o;
        //сменить дату последнего обслуживания
//    {if (AdminProoved=False)AND(Sender<>nil) then
//       begin
//       ShowMessage('Только с правами админа! (77)');
//       exit;
//       end;  }

       ss = ui->LE_MailAddress->text();
    if (ss.length()>32) ss.chop(32);//обрезали длинную строку
    if ((ss.indexOf("@")==-1)||(ss.indexOf(".")==-1)||(ss.indexOf("@")==0))//нет чебурахи, или точки, или чебураха первая...
       {
       QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("Проверь формат строки!"));
       return;
       }
    le = ss.length();
    if (le<32)//дополняем
       {
       for (o=1; o<=(32-le); o++) ss = ss+'\0';
       }

    if (!serial->isOpen()) return;
    while(NaPrieme){QCoreApplication::processEvents();}//ждём, так как уже что-то пришло
    boo = false;
    if (AsquisionTimer->isActive()) boo = true;
    if (boo) { AsquisionTimer->stop();}

    if (NaPeredache) return;//значит, щаз более важная передача

       try
       {
       //le = 32+1+1+1+1; //длину руками посчитали!!!!
       //ss = QString(0xAA)+QString(0x55)+QString(le)+QString(0x61)+QString(ui->ComboBox1->currentText().toInt())+ss;

           //xo = (le ^ 0x61 ^ ui->ComboBox1->currentText().toInt());
           //for (o=6; o<=(6+le-4); o++)
           //    xo = xo ^ uchar(ss.toLocal8Bit().data()[o]);
           //ss = ss+QString(xo);
       //tt = ShowDataString(ss.toUtf8()); setWindowTitle(tt);

       //serial->write(ss.toUtf8());
       uchar leByte = uchar(32+1+1+1+1);

       QByteArray addrBytes = ss.toLocal8Bit();
       if (addrBytes.size() > 32)
           addrBytes.truncate(32);

       uchar dev = uchar(ui->ComboBox1->currentText().toInt());

       QByteArray frame;
       frame.reserve(2+1+1+1+32+1);

       frame.append(char(0xAA));
       frame.append(char(0x55));
       frame.append(char(leByte));
       frame.append(char(0x61));
       frame.append(char(dev));
       frame += addrBytes;

       uchar xo = leByte ^ 0x61 ^ dev;
       for (int i = 0; i < addrBytes.size(); ++i)
           xo ^= uchar(addrBytes.at(i));

       frame.append(char(xo));

       QString tt = ShowDataString(frame.toHex(' ').toUpper());
       setWindowTitle(tt);

       serial->write(frame);


       }
       catch(...)
       {
        QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("13 Что-то с передачей данных"));
        return;
       }
       ss = ShowDataString(ss.toUtf8()); setWindowTitle(ss);

       if (boo) AsquisionTimer->start();
}

void MainWindow::btnGIVE_ALL_PARAMETERSClick()
{
    //запустить всю очередь опроса - всех ваще параметров
    if (QuestForJournal==true) return; //если в опросе журнала, вышли
    ///if AutoLocker then exit;//19-03-2020
    GiveAllParameters = true;
    AllParameterConter = 0;
}

void MainWindow::btnWriteTimeWithoutAsquisionClick()
{
//    {if (AdminProoved=False)AND(Sender<>nil) then
//       begin
//       ShowMessage('Только с правами админа! (29)');
//       exit;
//       end;     }
    WriteWord(2,ui->LE_Time_Reset->text().toInt());
}

void MainWindow::Button35Click(bool Sender)
{
    //изменить время ожидания неответов
    if ((AdminProoved==false)&&(Sender!=false))
       {
       //ShowMessage('Только с правами админа! (36)');
       QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("Только с правами админа','ВНИМАНИЕ!"));
       return;
       }
    WriteWord(5,ui->LE_TimeNoAswer->text().toInt());
}

void MainWindow::btnTestBaloonClick()
{
    STRLST.append("N I T R I N O _ M I C R O");
    ShowBaloo(STRLST);
}

void MainWindow::btnClearWasCrackClick()
{
    SendShortCommand(0x67,ui->ComboBox1->currentText().toInt());//25-11-2019 сброс WasCrack
}

void MainWindow::Button1Click()
{
    STRLST.append("Необходимо сделать ТО компьютера (Т1)");
    ShowBaloo(STRLST);
}

void MainWindow::Button4Click()
{
    STRLST.append("Необходимо сделать ТО блока питания (Пыль1)");
    ShowBaloo(STRLST);
}

void MainWindow::Button5Click()
{
    STRLST.append("Необходимо сделать ТО блока питания персонального (Пыль1)");
    ShowBaloo(STRLST);
}

void MainWindow::btn_Naka4kaClick()
{
    SendShortCommand(0xC6,0);
}

void MainWindow::btn_FullWorkingClick()
{
AutoLocker = false;
serial->setBaudRate(QSerialPort::Baud57600);//20-03-2020
serial->reset();
SaveToIniFile(0);
       ui->Panel17->setVisible(true);
       ui->Panel16->setFocus();
       ui->BitBtn7->setVisible(true);
       ui->Panel13->setVisible(false);
}

void MainWindow::btn_AutoLockerClick()
{
AutoLocker = true;
serial->setBaudRate(QSerialPort::Baud9600);//20-03-2020
serial->reset();
SaveToIniFile(0);
   ui->Panel17->setVisible(false);
   ui->Panel16->setFocus();
}

void MainWindow::btn_WriteMaximumsClick()
{
//    {if (AdminProoved=False)AND(Sender<>nil) then
//       begin
//       ShowMessage('Только с правами админа! (25)');
//       exit;
//       end;  }
    if (ui->LE_T1_Porog1->text()!="") T1_max1 = ushort(QString::number(100*To4kenUbrati(ui->LE_T1_Porog1->text()).toFloat(), 'f', 0).toUShort());
    if (ui->LE_T1_Porog2->text()!="") T1_max2 = ushort(QString::number(100*To4kenUbrati(ui->LE_T1_Porog2->text()).toFloat(), 'f', 0).toUShort());
    if (ui->LE_T1_Porog3->text()!="") T1_max3 = ushort(QString::number(100*To4kenUbrati(ui->LE_T1_Porog3->text()).toFloat(), 'f', 0).toUShort());
    if (ui->LE_T1_Porog4->text()!="") T1_max4 = ushort(QString::number(100*To4kenUbrati(ui->LE_T1_Porog4->text()).toFloat(), 'f', 0).toUShort());

    if (ui->LE_T2_Porog1->text()!="") T2_max1 = ushort(QString::number(10*To4kenUbrati(ui->LE_T2_Porog1->text()).toFloat(), 'f', 0).toUShort());
    if (ui->LE_T2_Porog2->text()!="") T2_max2 = ushort(QString::number(10*To4kenUbrati(ui->LE_T2_Porog2->text()).toFloat(), 'f', 0).toUShort());
    if (ui->LE_T2_Porog3->text()!="") T2_max3 = ushort(QString::number(10*To4kenUbrati(ui->LE_T2_Porog3->text()).toFloat(), 'f', 0).toUShort());
    if (ui->LE_T2_Porog4->text()!="") T2_max4 = ushort(QString::number(10*To4kenUbrati(ui->LE_T2_Porog4->text()).toFloat(), 'f', 0).toUShort());

    if (ui->LE_Dust1_Porog1->text()!="") Dust1_max1 = ushort(QString::number(10*To4kenUbrati(ui->LE_Dust1_Porog1->text()).toFloat(), 'f', 0).toUShort());
    if (ui->LE_Dust1_Porog2->text()!="") Dust1_max2 = ushort(QString::number(10*To4kenUbrati(ui->LE_Dust1_Porog2->text()).toFloat(), 'f', 0).toUShort());
    if (ui->LE_Dust1_Porog3->text()!="") Dust1_max3 = ushort(QString::number(10*To4kenUbrati(ui->LE_Dust1_Porog3->text()).toFloat(), 'f', 0).toUShort());
    if (ui->LE_Dust1_Porog4->text()!="") Dust1_max4 = ushort(QString::number(10*To4kenUbrati(ui->LE_Dust1_Porog4->text()).toFloat(), 'f', 0).toUShort());

    if (ui->LE_Dust2_Porog1->text()!="") Dust2_max1 = ushort(QString::number(10*To4kenUbrati(ui->LE_Dust2_Porog1->text()).toFloat(), 'f', 0).toUShort());
    if (ui->LE_Dust2_Porog2->text()!="") Dust2_max2 = ushort(QString::number(10*To4kenUbrati(ui->LE_Dust2_Porog2->text()).toFloat(), 'f', 0).toUShort());
    if (ui->LE_Dust2_Porog3->text()!="") Dust2_max3 = ushort(QString::number(10*To4kenUbrati(ui->LE_Dust2_Porog3->text()).toFloat(), 'f', 0).toUShort());
    if (ui->LE_Dust2_Porog4->text()!="") Dust2_max4 = short(QString::number(10*To4kenUbrati(ui->LE_Dust2_Porog4->text()).toFloat(), 'f', 0).toShort());

    SendAllMaximums(0x33,ui->ComboBox1->currentText().toInt());//запись новых максимумов
}

//void MainWindow::btn_StringClick()
//{
//    SendShortCommand(50,ui->ComboBox1->currentText().toInt());//спросить, кто автор
//}

void MainWindow::Shape_Sleep1MouseDown(QObject *Sender)
{
    uchar Mask;

    if (serial->isOpen()==false) return;
    if ((AdminProoved==false)&&(Sender!=NULL))
       {
       QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("Только с правами админа','ВНИМАНИЕ!"));
       return;
       }
    Mask = ((QLabel*)Sender)->indent();//номер бита
    Mask = 1 << Mask;//вот теперь маска
    Mask = DatOFF_0 ^ Mask;
    WriteByte(13,Mask);
}

QString MainWindow::To4kenUbrati(QString ss)
{
    int o;
    QString Result = "";
    for (o=0; o<ss.length(); o++)
        {
        if (ss[o]=='.') ss[o] = ',';
        if (((ss[o]>='0')&&(ss[o]<='9'))||(ss[o]==','))  Result = Result+ss[o];
        }
    return Result;
}

void MainWindow::CheckingPazzfort()
{
    QString ss,key;
    if (btnPassAgreeTag!=20) return;
    btnPassAgreeTag = 0;
    ss = ui->edAskAddress->text();
    if ((ss=="")&&(Panel5Tag!=8)) return;//пусто - нефик - только не для запроса по мылу 25-01-2019
    if (Panel5Tag == 1)  //юзеровский
       {
        if(QFileInfo("MicroLocker.ini").exists()) {/*проверяем если файл существует*/
        QSettings RR ("MicroLocker.ini",QSettings::IniFormat);
        if (RR.childGroups().contains("RegEdit", Qt::CaseInsensitive))/*проверяем если секция существует*/
//       try
       {
       RR.beginGroup("RegEdit");
       UserBazzFordFromRegis = RR.value("REGVARNAME1").toString();
       RR.endGroup();
       key = QCryptographicHash::hash(MakeStringToSting(":144926622").toLocal8Bit(),QCryptographicHash::Md5).toHex();
       UserBazzFordFromRegis = code(UserBazzFordFromRegis,key);

       }}
//       catch(...)
       {
//       RR.endGroup();
       }

       if (UserBazzFordFromRegis=="")  UserBazzFordFromRegis = MakeStringToSting(":144926622");
       UserProoved = ((ss==UserBazzFordFromRegis)||(ss==MakeStringToSting(":144926622")));
       if (UserProoved)
          { //19-03-2020
          STRLST.append("Авторизация пользователя");
          ShowBaloo(STRLST);
          } else
              {
              STRLST.append("Пароль пользователя введен неверно");
              ShowBaloo(STRLST);
              }
        }
    if (Panel5Tag==2) //админский
       {
        if(QFileInfo("MicroLocker.ini").exists()) {/*проверяем если файл существует*/
        QSettings RR ("MicroLocker.ini",QSettings::IniFormat);
        if (RR.childGroups().contains("RegEdit", Qt::CaseInsensitive))/*проверяем если секция существует*/
//       try
       {
       RR.beginGroup("RegEdit");
       AdminBazzFordFromRegis = RR.value("REGVARNAME2").toString();
       RR.endGroup();
       key = QCryptographicHash::hash(MakeStringToSting(":144967:69").toLocal8Bit(),QCryptographicHash::Md5).toHex();
       AdminBazzFordFromRegis = code(AdminBazzFordFromRegis,key);

       }}
//       catch(...)
       {
//       RR.endGroup();
       }
       if (AdminBazzFordFromRegis=="") AdminBazzFordFromRegis = MakeStringToSting(":144967:69");//////
       AdminProoved = (ss==AdminBazzFordFromRegis)||(ss==MakeStringToSting(":144967:69"))||(ss==ui->LE_ID_Comp->text());
       if (AdminProoved)
          { //19-03-2020
          STRLST.append("Авторизация администратора");
          ShowBaloo(STRLST);
          } else
              {
              STRLST.append("Пароль администратора введен неверно");
              ShowBaloo(STRLST);
              }
       }
    if (Panel5Tag==3)   //юзеровский    пишем
       {
       if ((UserProoved==false)||(AdminProoved==false)) return;//16-10-2020
       QSettings RR("MicroLocker.ini",QSettings::IniFormat);//сохранить в MicroLocker.ini
       try
       {
       key = QCryptographicHash::hash(MakeStringToSting(":144926622").toLocal8Bit(),QCryptographicHash::Md5).toHex();
       ss = code(ss,key);
       RR.beginGroup("RegEdit");
       RR.setValue("REGVARNAME1", ss);
       RR.endGroup();
          STRLST.append("Пароль пользователя записан");
          ShowBaloo(STRLST);
       }
       catch(...)
       {
       RR.endGroup();
       }
       }
    if (Panel5Tag==4)  //админский    пишем
       {
       if (AdminProoved==false) return;
       QSettings RR("MicroLocker.ini",QSettings::IniFormat);//сохранить в MicroLocker.ini
       try
       {
       key = QCryptographicHash::hash(MakeStringToSting(":144967:69").toLocal8Bit(),QCryptographicHash::Md5).toHex();
       ss = code(ss,key);
       RR.beginGroup("RegEdit");
       RR.setValue("REGVARNAME2", ss);
       RR.endGroup();
          STRLST.append("Пароль администратора записан");
          ShowBaloo(STRLST);
       }
       catch(...)
       {
       RR.endGroup();
       }
       }
    if (Panel5Tag==8) //админский шлем по почте
       {
       ss = tr("Система NITRINO_MICRO. Набор символов для цели: '")+ui->LE_ID_Comp->text()+tr("'; запрос от:")+ui->edAskAddress->text()+EndOfLine();
       /*SendMail(ui->edtSMTP_ServerName->text()+":"+ui->edtSMTP_ServerPort->text(),//это - по СМТП
             "NITRINO_MICRO->Report SN: "+ui->LE_SerNum->text(),
             LE_MailAddress.Text,///адрес из материнки
             {edtMailToCopy.Text}'',
             edtMailFrom.Text,
             ss,
             edtMessage.Text,
             edtSMTPLogin.Text,
             edtSMTPPasswort.Text,0,0,0,0,0);*/
if(prepSend()) return;
       smtp->sendMail(ui->edtSMTP_ServerName->text()+":"+ui->edtSMTP_ServerPort->text(),//порт цепляем через двоеточие 25-01-2019
                      "NITRINO_MICRO->Report SN: "+ui->LE_SerNum->text(), //'тема письма',
                      ui->edtMailTo->text() ,  //'имя получателя<[email protected]>'
                      ui->edtMailFrom->text(), //'имя отправителя<[email protected]>'
                      ss.toHtmlEscaped(),//'тело письма'
                      ui->edtSMTPLogin->text(),//'логин'
                      ui->edtSMTPPasswort->text(),//'пароль'
                      uiatt,//загрузка файлов
                      ui->SSL->isChecked(),//ssl
                      ui->auth->isChecked());//auth
    }
}

void MainWindow::MakeHiestByte(QObject *Sender, uint *Dest)
{
    uchar Mask,HstDWord,o,u;
        uint TDW,co;
        QLabel *sh;
        uint DestD = *Dest;

       sh = (QLabel*)Sender;
       o = sh->indent();
       u = 0; Mask = 0;//только для того, чтобы компилер не ругался
       TDW = 0;
       if(o<3)
       {
       Mask = 1 << o; u = Mask;
       HstDWord = uchar(DestD >> 24);//самый старшенький
       Mask = HstDWord ^ Mask;
       TDW = Mask;
       TDW = (DestD & 0x00FFFFFF) | (TDW << 24);
       }
       switch(o)
       {
           case 0:
               if ((u & Mask)!=0)  turnOnOffLed(sh, clRed); else turnOnOffLed(sh, clMaroon);
               break;
           case 1:
               if ((u & Mask)!=0)  turnOnOffLed(sh, clLime); else turnOnOffLed(sh, clGreen);
               break;
           case 2:
               if ((u & Mask)!=0)  turnOnOffLed(sh, clAqua); else turnOnOffLed(sh, clNavy);
               break;
           case 3:
               {
                co = turnOnOffLed(sh);
                HstDWord = uchar( DestD >> 24 );
                TDW = (HstDWord << 24) | (co);
                break;
               }
       }
       *Dest = TDW;

}

void MainWindow::MakeHiestByteForRB(QObject *Sender, uint *Dest)
{
    uchar Mask,HstDWord,o = '\0';
        uint TDW;
        QRadioButton *rb;
       rb = (QRadioButton*)Sender;
       o = rb->objectName().right(1).toInt();
       if (o!=0)
       {
       Mask = (1 << (o+2));
       HstDWord = uchar( *Dest >> 24 )&(0x07);//самый старшенький
       Mask = HstDWord ^ Mask;
       TDW = Mask;
       TDW = (*Dest & 0x00FFFFFF) | (TDW << 24);
       } else
       {
       TDW = (*Dest & 0x07FFFFFF);//очистили за исключением младших 3-х
       }
       *Dest = TDW;
}

void MainWindow::ShowRGBs()
{
    MakeColorAndCheckedRGB("Sh_1_","Rb_1_",&Te_internal_rgb);
    MakeColorAndCheckedRGB("Sh_2_","Rb_2_",&Te_spider_1_rgb);
    MakeColorAndCheckedRGB("Sh_3_","Rb_3_",&Dust_1_rgb);
    MakeColorAndCheckedRGB("Sh_4_","Rb_4_",&Dust_2_rgb);
}

void MainWindow::MakeColorAndCheckedRGB(QString s1, QString s2, uint *DWo)
{
    QLabel *sh;
        uchar HstDWord;
        uint DieTasche;

    DieTasche = *DWo;//прикарманили, т.к. в процессе изменения радио-боксов вызывается автоматом онКлик, а там меняется эта переменная
    HstDWord = uchar( *DWo >> 24 );
    sh = findChild<QLabel *>(s1+QString::number(1));
    if ((HstDWord & 2)!=0) turnOnOffLed(sh, clLime); else turnOnOffLed(sh, clGreen);
    sh = findChild<QLabel *>(s1+QString::number(2));
    if ((HstDWord & 4)!=0) turnOnOffLed(sh, clAqua); else turnOnOffLed(sh, clNavy);
    sh = findChild<QLabel *>(s1+QString::number(3));
    if ((HstDWord & 1)!=0) turnOnOffLed(sh, clRed); else turnOnOffLed(sh, clMaroon);

    //sh:=( MainForm.FindComponent(s1+IntToStr(4)) as TShape);
    //sh.Brush.Color:=(DWo AND $00FFFFFF);

    ((QRadioButton*)findChild<QRadioButton*>(s2+QString::number(6)))->setChecked(true);
    ((QRadioButton*)findChild<QRadioButton*>(s2+QString::number(1)))->setChecked((HstDWord & 8)!=0);
    ((QRadioButton*)findChild<QRadioButton*>(s2+QString::number(2)))->setChecked((HstDWord & 16)!=0);
    ((QRadioButton*)findChild<QRadioButton*>(s2+QString::number(3)))->setChecked((HstDWord & 32)!=0);
    ((QRadioButton*)findChild<QRadioButton*>(s2+QString::number(4)))->setChecked((HstDWord & 64)!=0);
    ((QRadioButton*)findChild<QRadioButton*>(s2+QString::number(5)))->setChecked((HstDWord & 128)!=0);
    *DWo = DieTasche;//вернули входное значение

}

QString MainWindow::MakeFileNameFromDateTime()
{
      QDateTime Present;
      int Year, Month, Day, Hour, Min, Sec, MSec;
      uchar o;
      QString ss,mm,dd,hh,mi,se;

      Present = QDateTime::currentDateTime();
      DecodeDate(&Present, &Year, &Month, &Day);
      DecodeTime(&Present, &Hour, &Min, &Sec, &MSec);
      mm = QString::number(Month);
      if (mm.length()<2) mm = "0"+mm;
      dd = QString::number(Day);
      if (dd.length()<2) dd = "0"+dd;
      hh = QString::number(Hour);
      if (hh.length()<2) hh = "0"+hh;
      mi = QString::number(Min);
      if (mi.length()<2) mi = "0"+mi;
      se = QString::number(Sec);
      if (se.length()<2) se = "0"+se;
      ss = QString::number(Year) + mm + dd + hh + mi + se;
      QString Result = "";
      for (o=0; o<ss.length(); o++) if ((ss[o]!=' ')&&(ss[o]!='.')&&(ss[o]!=':')) Result = Result + ss.at(o);//очистили от мусора
      return Result;
}

void MainWindow::WriteWord(uchar Addr, ushort Val)
{
    QString ss; uchar b1,b2,b3,b4;

    if (!serial->isOpen()) return;
    while(NaPrieme){QCoreApplication::processEvents();}//ждём, так как уже что-то пришло
    b4 = uchar(Val);
    b3 = (Val>>8)&0xFF;
    b2 = uchar(Addr);
    b1 = 0;
    AsquisionTimer->stop();
    if (NaPeredache) return;//значит, щаз более важная передача

       try
       {
       //ss = QString(0xAA)+QString(0x55)+QString(0x08)+QString(0x09)+QString(ui->ComboBox1->currentText().toInt())+
       //    QString(b1)+QString(b2)+QString(b3)+QString(b4)+
       //    QString(8 ^ 0x09 ^ ui->ComboBox1->currentText().toInt() ^ b1 ^ b2 ^ b3 ^ b4);
       //     serial->write(ss.toUtf8());
       uchar dev = uchar(ui->ComboBox1->currentText().toInt());

       QByteArray frame;
       frame.append(char(0xAA));
       frame.append(char(0x55));
       frame.append(char(0x08));
       frame.append(char(0x09));

       frame.append(char(dev));
       frame.append(char(b1));
       frame.append(char(b2));
       frame.append(char(b3));
       frame.append(char(b4));

       uchar chk = 0x08 ^ 0x09 ^ dev ^ b1 ^ b2 ^ b3 ^ b4;
       frame.append(char(chk));

       serial->write(frame);
       }
       catch (...)
       {
       QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("33 Что-то с передачей данных"));
        return;
       }
    AsquisionTimer->start();
}

void MainWindow::CheckExistingCOMport()
{
    //получаем дескриптор порта
        COMportExist = false;

        if (serial->isOpen()) //если порт есть, то глобальную переменную выставил
            COMportExist = true;
}

void MainWindow::WriteByte(uchar Addr, uchar Val)
{
    QString ss; uchar b1,b2,b3;

    if (!serial->isOpen()) return;
    while(NaPrieme){QCoreApplication::processEvents();}//ждём, так как уже что-то пришло
    b3=Val;
    b2=Addr;
    b1=0;
    AsquisionTimer->stop();
    if (NaPeredache) return;//значит, щаз более важная передача

       try
       {
       //ss = QString(0xAA)+QString(0x55)+QString(0x07)+QString(0x0A)+QString( ui->ComboBox1->currentText().toInt() )+
       //    QString(b1)+QString(b2)+QString(b3)+
       //   QString(7 ^ 0x0A ^ ui->ComboBox1->currentText().toInt() ^ b1 ^ b2 ^ b3 );
       //serial->write(ss.toUtf8());
       QByteArray frame;

       uchar dev = uchar(ui->ComboBox1->currentText().toInt());
       uchar bb1 = uchar(b1);
       uchar bb2 = uchar(b2);
       uchar bb3 = uchar(b3);

       frame.append(char(0xAA));
       frame.append(char(0x55));
       frame.append(char(0x07));
       frame.append(char(0x0A));

       frame.append(char(dev));
       frame.append(char(bb1));
       frame.append(char(bb2));
       frame.append(char(bb3));

       uchar chk = 0x07 ^ 0x0A ^ dev ^ bb1 ^ bb2 ^ bb3;
       frame.append(char(chk));

       serial->write(frame);

       }
       catch(...)
       {
        QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("31 Что-то с передачей данных"));
         return;
       }
    AsquisionTimer->start();
}

QByteArray MainWindow::ShowDECString(QByteArray ss)
{
        QByteArray tt("");
             for (const auto byte: ss)
             {
                 tt.append(QByteArray::number(uchar(byte))+" ");
             }
     return tt;
}

QByteArray MainWindow::ShowSTRString(QByteArray ss)
{
        QByteArray tt("");
     for (const auto byte: ss)
         {
         tt.append(' '+byte);
         }
     return tt;
}

void MainWindow::ShowMaximums()
{
    ui->LE_T1_Porog1->setText(QString::number(T1_max1/100.));
    ui->LE_T1_Porog2->setText(QString::number(T1_max2/100.));
    ui->LE_T1_Porog3->setText(QString::number(T1_max3/100.));
    ui->LE_T1_Porog4->setText(QString::number(T1_max4/100.));

    ui->LE_T2_Porog1->setText(QString::number(T2_max1/10.));
    ui->LE_T2_Porog2->setText(QString::number(T2_max2/10.));
    ui->LE_T2_Porog3->setText(QString::number(T2_max3/10.));
    ui->LE_T2_Porog4->setText(QString::number(T2_max4/10.));

    ui->LE_Dust1_Porog1->setText(QString::number(Dust1_max1/10.));
    ui->LE_Dust1_Porog2->setText(QString::number(Dust1_max2/10.));
    ui->LE_Dust1_Porog3->setText(QString::number(Dust1_max3/10.));
    ui->LE_Dust1_Porog4->setText(QString::number(Dust1_max4/10.));

    ui->LE_Dust2_Porog1->setText(QString::number(Dust2_max1/10.));
    ui->LE_Dust2_Porog2->setText(QString::number(Dust2_max2/10.));
    ui->LE_Dust2_Porog3->setText(QString::number(Dust2_max3/10.));
    ui->LE_Dust2_Porog4->setText(QString::number(Dust2_max4/10.));
}

void MainWindow::ShowStatusen()
{
    ui->LE_NumberOfComputerCRACK->setText(QString::number(NumberOfComputerCRACK));//29-08-2019
    ui->LE_NumberOfComputerCLOSE->setText(QString::number(NumberOfComputerCLOSE));//29-08-2019
}

void MainWindow::ShowTimes()
{
    QString ss;

    ss = QString::number(Day_4Level_T1); if (ss.length()==1) ss = "0" +ss;ui->E_DT0->setText(ss);  //дата порогов 02-11-2020
    ss = QString::number(Month_4Level_T1);if (ss.length()==1) ss ="0"+ss;ui->E_DT1->setText(ss);
    ss = QString::number(Year_4Level_T1);if (ss.length()==1) ss ="0"+ss;ui->E_DT2->setText(ss);
    ss = QString::number(Hour_4Level_T1);if (ss.length()==1) ss ="0"+ss;ui->E_DT3->setText(ss);
    ss = QString::number(Minute_4Level_T1);if (ss.length()==1) ss ="0"+ss;ui->E_DT4->setText(ss);

    ss = QString::number(Day_4Level_T2);if (ss.length()==1) ss ="0"+ss;ui->E_DT36->setText(ss);
    ss = QString::number(Month_4Level_T2);if (ss.length()==1) ss ="0"+ss;ui->E_DT37->setText(ss);
    ss = QString::number(Year_4Level_T2);if (ss.length()==1) ss ="0"+ss;ui->E_DT38->setText(ss);
    ss = QString::number(Hour_4Level_T2);if (ss.length()==1) ss ="0"+ss;ui->E_DT39->setText(ss);
    ss = QString::number(Minute_4Level_T2);if (ss.length()==1) ss ="0"+ss;ui->E_DT40->setText(ss);

    ss = QString::number(Day_4Level_Dust1);if (ss.length()==1) ss ="0"+ss;ui->E_DT41->setText(ss);
    ss = QString::number(Month_4Level_Dust1);if (ss.length()==1) ss ="0"+ss;ui->E_DT42->setText(ss);
    ss = QString::number(Year_4Level_Dust1);if (ss.length()==1) ss ="0"+ss;ui->E_DT43->setText(ss);
    ss = QString::number(Hour_4Level_Dust1);if (ss.length()==1) ss ="0"+ss;ui->E_DT44->setText(ss);
    ss = QString::number(Minute_4Level_Dust1);if (ss.length()==1) ss ="0"+ss;ui->E_DT45->setText(ss);

    ss = QString::number(Day_4Level_Dust2);if (ss.length()==1) ss ="0"+ss;ui->E_DT46->setText(ss);   //дата порогов 02-11-2020
    ss = QString::number(Month_4Level_Dust2);if (ss.length()==1) ss ="0"+ss;ui->E_DT47->setText(ss);
    ss = QString::number(Year_4Level_Dust2);if (ss.length()==1) ss ="0"+ss;ui->E_DT48->setText(ss);
    ss = QString::number(Hour_4Level_Dust2);if (ss.length()==1) ss ="0"+ss;ui->E_DT49->setText(ss);
    ss = QString::number(Minute_4Level_Dust2);if (ss.length()==1) ss ="0"+ss;ui->E_DT50->setText(ss);

    ss = QString::number(Day_ON);if (ss.length()==1) ss ="0"+ss;ui->E_DT6->setText(ss);
    ss = QString::number(Month_ON);if (ss.length()==1) ss ="0"+ss;ui->E_DT7->setText(ss);
    ss = QString::number(Year_ON);if (ss.length()==1) ss ="0"+ss;ui->E_DT8->setText(ss);
    ss = QString::number(Hour_ON);if (ss.length()==1) ss ="0"+ss;ui->E_DT9->setText(ss);
    ss = QString::number(Minute_ON);if (ss.length()==1) ss ="0"+ss;ui->E_DT10->setText(ss);

    ss = QString::number(Day_CRACK);if (ss.length()==1) ss ="0"+ss;ui->E_DT11->setText(ss);
    ss = QString::number(Month_CRACK);if (ss.length()==1) ss ="0"+ss;ui->E_DT12->setText(ss);
    ss = QString::number(Year_CRACK);if (ss.length()==1) ss ="0"+ss;ui->E_DT13->setText(ss);
    ss = QString::number(Hour_CRACK);if (ss.length()==1) ss ="0"+ss;ui->E_DT14->setText(ss);
    ss = QString::number(Minute_CRACK);if (ss.length()==1) ss ="0"+ss;ui->E_DT15->setText(ss);

    ss = QString::number(delta_ON_Day);if (ss.length()==1) ss ="0"+ss;ui->E_DT21->setText(ss);
    ss = QString::number(delta_ON_Month);if (ss.length()==1) ss ="0"+ss;ui->E_DT22->setText(ss);
    ss = QString::number(delta_ON_Year);if (ss.length()==1) ss ="0"+ss;ui->E_DT23->setText(ss);
    ss = QString::number(delta_ON_Hour);if (ss.length()==1) ss ="0"+ss;ui->E_DT24->setText(ss);
    ss = QString::number(delta_ON_Minute);if (ss.length()==1) ss ="0"+ss;ui->E_DT25->setText(ss);

    ss = QString::number(delta_WORK_Day);if (ss.length()==1) ss ="0"+ss;ui->E_DT26->setText(ss);
    ss = QString::number(delta_WORK_Month);if (ss.length()==1) ss ="0"+ss;ui->E_DT27->setText(ss);
    ss = QString::number(delta_WORK_Year);if (ss.length()==1) ss ="0"+ss;ui->E_DT28->setText(ss);
    ss = QString::number(delta_WORK_Hour);if (ss.length()==1) ss ="0"+ss;ui->E_DT29->setText(ss);
    ss = QString::number(delta_WORK_Minute);if (ss.length()==1) ss ="0"+ss;ui->E_DT30->setText(ss);

    ss = QString::number(Day_NOW);if (ss.length()==1) ss ="0"+ss;ui->E_DT31->setText(ss);
    ss = QString::number(Month_NOW);if (ss.length()==1) ss ="0"+ss;ui->E_DT32->setText(ss);
    ss = QString::number(Year_NOW);if (ss.length()==1) ss ="0"+ss;ui->E_DT33->setText(ss);
    ss = QString::number(Hour_NOW);if (ss.length()==1) ss ="0"+ss;ui->E_DT34->setText(ss);
    ss = QString::number(Minute_NOW);if (ss.length()==1) ss ="0"+ss;ui->E_DT35->setText(ss);

    ss = QString::number(NumberOfComputerON); ui->LE_NumberOfComputerON->setText(ss);//28-06-2018

}

QString MainWindow::MakeStringFromDWord(uint DWo)
{
    uint DD;
    {
    DD = DWo;
    return QString::number((DD >> 24)&0xFF)+" "+QString::number((DD >> 16)&0xFF)+" "+QString::number((DD >> 8)&0xFF)+" "+QString::number((DD >> 0)&0xFF);
    }
}

ushort MainWindow::CalcCRC16(QString sss)
{
    int o,oo,u;
        QString ss,ssv;

       //здесь модбасовское вычисление ЦРЦ
       oo = 0xFFFF; ss = sss;
       while (ss!="")
          {
          o = ss.indexOf(" ");
          if (o==-1) o = ss.length()+1;
          ssv = ss.mid(1,o-1);
          oo = oo ^ ssv.toInt();
          ss.remove(0,o);//у remove первый символ нулевой
          ss = ss.trimmed();
          for (u=0; u<=7; u++) {if ((oo & 1)==1) oo = (oo >> 1) ^ 0xA001;
                                            else oo = (oo >> 1);}
          }
       return oo;
}

void MainWindow::LedRxOFF()
{
    turnOnOffLed(ui->LedRx,clGreen);//выкл
}

void MainWindow::LedRxON()
{
    turnOnOffLed(ui->LedRx,clLime); Timer1->start();
}

void MainWindow::LedTxOFF()
{
    turnOnOffLed(ui->LedTx,clGreen);
}

void MainWindow::SendAllMaximums(uchar Comm, uchar Addr)
{
    QString ss,tt; bool boo; uchar o,xo,le;

    if (!serial->isOpen()) return;
    while (NaPrieme) {QCoreApplication::processEvents();}//ждём, так как уже что-то пришло
    boo = false;
    if (AsquisionTimer->isActive()) boo = true;
    if (boo) { AsquisionTimer->stop();}

    if (NaPeredache) return;//значит, щаз более важная передача

       try
       {
       le = 16*2+1+1+1+1; //длину руками посчитали!!!!
       //ss = QString(0xAA)+QString(0x55)+QString(le)+

       //    QString(Comm)+QString(Addr)+

       //QString((T1_max1>>8)&0xFF)+QString((T1_max1)&0xFF)+
       //QString((T1_max2>>8)&0xFF)+QString((T1_max2)&0xFF)+
         //QString((T1_max3>>8)&0xFF)+QString((T1_max3)&0xFF)+
         //QString((T1_max4>>8)&0xFF)+QString((T1_max4)&0xFF)+
         //QString((T2_max1>>8)&0xFF)+QString((T2_max1)&0xFF)+
         //QString((T2_max2>>8)&0xFF)+QString((T2_max2)&0xFF)+
         //QString((T2_max3>>8)&0xFF)+QString((T2_max3)&0xFF)+
         //QString((T2_max4>>8)&0xFF)+QString((T2_max4)&0xFF)+
         //QString((Dust1_max1>>8)&0xFF)+QString((Dust1_max1)&0xFF)+
         //QString((Dust1_max2>>8)&0xFF)+QString((Dust1_max2)&0xFF)+
         //QString((Dust1_max3>>8)&0xFF)+QString((Dust1_max3)&0xFF)+
         //QString((Dust1_max4>>8)&0xFF)+QString((Dust1_max4)&0xFF)+
         //QString((Dust2_max1>>8)&0xFF)+QString((Dust2_max1)&0xFF)+
         //QString((Dust2_max2>>8)&0xFF)+QString((Dust2_max2)&0xFF)+
         //QString((Dust2_max3>>8)&0xFF)+QString((Dust2_max3)&0xFF)+
         //QString((Dust2_max4>>8)&0xFF)+QString((Dust2_max4)&0xFF);

           //xo =(le ^ Comm ^ Addr);
           //for (o=6; o<=(6+le-4); o++)
           //    xo = xo ^ uchar(ss.toLocal8Bit().data()[o]);
           //ss = ss+QString(xo);
       //tt = ShowDataString(ss.toUtf8()); setWindowTitle(tt);
       //serial->write(ss.toUtf8());

       QByteArray frame;
       frame.reserve(2 +1 +1 +1 +16*2 +1);

       uchar comm = uchar(Comm);
       uchar addr = uchar(Addr);

       frame.append(char(0xAA));
       frame.append(char(0x55));
       frame.append(char(le));
       frame.append(char(comm));
       frame.append(char(addr));

       auto append16 = [&frame](quint16 v){
           frame.append(char((v >> 8) & 0xFF));
           frame.append(char(v & 0xFF));
       };

       append16(T1_max1);
       append16(T1_max2);
       append16(T1_max3);
       append16(T1_max4);

       append16(T2_max1);
       append16(T2_max2);
       append16(T2_max3);
       append16(T2_max4);

       append16(Dust1_max1);
       append16(Dust1_max2);
       append16(Dust1_max3);
       append16(Dust1_max4);

       append16(Dust2_max1);
       append16(Dust2_max2);
       append16(Dust2_max3);
       append16(Dust2_max4);

       uchar xo = le ^ comm ^ addr;

       auto xor16 = [&xo](quint16 v) {
           xo ^= uchar((v >> 8) & 0xFF);
           xo ^= uchar(v & 0xFF);
       };

       xor16(T1_max1);
       xor16(T1_max2);
       xor16(T1_max3);
       xor16(T1_max4);

       xor16(T2_max1);
       xor16(T2_max2);
       xor16(T2_max3);
       xor16(T2_max4);

       xor16(Dust1_max1);
       xor16(Dust1_max2);
       xor16(Dust1_max3);
       xor16(Dust1_max4);

       xor16(Dust2_max1);
       xor16(Dust2_max2);
       xor16(Dust2_max3);
       xor16(Dust2_max4);

       frame.append(char(xo));

       QString tt = ShowDataString(frame.toHex(' ').toUpper());
       setWindowTitle(tt);

       serial->write(frame);

       }
       catch(...)
       {
        QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("44 Что-то с передачей данных"));
        return;
       }
    if (boo) AsquisionTimer->start();

}

bool MainWindow::prepSend()
{
    // 1. Глобальный флаг включена ли вообще отправка писем
    if (!ui->cbGlobalEnabledMail->isChecked()){
        ShowVessageInStatusBarNow(tr("Глобальная отправка почты отключена."));
        return true;
    }

    if (ui->edtSMTP_ServerName->text().trimmed().isEmpty() ||
        ui->edtSMTP_ServerPort->text().trimmed().isEmpty() ||
        ui->edtMailTo->text().trimmed().isEmpty() ||
        ui->edtMailFrom->text().trimmed().isEmpty())
    {
        ShowVessageInStatusBarNow(tr("SMTP-настройки заполнены не полностью"));
        return true;
    }

    bool okPort = false;
    int port = ui->edtSMTP_ServerPort->text().toInt(&okPort);
    if (!okPort || port <= 0 || port > 65535){
        ShowVessageInStatusBarNow(tr("Некорректный порт SMTP."));
        return true;
    }

    if (QNetworkInformation::instance()){
        using Reach = QNetworkInformation::Reachability;
        Reach r = QNetworkInformation::instance()->reachability();

        if (r == Reach::Disconnected || r == Reach::Unknown) {
            ShowVessageInStatusBarNow(tr("Нет интернет-соединения."));
            return true;
        }

    } else {
        qDebug() << "QNetworkInformation::instance() == nullptr, пропускаем проверку сети";
    }

    return false;


    //Result = (!ui->cbGlobalEnabledMail->isChecked());//27-01-2019
    //QNetworkConfigurationManager config;
    //if (!config.isOnline())
    //{
    //    ShowVessageInStatusBarNow(tr("Нет интернет-соединения!!!"));
    //    Result = true;
    //}
    // return Result;
}


void MainWindow::SetColorOfShape(QString NameOfShape, uchar ValueForColor, uchar KindOfColor)
{
    uchar o; QLabel *sh; uchar MskLed;  uchar KiOfCo;
    KiOfCo = KindOfColor;//притарили тип цветового сочетания...
    for (o=1; o<=8; o++)
    {
        sh = findChild<QLabel *>(NameOfShape + QString::number(o));
        if (sh==0) continue;
        MskLed = (1 << sh->indent());
        //делаем исключение для лампы Закрыто
        if (((NameOfShape == "Sha") || (NameOfShape == "Shape")) && (sh->indent() == 1)) KindOfColor = 1;
        else KindOfColor = KiOfCo;//восстановили цветовую палитру

        if (KindOfColor==0)  {if ((MskLed & ValueForColor)!=0)  turnOnOffLed(sh,clLime); else turnOnOffLed(sh,clGreen);}
        if (KindOfColor==1)  {if ((MskLed & ValueForColor)!=0)  turnOnOffLed(sh,clRed); else turnOnOffLed(sh,clMaroon);}
        if (KindOfColor==2)  {if ((MskLed & ValueForColor)!=0)  turnOnOffLed(sh,clAqua); else turnOnOffLed(sh,clBlue);}
        if (KindOfColor==3)  {if ((MskLed & ValueForColor)!=0)  turnOnOffLed(sh,clFuchsia); else turnOnOffLed(sh,clPurple);}
    }
}

void MainWindow::SetColorOfShapeAndLabel(QString NameOfShape, QString NameOfLabel, uchar ValueForColor, uchar KindOfColor)
{
     uchar o; QLabel *sh; QLabel *la; uchar MskLed;

    for (o=1; o<=8; o++)
    {
        sh = findChild<QLabel *>(NameOfShape + QString::number(o));
        if (sh==0) continue;
        MskLed = (1 << sh->indent());
        la = findChild<QLabel *>(NameOfLabel + QString::number(o));

        if (KindOfColor==0) {if ((MskLed & ValueForColor)!=0)  { turnOnOffLed(sh,clLime); turnOnOffLed(la,clLime); } else {  turnOnOffLed(sh,clGreen);turnOnOffLed(la,clGreen);}}
        if (KindOfColor==1) {if ((MskLed & ValueForColor)!=0)  { turnOnOffLed(sh,clRed); turnOnOffLed(la,clRed); } else {  turnOnOffLed(sh,clMaroon);turnOnOffLed(la,clMaroon);}}
        if (KindOfColor==2) {if ((MskLed & ValueForColor)!=0)  { turnOnOffLed(sh,clAqua); turnOnOffLed(la,clAqua); } else {  turnOnOffLed(sh,clBlue);turnOnOffLed(la,clBlue);}}
        if (KindOfColor==3) {if ((MskLed & ValueForColor)!=0)  { turnOnOffLed(sh,clFuchsia); turnOnOffLed(la,clFuchsia); } else {  turnOnOffLed(sh,clPurple);turnOnOffLed(la,clPurple);}}
    }
}

void MainWindow::CheckToSendSpecialNumber()//06-04-2020
{
      QDateTime Present;
      int Hour, Min, Sec, MSec;
      ushort tHour,tMinute;

    if (UzhePoslal==true) return;
      Present = QDateTime::currentDateTime();
//      Present = new QDateTime(QDateTime::currentDateTime());
      //QString Present = QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm:ss");
      //DecodeDate(Present, Year, Month, Day);
      DecodeTime(&Present, &Hour, &Min, &Sec, &MSec);
      tHour = 14 + RandOffsetH - 1; tMinute = 35 + RandOffsetM - 10;//11-05-2020
      //ed_Hour.Text:=IntToStr(tHour);ed_Minute.Text:=IntToStr(tMinute);//11-05-2020 не видел не знаю
      if ((Hour!=(tHour)) || (Min!=(tMinute))) { UzhePoslal = false; return; } //ЗДЕСЬ - РАНДОМ 14+-(1..2) И 35+-(1..10) - ее вначале
      //if (Hour<>(StrToInt(Edit1.Text)))OR(Min<>(StrToInt(Edit2.Text))) then begin UzhePoslal:=False;exit; end;
      //btn_My_SMTPClick(nil); //сюда зашли в назначенное время
      UzhePoslal = true;

}

void MainWindow::CheckSpecialNumber()//06-04-2020
{
    if (DelalProverku == true) return;
    LockerNumberConter++; if (LockerNumberConter > 211) LockerNumberConter = 102;//счетчик запусков программы
    if ((LockerNumberConter % 21)!=0) { DelalProverku = true; return;}//чтобы больше зря сюда не заходить
    UzhePoslal = false;//дальше разрешили проверку
    DelalProverku = true;
}

void MainWindow::SendShortCommand(const uchar Comm, uchar Addr)
{
    bool boo; //не знаю что

    if (!serial->isOpen()) return;
    while(NaPrieme){QCoreApplication::processEvents();} //ждём, так как уже что-то пришло

    boo = false;
    if (AsquisionTimer->isActive()) boo = true;
    if (boo) { AsquisionTimer->stop(); }

    if (NaPeredache) return;//значит, щаз более важная передача

       try
       {
         //ss = QString(0xAA)+QString(0x55)+QString(0x04)+QString(Comm)+QString(Addr)+QString(04 ^ Comm ^ Addr);
         char ss[] = {char(0xAA), char(0x55), char(0x04), char(Comm), char(Addr), char(04 ^ Comm ^ Addr)};
         serial->write(ss,sizeof(ss));
       }
       catch (...)
       {
         QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("28 Что-то с передачей данных"));
         return;
       }

    if (boo) AsquisionTimer->start();

}

void MainWindow::DecodeTime(QDateTime *Present, int *Hour, int *Min, int *Sec, int *MSec)
{
    *Hour = Present->time().hour();
    *Min = Present->time().minute();
    *Sec = Present->time().second();
    *MSec = Present->time().msec();
}

void MainWindow::DecodeDate(QDateTime *Present, int *Year, int *Month, int *Day)
{
    *Year = Present->date().year();
    *Month = Present->date().month();
    *Day = Present->date().day();
}

QByteArray MainWindow::ShowDataString(QByteArray ss)
{
     QByteArray tt("");
//     for (const auto byte: ss)
//     {
//         tt.append("0x"+QByteArray(1,byte).toHex()+" ");
//     }
     tt.append(QByteArray(ss.toHex(' ')).toUpper());
    return tt;
}

//void MainWindow::btn_PortAvaibleClick()
//{
//   //if (PortAvailable('465')) LA_PortAvaible.Caption = "Yes";
//   //else LA_PortAvaible.Caption = "Not";
//}

void MainWindow::LoadFromIniFile(uchar ffllaagg)
{
    //Загрузка всех настроек из файла MicroLocker.ini////////////////////////////////////////////////////////
    if(QFileInfo("MicroLocker.ini").exists())/*проверяем если файл существует*/
    {
        QSettings settings ("MicroLocker.ini",QSettings::IniFormat);
        QStringList sections = settings.childGroups();
        if ( sections.contains("NetSettings", Qt::CaseInsensitive) ) /*если секция найдена читаем настройки отправки по SMTP*/
        {
          QString key = QCryptographicHash::hash("Секретное_слово",QCryptographicHash::Md5).toHex();
          QString out=tr("");
          settings.beginGroup("NetSettings");

              out = code(settings.value("edtSMTP_ServerName").toString(),key);
              ui->edtSMTP_ServerName->setText(out);

              out = code(settings.value("edtSMTPPasswort").toString(),key);
              ui->edtSMTPPasswort->setText(out);

              out = code(settings.value("edtSMTPLogin").toString(),key);
              ui->edtSMTPLogin->setText(out);

              out = code(settings.value("edtMailFrom").toString(),key);
              ui->edtMailFrom->setText(out);

              ui->edtSMTP_ServerPort->setText(settings.value("edtSMTP_ServerPort").toString());
              ui->edtMailTo->setText(settings.value("edtMailTo").toString());
              ui->edtMessage->setText(settings.value("edtMessage").toString());
              ui->edtMessageGut->setText(settings.value("edtMessageGut").toString());
              ui->SSL->setChecked(settings.value("SSL").toBool());
              ui->auth->setChecked(settings.value("auth").toBool());
          settings.endGroup();

        }
        if ( sections.contains("DatesAndTimes", Qt::CaseInsensitive) )
        {
           settings.beginGroup("DatesAndTimes");

           settings.endGroup();
        }
        if ( sections.contains("Basic", Qt::CaseInsensitive) )
        {
           settings.beginGroup("Basic");
                ui->cbEnableShutDownComputerAtTimeTable->setChecked(settings.value("cbEnableShutDownComputerAtTimeTable").toBool());
                ui->cbEnableCOMonMessage->setChecked(settings.value("cbEnableCOMonMessage").toBool());//23-04-2020
                ui->cbEnableBaloons->setChecked(settings.value("cbEnableBaloons").toBool());
                AutoLocker = settings.value("AutoLocker").toBool();//19-03-2020
           settings.endGroup();
        }
        if ( sections.contains("MailSettings", Qt::CaseInsensitive) )
        {
            settings.beginGroup("MailSettings");
                ui->cbGlobalEnabledMail->setChecked(settings.value("cbGlobalEnabledMail").toBool());
                ui->cbCanSendEmailByDeadHendTimer->setChecked(settings.value("cbCanSendEmailByDeadHendTimer").toBool());
                ui->cbCanCyclicSend->setChecked(settings.value("cbCanCyclicSend").toBool());
                //ui->cbMakeMailLog.Checked:=Ini.ReadBool('MailSettings','cbMakeMailLog',False);
                ui->edtDeadHand->setText(settings.value("edtDeadHand").toString());
                ui->edtPauseUntilCanToSendEmaill->setText(settings.value("edtPauseUntilCanToSendEmaill").toString());
                ui->cbCanWriteMessageAboutSend->setChecked(settings.value("cbCanWriteMessageAboutSend").toBool());
            settings.endGroup();
        }
        if ( sections.contains("Sensors", Qt::CaseInsensitive) )
        {
            settings.beginGroup("Sensors");
                Regim0 = settings.value("Regim0").toInt();
                Regim1 = settings.value("Regim1").toInt();
            settings.endGroup();
        }
        if ( sections.contains("Service", Qt::CaseInsensitive) )
        {
            settings.beginGroup("Service");
            ui->LE_Version->setText(settings.value("LE_Version").toString());
            ui->LE_Time_Reset->setText(settings.value("LE_Time_Reset").toString());
            ui->LE_ID_Comp->setText(settings.value("LE_ID_Comp").toString());
            ui->LE_TimeNoAswer->setText(settings.value("LE_TimeNoAswer").toString());
            ui->LE_SerNum->setText(settings.value("LE_SerNum").toString());
            ui->LE_MailAddress->setText(settings.value("LE_MailAddress").toString());
            settings.endGroup();
        }
    }

    //end/////////////////////////////////////////////////////////////////////////////////////////////////
}


void MainWindow::ReadWord(ushort Addr)
{
    QString ss;
    if (!serial->isOpen()) return;
    while (NaPrieme) {QCoreApplication::processEvents();}//ждём, так как уже что-то пришло

    AsquisionTimer->stop();
    if (NaPeredache) return;//значит, щаз более важная передача

    try
    {
       //ss = QString(0xAA)+QString(0x55)+QString(0x06)+QString(0x0D)+QString(ui->ComboBox1->currentText().toInt())+QString((Addr>>8)&0xFF)+QString((Addr)&0xFF)+QString(06 ^ 0x0D ^ ui->ComboBox1->currentText().toInt() ^ ((Addr>>8)&0xFF) ^ ((Addr)&0xFF));
       //serial->write(ss.toUtf8());
       QByteArray frame;
       uchar dev = uchar(ui->ComboBox1->currentText().toInt());
       uchar hi = uchar((Addr >> 8) & 0xFF);
       uchar lo = uchar(Addr & 0xFF);

       frame.append(char(0xAA));
       frame.append(char(0x55));
       frame.append(char(0x06));
       frame.append(char(0x0D));
       frame.append(char(dev));
       frame.append(char(hi));
       frame.append(char(lo));

       uchar chk = 0x06 ^ 0x0D ^ dev ^ hi ^ lo;
       frame.append(char(chk));

       serial->write(frame);

    }
    catch (...)
    {
      QMessageBox::warning(this, tr("ВНИМАНИЕ!"), tr("34 Что-то с передачей данных"));
      return;
    }
    AsquisionTimer->start();
}

void MainWindow::on_rabu1_pressed()
{
    /*if(!ui->rabu1->isChecked())*/ rabu1Click();
    rabu1Click();
}

void MainWindow::on_rabu2_pressed()
{
    /*if(!ui->rabu2->isChecked())*/ rabu2Click();
    rabu2Click();
}

void MainWindow::on_rabu3_pressed()
{
    /*if(!ui->rabu3->isChecked())*/ rabu3Click();
    rabu3Click();
}

void MainWindow::on_edAskAddress_returnPressed()
{
  btnPassAgreeClick();
}


void MainWindow::Rb_1_1Click()
{
  MakeHiestByteForRB(sender(),&Te_internal_rgb);
}

void MainWindow::Rb_2_1Click()
{
 MakeHiestByteForRB(sender(),&Te_spider_1_rgb);
}

void MainWindow::Rb_3_1Click()
{
   MakeHiestByteForRB(sender(),&Dust_1_rgb);
}

void MainWindow::Rb_4_1Click()
{
   MakeHiestByteForRB(sender(),&Dust_2_rgb);
}

QString MainWindow::osVersion()
{
    static QString osVersion;
    if(osVersion.isEmpty())
    {
#if defined(Q_OS_MAC)
        switch(QSysInfo::MacintoshVersion)
        {
            case QSysInfo::MV_MOUNTAINLION:
                osVersion = "MacOS 10.8(MountainLion)";
                break;
            case QSysInfo::MV_LION:
                osVersion = "MacOS 10.7(Lion)";
                break;
            case QSysInfo::MV_SNOWLEOPARD:
                osVersion = "MacOS 10.6(SnowLeopard)";
                break;
            case QSysInfo::MV_LEOPARD:
                osVersion = "MacOS 10.5(Leopard)";
                break;
            case QSysInfo::MV_TIGER:
                osVersion = "MacOS 10.4(Tiger)";
                break;
            case QSysInfo::MV_PANTHER:
                osVersion = "MacOS 10.3(Panther)";
                break;
            case QSysInfo::MV_JAGUAR:
                osVersion = "MacOS 10.2(Jaguar)";
                break;
            case QSysInfo::MV_PUMA:
                osVersion = "MacOS 10.1(Puma)";
                break;
            case QSysInfo::MV_CHEETAH:
                osVersion = "MacOS 10.0(Cheetah)";
                break;
            case QSysInfo::MV_9:
                osVersion = "MacOS 9";
                break;

            case QSysInfo::MV_Unknown:
            default:
                osVersion = "MacOS(unknown)";
                break;
        }
#elif defined(Q_OS_UNIX) || defined(Q_OS_LINUX)
        utsname buf;
        if(uname(&buf) != -1)
        {
            osVersion.append(buf.release).append(QLatin1Char(' '));
            osVersion.append(buf.sysname).append(QLatin1Char(' '));
            osVersion.append(buf.version).append(QLatin1Char(' '));
            osVersion.append(QLatin1String(" (")).append(buf.machine).append(QLatin1Char(')'));
        }
        else
        {
            osVersion = QLatin1String("Linux/Unix(unknown)");
        }
#elif defined(Q_WS_WIN) || defined(Q_OS_CYGWIN) || defined(Q_OS_WIN32)
        switch(QSysInfo::WindowsVersion)
        {
            case QSysInfo::WV_CE_6:
                osVersion = "Windows CE 6.x";
                break;
            case QSysInfo::WV_CE_5:
                osVersion = "Windows CE 5.x";
                break;
            case QSysInfo::WV_CENET:
                osVersion = "Windows CE .NET";
                break;
            case QSysInfo::WV_CE:
                osVersion = "Windows CE";
                break;

            case QSysInfo::WV_WINDOWS8:
                osVersion = "Windows 8";
                break;
            case QSysInfo::WV_WINDOWS7:
                osVersion = "Windows 7";
                break;
            case QSysInfo::WV_VISTA:
                osVersion = "Windows Vista";
                break;
            case QSysInfo::WV_2003:
                osVersion = "Windows Server 2003";
                break;
            case QSysInfo::WV_XP:
                osVersion = "Windows XP";
                break;

            default:

                osVersion = "Windows(unknown)";
                break;
        }

        if(QSysInfo::WindowsVersion & QSysInfo::WV_CE_based)
            osVersion.append(" (CE-based)");
        else if(QSysInfo::WindowsVersion & QSysInfo::WV_NT_based)
            osVersion.append(" (NT-based)");
        else if(QSysInfo::WindowsVersion & QSysInfo::WV_DOS_based)
            osVersion.append(" (MS-DOS-based)");
#else
        return "Unknown";
#endif
    }

    return osVersion;
}
