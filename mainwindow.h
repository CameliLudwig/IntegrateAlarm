#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFile>
#include <QStyleFactory>
#include <QDir>
#include <QTimer>
#include <QDebug>
#include <QDateTime>
#include <QFrame>
#include <QDesktopServices>
#include <QUrl>

#include "radarboard.h"
#include "laserwarning.h"
#include "stm32modbusclient.h"
#include "digitaliocontroller.h"
#include "pdfreportgenerator.h"
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // 测试模式枚举
    enum TestMode {
        ModeLaser,   // 激光告警测试 — 隐藏 groupBox_2（雷达告警前端）
        ModeRadar    // 雷达告警测试 — 隐藏 groupBox（激光告警前端）
    };

    MainWindow(TestMode mode, QWidget *parent = nullptr);
    ~MainWindow();

    // 关闭所有串口设备（返回前必须调用，否则再次打开会失败）
    void closeAllDevices();

    // 生成并保存会话PDF报告，返回PDF文件路径
    QString generateSessionPDF();

    // 生成 ReportRow 列表（供综合报告使用）
    QList<ReportRow> collectReportRows() const;

    // 获取会话信息
    QString sessionStartTime() const { return m_sessionStartTime.toString("yyyy-MM-dd hh:mm:ss"); }
    QString sessionEndTime() const { return m_sessionEndTime.toString("yyyy-MM-dd hh:mm:ss"); }
    QString testModeName() const { return m_testModeName; }

    // 获取当前用户（从外部设置）
    void setCurrentUser(const QString &user) { m_currentUser = user; }
    QString currentUser() const { return m_currentUser; }

    // 设置被检产品信息（登录界面填写，写进 PDF 报告）
    void setProduceInfo(const QString &name, const QString &num)
    {
        m_produceName = name;
        m_produceNum  = num;
    }

signals:
    void requestReturnToLogin();

private slots:
    //返回
    void on_pushButton_close_clicked();


    // 对应 amplitudesReceived 信号
    void onAmplitudesReceived(quint16 ch1, quint16 ch2, quint8 status);

    // 对应 rawFrameReceived 信号
    void onRawFrameReceived(const QByteArray &frame);

    // 对应 errorOccurred 信号
    void onSerialError(const QString &msg);
    //自检
    void on_pushButton_RadarSelfTest_clicked();
    //自检结果
    void SelfInspectionResults(SelfCheckResult res);
    // 处理脉冲激光告警
    void PulseResults(PulseWarningData data);
    //处理驾束激光告警
    void DrivingHarnessResults(BeamWarningData data);
    //架束激光清空
    void on_pushButton_DrivingHarnessClear_clicked();
    //脉冲激光清空
    void on_pushButton_PulseClear_clicked();

    void on_pushButton_RadarClear_clicked();

private:
    void logEvent(const QString &event);
    QList<ReportRow> collectLaserRows() const;
    QList<ReportRow> collectRadarRows() const;

    Ui::MainWindow *ui;
    TestBoardSerial m_serial;
    LaserWarning *m_laser;
    Stm32ModbusClient m_modbusClient;
    DigitalIOController *m_ioController;

    // 生成详细结果HTML（用于PDF报告）
    QString generateLaserResultHTML() const;
    QString generateRadarResultHTML() const;

    // 会话日志与报告
    QString m_testModeName;
    QString m_currentUser;
    QString m_produceName;   // 产品名称（登录界面填写）
    QString m_produceNum;    // 产品编号（登录界面填写）
    QDateTime m_sessionStartTime;
    QDateTime m_sessionEndTime;
    QStringList m_eventLog;
    QStringList m_resultSummary;

    // ======= 激光告警结构化结果 =======
    // 自检
    bool m_selfCheckDone = false;
    bool m_selfCh1Ok = false, m_selfCh2Ok = false, m_selfCh3Ok = false;

    // 架束激光告警事件
    struct BeamEvent {
        QDateTime time;
        bool ch1, ch2, ch3;
        int maxFreqKhz;
    };
    QList<BeamEvent> m_beamEvents;

    // 脉冲激光告警事件
    struct PulseEvent {
        QDateTime time;
        bool ch1, ch2, ch3;
        quint16 laserParam;
    };
    QList<PulseEvent> m_pulseEvents;

    // ======= 雷达告警结构化结果 =======
    // 自检
    bool m_radarSelfTestOk = false;
    qint16 m_radarCh1Base = 0;
    qint16 m_radarCh2Base = 0;
    bool m_radarChFlag = false;

    // 通道状态记录
    struct RadarStatusRecord {
        QDateTime time;
        QString ch1Status;  // "NULL" 或 "告警"
        QString ch2Status;
    };
    QList<RadarStatusRecord> m_radarRecords;

    // 最终状态（关闭时）
    QString m_finalCh1Status;
    QString m_finalCh2Status;
private:
    QFrame* m_bgFrame = nullptr;
    void onTestModeSelected(TestMode mode);
    bool eventFilter(QObject *obj, QEvent *event);
};
#endif // MAINWINDOW_H
