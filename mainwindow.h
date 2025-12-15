#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QScreen>
#include <QGuiApplication>
#include <QRect>
#include <QApplication>
#include <QMouseEvent>
#include <QMessageBox>
#include <QSystemTrayIcon>
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>
//#include <QNetworkConfigurationManager>
#include <QRandomGenerator>
#include <QTimer>
#include <QTime>
#include <QDateTime>
#include <QHostInfo>
#include <QProcess>
#include <QPalette>
#include <QColor>
#include <QFont>
#include <QFileDialog>
    #ifdef Q_OS_LINUX
        #include <QtDBus/QtDBus>
#include <unistd.h>
#include <sys/utsname.h>
        //QT += D-Bus для лина перезагрузка
//CONFIG += exceptions
    #endif



namespace Ui {
class MainWindow;
}

class Dialog;
class Smtp;

class MainWindow : public QMainWindow
{
    Q_OBJECT
    
public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();
    void FormCreate();
    void defaultWidgetCentral(QWidget *obj);
    void WidgetAction(QWidget *obj);
    void N17Click();
    void N10Click();
    void N13Click();
    void N9Click();
    void User1Click();
    void Admin1Click();
    QString EndOfLine();
    //Ui::MainWindow *ui;
    QString OldColor1="";//23-04-2020
    QStringList uiatt;
    QStringList STRLST;
    void ShowBaloo(QStringList st);
    QString wgtClBg(QLabel *obj);
    bool turnOnOffLed(QLabel *obj, QString color="");
    QString clLime="#00FF00",clRed="#FF0000",clAqua="#00FFFF",clFuchsia="#FF00FF"//включены
            ,clGreen="#008000",clMaroon="#800000",clBlue="#0000FF",clPurple="#800080",clNavy="#000080";//выключены
   void closeEvent( QCloseEvent* event );//в трей
    void openSerialPort();
    void closeSerialPort();
    void writeData();//пишет
    int ForComputerOFF_Conter=0;//23-11-2019
    int ForDeadHendConter = 0;
    int Panel5Tag=0;
    int btnPassAgreeTag=0;
    int Rb_1_1Tag=1,Rb_2_1Tag=1,Rb_3_1Tag=1,Rb_4_1Tag=1;

    void ShowVessageInStatusBarNow(QString ss);
    void SaveToIniFile(uchar ffllaagg=0);
    void LoadFromIniFile(uchar ffllaagg=0);
    bool AutoLocker=0;//18-03-2020
    bool COMportExist = false;
    bool isWin10_8=0;
    void doCloseDownClick(bool Sender=1);
    void btnON_Off_LineClick(bool Sender=1);
    void btnSMTPFastEmailClick(bool Sender=1);
    QString MakeStingToString(QString stin);
    QString MakeStringToSting(QString strin);

    void btn_GiveTeleClick();
    void btn_GiveNumberClick();
    void btnGiveVersionClick();
    void btnGiveWhoIsAutorClick();
    void btn_WriteNumberClick(QObject* Sender);
    void btn_GiveMaximumsClick();
    void btnReadRGBsClick();
    void btnGiveTimeWithoutAquisionClick();
    void btnGiveIDofCompClick();
    void btnSynchroniseDateTimeClick();
    void btn_GiveTimesClick();
    void btn_Give_Journal_TimesClick();
    void btnGiveTheTimeWithoutAnswerClick();
    void btnGiveSerNumClick();
    void btnGiveMailAddressClick();
    void btnClearLocalMaxClick();
    void btnGiveNumberOfComputerONClick();
    void btnGiveNumberOfComputerCRACKClick();
    void btnGiveNumberOfComputerCLOSEClick();
    bool MakeMessageForSMTP();
    void Button16Click();
    void Dollar1Click(QObject *Sender);
    void GoButton1Click(QObject *Sender);
    void ManualCommandSend(QString ss);
    void ShowMessageInCaption(QString ss);
    void CalcCS1Click(QObject *Sender);
    void ClearButtonClick();
    void rabu1Click();
    void rabu2Click();
    void rabu3Click();
    void btnPassAgreeClick();
    void btnPassCanselClick();
    void btnChangeNarabotkaTimeClick();
    void btn_LoadMaximumsFromFileClick();
    void btn_SaveMaximumsToFileClick();
    void Button31Click();
    void Button30Click();
    void btnTurnOnOffAllSensorsClick();
    void doRebootClick(bool Sender=1);
    void btn_GiveStatusenClick();
    void btnLoadRGBsClick();
    void btnWriteRGBsClick();
    void btnSaveRGBsClick();
    void btn_OpenClick();
    void btn_CloseClick();
    void btnWriteAdminPassClick();
    void btnWriteSerNumClick();
    void btnWriteMailAddressClick();
    void btnGIVE_ALL_PARAMETERSClick();
    void btnWriteTimeWithoutAsquisionClick();
    void Button35Click(bool Sender=1);
    void btnTestBaloonClick();
    void btnClearWasCrackClick();
    void Button1Click();
    void Button4Click();
    void Button5Click();
    void btn_Naka4kaClick();
    void btn_FullWorkingClick();
    void btn_AutoLockerClick();
    void btn_WriteMaximumsClick();

    void Shape_Sleep1MouseDown(QObject *Sender);


//    void btn_PortAvaibleClick();
    int RandOffsetH=0,RandOffsetM=0;//16-04-2020
    uchar Regim0=0,Regim1=0,Statuss=0;
    uchar CurrentAddres=0;
    bool UserProoved=0,AdminProoved=0,SuperAdminProoved=0;
    bool MyPort_Connected=0;
    bool MyPort_TriggersOnRxChar=0;
    bool CanSendResetWasCrackCommand=0;
    bool QuestForJournal = false;
    bool uicbEnableBaloons = 0;
    QString StringAlrm="";
    QString MyPath="";
    QByteArray ShowTerminalString="",AnalyseString="";
    QString StringReport="";
    QString StringAlrm_old="";
    QString UserBazzFordFromRegis="",AdminBazzFordFromRegis="";
    QString PortName=""; //{имя порта, для дальнейшей работы}
    int ForEnabledSendEmailConter=0;
    int SynchroPosition=0;
    int SYS_TIME=0;

    short T1=0,T2=0,Dust1=0,Dust2=0;
    short T1_local_max=0,T2_local_max=0,Dust1_local_max=0,Dust2_local_max=0;
    ushort Dust_Zero1=0,Dust_Zero2=0,ValueSensor=0;
    ushort DatOFF_0=0;
    ushort BreakDown0=0;
    ushort BitsPorogs0=0,BitsPorogs1=0;
    ushort Locker_GAS_FLAG0=0;
    ushort Locker_PORTA=0;
    ushort Locker_PORTB=0;
    ushort Locker_PORTC=0;
    ushort Locker_ValuePWM=0;
    ushort Locker_ValuePWM_old=0;
    ushort Locker_ValueSensor=0;
    ushort Locker_NakachkaConter=0;
    ushort NumberOfComputerON=0;//28-06-2019
    ushort NumberOfComputerCRACK=0,NumberOfComputerCLOSE=0;//27-08-2019
    bool NaPrieme=0,WasUpdatedRx=0,Blink=0,NaPeredache=0,BeginPacket=0;
    bool UzhePoslal = true;
    bool DelalProverku = true;//06-04-2020
    bool GiveAllParameters=0;
    bool NeedToSetUpNumber = false;//06-04-2020
    bool Result=0;
    bool IcanToAnalyseColors = false;
    uchar local_OS=0;
    uchar AlphaConter=0;
    uchar forAllParametersTimer=0;
    uchar Day_MADE=0,Month_MADE=0,Year_MADE=0,Hour_MADE=0,Minute_MADE=0;//дата ввода в работу
    uchar Day_ON=0,Month_ON=0,Year_ON=0,Hour_ON=0,Minute_ON=0;//дата включения
    uchar Day_CRACK=0,Month_CRACK=0,Year_CRACK=0,Hour_CRACK=0,Minute_CRACK=0;//дата of cracke
    uchar Day_REPARE=0,Month_REPARE=0,Year_REPARE=0,Hour_REPARE=0,Minute_REPARE=0;//дата последнего обслуживания
    uchar delta_ON_Day=0,delta_ON_Month=0,delta_ON_Year=0,delta_ON_Hour=0,delta_ON_Minute=0; //разница дат
    uchar delta_WORK_Day=0,delta_WORK_Month=0,delta_WORK_Year=0,delta_WORK_Hour=0,delta_WORK_Minute=0; //разница дат
    uchar Day_NOW=0,Month_NOW=0,Year_NOW=0,Hour_NOW=0,Minute_NOW=0,Secunde_NOW=0;//сейчасошнее время
    uchar Day_NextON=0,Month_NextON=0,Year_NextON=0,Hour_NextON=0,Minute_NextON=0;//дата of следующего включения

    uchar Day_4Level_T1=0,Month_4Level_T1=0,Year_4Level_T1=0,Hour_4Level_T1=0,Minute_4Level_T1=0;//дата порогов  02-11-2020
    uchar Day_4Level_T2=0,Month_4Level_T2=0,Year_4Level_T2=0,Hour_4Level_T2=0,Minute_4Level_T2=0;//дата порогов  02-11-2020
    uchar Day_4Level_Dust1=0,Month_4Level_Dust1=0,Year_4Level_Dust1=0,Hour_4Level_Dust1=0,Minute_4Level_Dust1=0;//дата порогов 02-11-2020
    uchar Day_4Level_Dust2=0,Month_4Level_Dust2=0,Year_4Level_Dust2=0,Hour_4Level_Dust2=0,Minute_4Level_Dust2=0;//дата порогов 02-11-2020

    short T1_max1=0,T1_max2=0,T1_max3=0,T1_max4=0,T2_max1=0,T2_max2=0,T2_max3=0,T2_max4=0;
    short Dust1_max1=0,Dust1_max2=0,Dust1_max3=0,Dust1_max4=0;
    short Dust2_max1=0,Dust2_max2=0,Dust2_max3=0,Dust2_max4=0;
    uint LockerNumberFromLine = 0;//02-04-2020
    ushort LockerNumberCS=0;
    ushort LockerNumberConter=0;
    ulong LockerNumber = 0;//01-04-2020
    int AllParameterConter=0;
    int TimerAutoConnectConter = 0;
    uint Dust_1_rgb=0,Dust_2_rgb=0,Te_internal_rgb=0,Te_spider_1_rgb=0;
    QString To4kenUbrati(QString ss);
    void ReadWord(ushort Addr);
    void SetColorOfShape(QString NameOfShape, uchar ValueForColor, uchar KindOfColor);
    void SetColorOfShapeAndLabel(QString NameOfShape, QString NameOfLabel, uchar ValueForColor, uchar KindOfColor);
    void CheckToSendSpecialNumber();
    void CheckSpecialNumber();
    void SendShortCommand(const uchar Comm, uchar Addr);
    void DecodeTime(QDateTime *Present, int *Hour, int *Min, int *Sec, int *MSec);
    void DecodeDate(QDateTime *Present, int *Year, int *Month, int *Day);
    QByteArray ShowDataString(QByteArray ss);
    void CheckingPazzfort();
    void MakeHiestByte(QObject *Sender, uint *Dest);
    void MakeHiestByteForRB(QObject *Sender, uint *Dest);
    void ShowRGBs();
    void MakeColorAndCheckedRGB(QString s1, QString s2, uint *DWo);
    QString MakeFileNameFromDateTime();
    void WriteWord(uchar Addr, ushort Val);
    void CheckExistingCOMport();
    void WriteByte(uchar Addr, uchar Val);
    QByteArray ShowDECString(QByteArray ss);
    QByteArray ShowSTRString(QByteArray ss);
    void ShowMaximums();
    void ShowStatusen();
    void ShowTimes();
    QString MakeStringFromDWord(uint DWo);
    ushort CalcCRC16(QString sss);//06-04-2020 sss - строка байтов с пробелами
    void LedRxOFF();
    void LedRxON();
    void LedTxOFF();
    void SendAllMaximums(uchar Comm, uchar Addr);
    bool prepSend();
    QString osVersion();

public slots:
    void slotMW();
    QString code(QString in, QString key);

private slots:

   void onTrayIconActivated( QSystemTrayIcon::ActivationReason reason );//в трей
   void onShowMessageInTray(QString ss="");//в трей
   void slotButtonClicked();//все кнопки
   void BitBtnClicked();//только кнопки закрывающие окна
   void slotMenuClicked();//все менюшки
   void handleError(QSerialPort::SerialPortError error);
   void MyPortRxChar();//ждёт приёма

   //void mailSent(QString);

   void TimerOFFcomputerTimer(); //Слот для обновления выключить комп
   void ClearStatusBarTimerTimer(); //ставить время сообщения статус бара
   void DeadHendTimerTimer();
   void ForEnabledSendEmailTimerTimer();
   void GiveAllParametersTimerTimer();
   void TimerViewValuesTimer();
   void AsquisionTimerTimer();
   void CheckPassTimerTimer();
   void TimerForAutoConnectionTimer();
   void TimerAlphaUPTimer();
   void TimerAlphaTestTimer();
   void CheckFirstPortTimerTimer();
   void Timer1Timer();
   void Timer2Timer();
   void TimerDeleteMessagesTrayTimer();
   //void ForServiceDateTimerTimer();

    void on_action_15_triggered();
    void closeMainWindow();

    void on_rabu1_pressed();

    void on_rabu2_pressed();

    void on_rabu3_pressed();

    void on_edAskAddress_returnPressed();


    void Rb_1_1Click();

    void Rb_2_1Click();

    void Rb_3_1Click();

    void Rb_4_1Click();

protected:
    bool eventFilter(QObject *obj, QEvent *event);
    virtual void changeEvent(QEvent* event);
    //virtual void mousePressEvent(QMouseEvent* events);
    //virtual void mouseMoveEvent(QMouseEvent* events);


private:
    Ui::MainWindow *ui;
    QSystemTrayIcon* m_trayIcon;
    QPoint drag_pos_;
    Dialog *settings;
    Smtp *smtp;
    QSerialPort *serial;
    QString buffer;
    QTimer *TimerOFFcomputer;
    QTimer *ClearStatusBarTimer;
    QTimer *DeadHendTimer;
    QTimer *ForEnabledSendEmailTimer;
    QTimer *GiveAllParametersTimer;
    QTimer *TimerViewValues;
    QTimer *AsquisionTimer;
    QTimer *CheckPassTimer;
    QTimer *TimerForAutoConnection;
    QTimer *TimerAlphaUP;
    QTimer *TimerAlphaTest;
    QTimer *CheckFirstPortTimer;
    QTimer *Timer1;
    QTimer *Timer2;
    QTimer *TimerDeleteMessagesTray;
    //QTimer *ForServiceDateTimer;
};
#endif // MAINWINDOW_H
