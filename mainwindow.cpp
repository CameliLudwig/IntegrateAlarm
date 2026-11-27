#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QApplication>
#include <QDir>
#include <QFileDialog>
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>

MainWindow::MainWindow(TestMode mode, QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), m_serial("COM4")
{
    ui->setupUi(this);

    // ===========动态创建底层背景Frame============
    // ===========动态创建底层背景Frame============
    m_bgFrame = new QFrame(ui->centralwidget);
    m_bgFrame->setObjectName("bgFrame");
    // 关键：开启样式渲染（很多Qt5.12版本不加这行，background-image偶尔失效）
    m_bgFrame->setAttribute(Qt::WA_StyledBackground, true);
    m_bgFrame->lower(); // 放到最底层

    // 安装事件过滤器监听窗口大小变化
    this->installEventFilter(this);

    // ----------------【修复：根据传入mode直接初始化对应背景】----------------
    QString initImgPath;
    if (mode == ModeLaser)
    {
        initImgPath = ":/alarm.png";
        m_testModeName = QString::fromUtf8("激光告警测试");
        ui->groupBox_2->setVisible(false);
        qDebug() << "[MainWindow] ========== 进入「激光告警测试」模式 ==========";
    }
    else
    {
        initImgPath = ":/alarm.png";
        m_testModeName = QString::fromUtf8("雷达告警测试");
        ui->groupBox->setVisible(false);
        qDebug() << "[MainWindow] ========== 进入「雷达告警测试」模式 ==========";
    }

    // 初始化背景样式
    m_bgFrame->setStyleSheet(QString(R"(
           QFrame#bgFrame{
               background-color: #ffffff;    /* 重点！黑色替换为和图片匹配的深蓝底色，消除突兀黑边 */
               background-image: url(%1);
               background-repeat: no-repeat;
               background-position: left bottom;   /* 重点：左下角 */
               background-size: contain;          /* 重点：保持原图比例，不拉伸裁剪 */
               border:none;
           }
       )")
                                 .arg(initImgPath));
    // ----------------以上为更改背景----------------

    // 初始化会话日志
    m_sessionStartTime = QDateTime::currentDateTime();
    m_sessionEndTime = m_sessionStartTime;
    m_finalCh1Status = "NULL";
    m_finalCh2Status = "NULL";

    // 根据测试模式隐藏对应的 groupBox
    if (mode == ModeLaser)
    {
        m_testModeName = QString::fromUtf8("激光告警测试");
        ui->groupBox_2->setVisible(false);
        qDebug() << "[MainWindow] ========== 进入「激光告警测试」模式 ==========";
        qDebug() << "[MainWindow] 隐藏 groupBox_2（雷达告警前端），显示 groupBox（激光告警前端）";
    }
    else
    {
        m_testModeName = QString::fromUtf8("雷达告警测试");
        ui->groupBox->setVisible(false);
        qDebug() << "[MainWindow] ========== 进入「雷达告警测试」模式 ==========";
        qDebug() << "[MainWindow] 隐藏 groupBox（激光告警前端），显示 groupBox_2（雷达告警前端）";
    }

    // 记录会话开始
    logEvent(QString::fromUtf8("========== %1 会话开始 ==========").arg(m_testModeName));
    logEvent(QString::fromUtf8("当前用户：%1").arg(m_currentUser));

    // 设置ui样式
    QFile *styleFile;
    styleFile = new QFile(":/style.qss", this);         // 获取资源文件的对象
    styleFile->open(QFile::ReadOnly);                   // 只读模式
    QString styleSheet = QString(styleFile->readAll()); // 读出的数据转成字符串
    this->setStyleSheet(styleSheet);
    styleFile->close(); // 最后关闭这个文件

    ui->lineEdit_RadarWarningStatus1->setReadOnly(true);
    ui->lineEdit_RadarWarningStatus2->setReadOnly(true);

    // this->showMaximized();
    QTimer::singleShot(0, this, [=]()
                       {
           this->showMaximized();
           //最大化完成后立刻刷新Frame尺寸
           m_bgFrame->setGeometry(ui->centralwidget->rect()); });
    setWindowTitle("15综合告警装置检测设备");

    // 使用传统的信号槽连接方式 (Sender, Signal, Receiver, Slot)
    QObject::connect(&m_serial, &TestBoardSerial::amplitudesReceived,
                     this, &MainWindow::onAmplitudesReceived);

    QObject::connect(&m_serial, &TestBoardSerial::rawFrameReceived,
                     this, &MainWindow::onRawFrameReceived);

    QObject::connect(&m_serial, &TestBoardSerial::errorOccurred,
                     this, &MainWindow::onSerialError);

    // 打开串口的逻辑保持不变
    logEvent(QString::fromUtf8("正在打开雷达串口 COM4..."));
    qDebug() << "[MainWindow] 正在打开雷达串口 COM4...";
    if (!m_serial.open())
    {
        logEvent(QString::fromUtf8("[失败] 雷达串口 COM4 打开失败!"));
        qWarning() << "[MainWindow] 雷达串口 COM4 打开失败!";
    }
    else
    {
        logEvent(QString::fromUtf8("[成功] 雷达串口 COM4 打开成功"));
        qDebug() << "[MainWindow] 雷达串口 COM4 打开成功";
    }

    m_laser = new LaserWarning(this);

    // 1. 关联自检结果
    connect(m_laser, &LaserWarning::selfCheckResultReceived, this, &MainWindow::SelfInspectionResults);

    // 2. 关联脉冲激光告警
    connect(m_laser, &LaserWarning::pulseWarningReceived, this, &MainWindow::PulseResults);

    // 3. 关联驾束激光告警
    connect(m_laser, &LaserWarning::beamWarningReceived, this, &MainWindow::DrivingHarnessResults);

    // 连接设备
    logEvent(QString::fromUtf8("正在打开激光告警串口 COM2..."));
    qDebug() << "[MainWindow] 正在打开激光告警串口 COM2...";
    bool laserOk = m_laser->connectDevice("COM2");
    logEvent(QString::fromUtf8(laserOk ? "[成功] 激光告警串口 COM2 连接成功" : "[失败] 激光告警串口 COM2 连接失败"));
    qDebug() << "[MainWindow] LaserWarning 连接 COM2 结果:" << (laserOk ? "成功" : "失败");

    logEvent(QString::fromUtf8("正在打开 MODBUS 串口 COM10..."));
    qDebug() << "[MainWindow] 正在打开 MODBUS 串口 COM10...";
    m_modbusClient.setPortName("COM10");
    m_modbusClient.setBaudRate(QSerialPort::Baud9600);
    m_modbusClient.setSlaveAddress(0x01);
    if (!m_modbusClient.open())
    {
        logEvent(QString::fromUtf8("[失败] MODBUS COM10 打开失败!"));
        qWarning() << "[MainWindow] MODBUS COM10 打开失败!";
    }
    else
    {
        logEvent(QString::fromUtf8("[成功] MODBUS COM10 打开成功"));
        qDebug() << "[MainWindow] MODBUS COM10 打开成功";
    }
    m_ioController = new DigitalIOController(m_modbusClient, this);
    // 切换告警模式
    logEvent(QString::fromUtf8("切换数字IO为告警模式"));
    qDebug() << "[MainWindow] 切换数字IO为告警模式...";
    m_ioController->setAlarmMode();
    logEvent(QString::fromUtf8("MainWindow 初始化完成，等待测试操作..."));
    qDebug() << "[MainWindow] MainWindow 初始化完成";

    ui->lineEdit_RadarSelfTest->hide();
    ui->lineEdit_SelfCheckingRecive->hide();

    connect(ui->toolButton_report, &QToolButton::clicked, this, [this](){
        const QString reportDir = QApplication::applicationDirPath() + "/reports";
        QDir().mkpath(reportDir);   // 目录不存在时先建出来，避免对话框打开失败

        // 1) 弹窗选择报告：只在 reports 目录下、只显示 *.pdf
        const QString pdfPath = QFileDialog::getOpenFileName(
            this,
            tr("选择要查看的检测报告"),
            reportDir,
            tr("PDF 报告 (*.pdf)"));

        if (pdfPath.isEmpty())
            return;                 // 用户点了取消

        // 2) 用系统默认程序打开选中的 PDF
        if (!QDesktopServices::openUrl(QUrl::fromLocalFile(pdfPath))) {
            QMessageBox::warning(this, tr("提示"),
                                 tr("无法打开该 PDF 文件：\n%1").arg(pdfPath));
        }
    });
}

MainWindow::~MainWindow()
{
    qDebug() << "[MainWindow] 析构 MainWindow";
    delete ui;
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == this && event->type() == QEvent::Resize)
    {
        if (m_bgFrame)
        {
            // 窗口拉伸实时同步Frame大小
            m_bgFrame->setGeometry(ui->centralwidget->rect());
            m_bgFrame->update();
        }
    }
    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::onTestModeSelected(MainWindow::TestMode mode)
{
    QString imgPath;
    if (mode == ModeLaser)
    {
        imgPath = ":/12.png";
        ui->groupBox->setVisible(true);
        ui->groupBox_2->setVisible(false);
    }
    else if (mode == ModeRadar)
    {
        imgPath = ":/13.png";
        ui->groupBox->setVisible(false);
        ui->groupBox_2->setVisible(true);
    }

    // 动态更换背景图
    QString qss = QString(R"(
        QFrame#bgFrame{
            background-color: transparent;
            background-image: url(%1);
            background-repeat: no-repeat;
            background-position: center;
            background-size: cover;
            border:none;
        }
    )")
                      .arg(imgPath);

    m_bgFrame->setStyleSheet(qss);
}

void MainWindow::logEvent(const QString &event)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString entry = QString("[%1] %2").arg(timestamp, event);
    m_eventLog.append(entry);
}

QString MainWindow::generateSessionPDF()
{
    QString reportDir = QApplication::applicationDirPath() + "/reports";
    QDir().mkpath(reportDir);

    QString timestamp = m_sessionStartTime.toString("yyyyMMdd_hhmmss");
    QString fileName = QString("%1/%2_%3_%4.pdf")
                           .arg(reportDir)
                           .arg(timestamp)
                           .arg(m_testModeName)
                           .arg(m_currentUser);

    qDebug() << "[MainWindow] 正在生成会话PDF报告:" << fileName;

    PDFReportGenerator generator;
    generator.setCompanyInfo(QString::fromUtf8("中国人民解放军第二七六五厂"));
    generator.setReportTitle(QString::fromUtf8("综合告警检测设备  检测报告"));
    generator.setDeviceName(QString::fromUtf8("15综合告警装置"));
    generator.setPartNumber(QString(""));
    generator.setProduceName(m_produceName);
    generator.setProduceNum(m_produceNum);
    generator.setInspector(m_currentUser);
    generator.setTestDate(m_sessionStartTime.toString("yyyy-MM-dd"));

    // 收集 ReportRow
    QList<ReportRow> rows = collectReportRows();
    for (const auto &r : rows)
        generator.addReportRow(r);

    bool ok = generator.generateFormalReport(fileName);
    if (ok)
    {
        logEvent(QString::fromUtf8("[完成] PDF报告已保存: %1").arg(fileName));
        qDebug() << "[MainWindow] PDF报告生成成功:" << fileName;
    }
    else
    {
        logEvent(QString::fromUtf8("[错误] PDF报告生成失败!"));
        qWarning() << "[MainWindow] PDF报告生成失败!";
    }

    return ok ? fileName : QString();
}

QList<ReportRow> MainWindow::collectReportRows() const
{
    if (m_testModeName.contains(QString::fromUtf8("激光")))
        return collectLaserRows();
    else
        return collectRadarRows();
}

QList<ReportRow> MainWindow::collectLaserRows() const
{
    QList<ReportRow> rows;

    // ===== 自检结果 =====
    if (m_selfCheckDone)
    {
        rows.append(ReportRow(
            QString::fromUtf8("自检测试-通道1"),
            QString(""),
            m_selfCh1Ok ? QString::fromUtf8("指示灯已点亮") : QString::fromUtf8("指示灯未点亮"),
            m_selfCh1Ok ? QString::fromUtf8("合格") : QString::fromUtf8("不合格")));
        rows.append(ReportRow(
            QString::fromUtf8("自检测试-通道2"),
            QString(""),
            m_selfCh2Ok ? QString::fromUtf8("指示灯已点亮") : QString::fromUtf8("指示灯未点亮"),
            m_selfCh2Ok ? QString::fromUtf8("合格") : QString::fromUtf8("不合格")));
        rows.append(ReportRow(
            QString::fromUtf8("自检测试-通道3"),
            QString(""),
            m_selfCh3Ok ? QString::fromUtf8("指示灯已点亮") : QString::fromUtf8("指示灯未点亮"),
            m_selfCh3Ok ? QString::fromUtf8("合格") : QString::fromUtf8("不合格")));
    }
    else
    {
        rows.append(ReportRow(QString::fromUtf8("自检测试"), QString(""),
                              QString::fromUtf8("未执行自检"), QString::fromUtf8("不合格")));
    }

    // ===== 架束激光告警：告警=合格，未告警=不合格 =====
    if (m_beamEvents.isEmpty())
    {
        rows.append(ReportRow(QString::fromUtf8("架束激光告警"), QString(""),
                              QString::fromUtf8("未触发告警"), QString::fromUtf8("不合格")));
    }
    else
    {
        for (int i = 0; i < m_beamEvents.size(); ++i)
        {
            const BeamEvent &e = m_beamEvents[i];
            QString channels;
            if (e.ch1)
                channels += "CH1 ";
            if (e.ch2)
                channels += "CH2 ";
            if (e.ch3)
                channels += "CH3 ";
            rows.append(ReportRow(
                QString::fromUtf8("架束激光告警 #%1").arg(i + 1),
                QString(""),
                QString::fromUtf8("触发通道: %1 | 频率: %2 kHz").arg(channels.trimmed()).arg(e.maxFreqKhz),
                QString::fromUtf8("合格")));
        }
    }

    // ===== 脉冲激光告警：告警=合格，未告警=不合格 =====
    if (m_pulseEvents.isEmpty())
    {
        rows.append(ReportRow(QString::fromUtf8("脉冲激光告警"), QString(""),
                              QString::fromUtf8("未触发告警"), QString::fromUtf8("不合格")));
    }
    else
    {
        for (int i = 0; i < m_pulseEvents.size(); ++i)
        {
            const PulseEvent &e = m_pulseEvents[i];
            QString channels;
            if (e.ch1)
                channels += "CH1 ";
            if (e.ch2)
                channels += "CH2 ";
            if (e.ch3)
                channels += "CH3 ";
            rows.append(ReportRow(
                QString::fromUtf8("脉冲激光告警 #%1").arg(i + 1),
                QString(""),
                QString::fromUtf8("触发通道: %1 | 参数: 0x%2")
                    .arg(channels.trimmed())
                    .arg(e.laserParam, 4, 16, QLatin1Char('0')),
                QString::fromUtf8("合格")));
        }
    }

    return rows;
}

QList<ReportRow> MainWindow::collectRadarRows() const
{
    QList<ReportRow> rows;

    // ===== 雷达自检 =====
    rows.append(ReportRow(
        QString::fromUtf8("接收机自检"),
        QString(""),
        m_radarSelfTestOk ? QString::fromUtf8("自检正常 (Status=0x11)") : QString::fromUtf8("未检测到自检正常状态"),
        m_radarSelfTestOk ? QString::fromUtf8("合格") : QString::fromUtf8("不合格")));

    // ===== 通道状态 =====
    rows.append(ReportRow(
        QString::fromUtf8("接收模块-通道1"),
        QString(""),
        m_finalCh1Status == "告警" ? QString::fromUtf8("检测到告警信号") : QString::fromUtf8("未检测到告警"),
        m_finalCh1Status == "告警" ? QString::fromUtf8("合格") : QString::fromUtf8("不合格")));

    rows.append(ReportRow(
        QString::fromUtf8("接收模块-通道2"),
        QString(""),
        m_finalCh2Status == "告警" ? QString::fromUtf8("检测到告警信号") : QString::fromUtf8("未检测到告警"),
        m_finalCh2Status == "告警" ? QString::fromUtf8("合格") : QString::fromUtf8("不合格")));

    return rows;
}

void MainWindow::closeAllDevices()
{
    // 记录会话结束时间，捕获最终状态
    m_sessionEndTime = QDateTime::currentDateTime();
    m_finalCh1Status = ui->lineEdit_RadarWarningStatus1->text().isEmpty() ? "NULL" : ui->lineEdit_RadarWarningStatus1->text();
    m_finalCh2Status = ui->lineEdit_RadarWarningStatus2->text().isEmpty() ? "NULL" : ui->lineEdit_RadarWarningStatus2->text();

    logEvent(QString::fromUtf8("========== %1 会话结束 ==========").arg(m_testModeName));
    logEvent(QString::fromUtf8("会话持续时长: %1 秒").arg(m_sessionStartTime.secsTo(m_sessionEndTime)));

    qDebug() << "[MainWindow] ========== 开始关闭所有串口设备 ==========";

    // 1. 关闭雷达串口
    logEvent(QString::fromUtf8("关闭雷达串口..."));
    qDebug() << "[MainWindow] 关闭雷达串口...";
    m_serial.close();
    logEvent(QString::fromUtf8("雷达串口已关闭"));
    qDebug() << "[MainWindow] 雷达串口已关闭，isOpen =" << m_serial.isOpen();

    // 2. 关闭激光告警串口
    if (m_laser)
    {
        logEvent(QString::fromUtf8("关闭激光告警串口..."));
        qDebug() << "[MainWindow] 关闭激光告警串口...";
        m_laser->disconnectDevice();
        logEvent(QString::fromUtf8("激光告警串口已关闭"));
        qDebug() << "[MainWindow] 激光告警串口已关闭";
    }

    // 3. 关闭 MODBUS 串口
    logEvent(QString::fromUtf8("关闭 MODBUS 串口..."));
    qDebug() << "[MainWindow] 关闭 MODBUS 串口...";
    m_modbusClient.close();
    logEvent(QString::fromUtf8("MODBUS 串口已关闭"));
    qDebug() << "[MainWindow] MODBUS 串口已关闭，isOpen =" << m_modbusClient.isOpen();

    qDebug() << "[MainWindow] ========== 所有串口设备已关闭 ==========";
}
// 处理自检结果
void MainWindow::SelfInspectionResults(SelfCheckResult res)
{
    qDebug() << "[MainWindow] SelfInspectionResults 被调用!"
             << "Ch1=" << res.statusCh1
             << "Ch2=" << res.statusCh2
             << "Ch3=" << res.statusCh3;

    QString summary = QString::fromUtf8("自检结果: Ch1=0x%1 Ch2=0x%2 Ch3=0x%3")
                          .arg(res.statusCh1, 2, 16, QLatin1Char('0'))
                          .arg(res.statusCh2, 2, 16, QLatin1Char('0'))
                          .arg(res.statusCh3, 2, 16, QLatin1Char('0'));

    // 假设协议定义 0x01 为正常
    m_selfCheckDone = true;
    if (res.statusCh1 == 0x01)
    {
        m_selfCh1Ok = true;
        qDebug() << "[MainWindow] 设置 lineEdit_SelfCheckingChannel1 = 1";
        ui->lineEdit_SelfCheckingChannel1->setText("1");
    }
    if (res.statusCh2 == 0x01)
    {
        m_selfCh2Ok = true;
        qDebug() << "[MainWindow] 设置 lineEdit_SelfCheckingChannel2 = 1";
        ui->lineEdit_SelfCheckingChannel2->setText("1");
    }
    if (res.statusCh3 == 0x01)
    {
        m_selfCh3Ok = true;
        qDebug() << "[MainWindow] 设置 lineEdit_SelfCheckingChannel3 = 1";
        ui->lineEdit_SelfCheckingChannel3->setText("1");
    }

    logEvent(QString::fromUtf8("[自检完成] CH1=%1 CH2=%2 CH3=%3")
                 .arg(m_selfCh1Ok ? "正常" : "异常")
                 .arg(m_selfCh2Ok ? "正常" : "异常")
                 .arg(m_selfCh3Ok ? "正常" : "异常"));
    m_resultSummary.append(QString::fromUtf8("自检: 通道1=%1  通道2=%2  通道3=%3")
                               .arg(m_selfCh1Ok ? "✓正常" : "✗异常")
                               .arg(m_selfCh2Ok ? "✓正常" : "✗异常")
                               .arg(m_selfCh3Ok ? "✓正常" : "✗异常"));
}

// 处理脉冲激光告警
void MainWindow::PulseResults(PulseWarningData data)
{
    QString activeChannels;
    if (data.flags.ch1_active)
    {
        ui->lineEdit_PulseChannel1->setText("1");
    }
    //    else
    //    {
    //        ui->lineEdit_PulseChannel1->setText("0");
    //    }

    if (data.flags.ch2_active)
    {
        ui->lineEdit_PulseChannel2->setText("1");
    }
    //    else
    //    {
    //        ui->lineEdit_PulseChannel2->setText("0");
    //    }

    if (data.flags.ch3_active)
    {
        ui->lineEdit_PulseChannel3->setText("1");
    }
    //    else
    //    {
    //        ui->lineEdit_PulseChannel3->setText("0");
    //    }
    qDebug() << "检测到脉冲激光!"
             << "触发通道:" << activeChannels
             << "激光参数(2-3字节):" << data.laserParam
             << "保留参数(4字节):" << data.channelParamReserved;

    // 记录结构化脉冲告警事件
    PulseEvent pe;
    pe.time = QDateTime::currentDateTime();
    pe.ch1 = data.flags.ch1_active;
    pe.ch2 = data.flags.ch2_active;
    pe.ch3 = data.flags.ch3_active;
    pe.laserParam = data.laserParam;
    m_pulseEvents.append(pe);

    QString summary = QString::fromUtf8("脉冲激光告警: CH1=%1 CH2=%2 CH3=%3 参数=0x%4")
                          .arg(data.flags.ch1_active ? "触发" : "无")
                          .arg(data.flags.ch2_active ? "触发" : "无")
                          .arg(data.flags.ch3_active ? "触发" : "无")
                          .arg(data.laserParam, 4, 16, QLatin1Char('0'));
    logEvent(QString::fromUtf8("[脉冲激光告警] %1").arg(summary));
    m_resultSummary.append(summary);
}

// 处理驾束激光告警
void MainWindow::DrivingHarnessResults(BeamWarningData data)
{
    qDebug() << "检测到驾束激光! 最高频率:" << data.maxFrequency << "kHz";

    if (data.flags.ch1_active)
    {
        ui->lineEdit_BundleChannel1->setText("1");
    }

    if (data.flags.ch2_active)
    {
        ui->lineEdit_BundleChannel2->setText("1");
    }

    if (data.flags.ch3_active)
    {
        ui->lineEdit_BundleChannel3->setText("1");
    }

    // 记录结构化架束激光告警事件
    BeamEvent be;
    be.time = QDateTime::currentDateTime();
    be.ch1 = data.flags.ch1_active;
    be.ch2 = data.flags.ch2_active;
    be.ch3 = data.flags.ch3_active;
    be.maxFreqKhz = data.maxFrequency;
    m_beamEvents.append(be);

    QString summary = QString::fromUtf8("架束激光告警: CH1=%1 CH2=%2 CH3=%3 频率=%4kHz")
                          .arg(data.flags.ch1_active ? "触发" : "无")
                          .arg(data.flags.ch2_active ? "触发" : "无")
                          .arg(data.flags.ch3_active ? "触发" : "无")
                          .arg(data.maxFrequency);
    logEvent(QString::fromUtf8("[架束激光告警] %1").arg(summary));
    m_resultSummary.append(summary);
}

void MainWindow::on_pushButton_close_clicked()
{
    logEvent(QString::fromUtf8("用户点击了「返回」按钮"));
    qDebug() << "[MainWindow] 用户点击了「返回」按钮";

    // 生成会话PDF报告
    generateSessionPDF();

    closeAllDevices();
    emit requestReturnToLogin();
    this->close();
}
// 1. 处理振幅和状态数据的槽函数
void MainWindow::onAmplitudesReceived(quint16 ch1, quint16 ch2, quint8 status)
{
    qDebug() << "[MainWindow][雷达RX] 收到振幅数据:"
             << "CH1 =" << ch1
             << "CH2 =" << ch2
             << "Status = 0x" << QString("%1").arg(status, 2, 16, QLatin1Char('0')).toUpper();

    if (status == 0x11)
    {
        m_radarSelfTestOk = true;
        ui->lineEdit_RadarSelfTest->setText("1");
        ui->lineEdit_SelfCheckingRecive->setText("1");
        logEvent(QString::fromUtf8("[雷达自检] 状态正常 (0x11)"));
        m_resultSummary.append(QString::fromUtf8("雷达自检: 正常 (Status=0x11)"));
    }
    // else
    // {
    //     m_radarSelfTestOk = false;
    //     ui->lineEdit_RadarSelfTest->setText("0");
    //     ui->lineEdit_SelfCheckingRecive->setText("11");
    //     logEvent(QString::fromUtf8("[雷达自检] 状态异常 (0x%1)").arg(status, 2, 16, QLatin1Char('0')).toUpper());
    //     m_resultSummary.append(QString::fromUtf8("雷达自检: 异常 (Status=0x%1)").arg(status, 2, 16, QLatin1Char('0')).toUpper());
    //     return;
    // }

    // 记录雷达通道状态
    RadarStatusRecord rec;
    rec.time = QDateTime::currentDateTime();

    // if (((ch1 >> 8) & 0xFF) != 0x07)
    // {
    //     ui->lineEdit_RadarWarningStatus1->setText("告警");
    //     rec.ch1Status = "告警";
    //     logEvent(QString::fromUtf8("[雷达告警] 通道1告警! CH1=0x%1").arg(ch1, 4, 16, QLatin1Char('0')));
    //     m_resultSummary.append(QString::fromUtf8("雷达通道1告警: CH1=0x%1").arg(ch1, 4, 16, QLatin1Char('0')));
    // }
    // else
    // {
    //     rec.ch1Status = "NULL";
    // }

    // if (((ch2 >> 8) & 0xFF) != 0x07)
    // {
    //     ui->lineEdit_RadarWarningStatus2->setText("告警");
    //     rec.ch2Status = "告警";
    //     logEvent(QString::fromUtf8("[雷达告警] 通道2告警! CH2=0x%1").arg(ch2, 4, 16, QLatin1Char('0')));
    //     m_resultSummary.append(QString::fromUtf8("雷达通道2告警: CH2=0x%1").arg(ch2, 4, 16, QLatin1Char('0')));
    // }
    // else
    // {
    //     rec.ch2Status = "NULL";
    // }

    if (!m_radarChFlag)
    {
        m_radarCh1Base = ch1;
        m_radarCh2Base = ch2;
    }

    if (qAbs(m_radarCh1Base - ch1) >= 16)
    {
        ui->lineEdit_RadarWarningStatus1->setText("告警");
        rec.ch1Status = "告警";
        logEvent(QString::fromUtf8("[雷达告警] 通道1状态变化! CH1=0x%1").arg(ch1, 4, 16, QLatin1Char('0')));
        m_resultSummary.append(QString::fromUtf8("雷达通道1状态变化: CH1=0x%1").arg(ch1, 4, 16, QLatin1Char('0')));
    }
    else
    {
        rec.ch1Status = "NULL";
    }

    if (qAbs(m_radarCh2Base - ch2) >= 16)
    {
        ui->lineEdit_RadarWarningStatus2->setText("告警");
        rec.ch2Status = "告警";
        logEvent(QString::fromUtf8("[雷达告警] 通道2状态变化! CH2=0x%1").arg(ch2, 4, 16, QLatin1Char('0')));
        m_resultSummary.append(QString::fromUtf8("雷达通道2状态变化: CH2=0x%1").arg(ch2, 4, 16, QLatin1Char('0')));
    }
    else
    {
        rec.ch2Status = "NULL";
    }

    // 更新雷达通道状态变量
    m_radarChFlag = true;

    m_radarRecords.append(rec);
}

// 2. 处理原始帧数据的槽函数
void MainWindow::onRawFrameReceived(const QByteArray &frame)
{
    qDebug() << "[MainWindow][雷达RX] 原始帧:" << frame.toHex(' ').toUpper();
}

// 3. 处理错误的槽函数
void MainWindow::onSerialError(const QString &msg)
{
    qWarning() << "[MainWindow][串口错误]" << msg;
}

// 雷达告警自检
void MainWindow::on_pushButton_RadarSelfTest_clicked()
{
    logEvent(QString::fromUtf8("用户点击了「启动自检」按钮"));
    qDebug() << "[MainWindow] ========== 用户点击了「启动自检」按钮 ==========";
    // 发送自检
    m_laser->sendSelfCheckCommand();
    logEvent(QString::fromUtf8("自检命令已通过串口发送"));
    qDebug() << "[MainWindow] 自检命令已发送";
}
// 架束激光清空
void MainWindow::on_pushButton_DrivingHarnessClear_clicked()
{
    logEvent(QString::fromUtf8("用户清空了架束激光告警信息"));
    qDebug() << "[MainWindow] 用户点击了「清空」- 架束激光告警信息";
    ui->lineEdit_BundleChannel1->clear();
    ui->lineEdit_BundleChannel2->clear();
    ui->lineEdit_BundleChannel3->clear();
}
// 脉冲激光清空
void MainWindow::on_pushButton_PulseClear_clicked()
{
    logEvent(QString::fromUtf8("用户清空了脉冲激光告警信息"));
    qDebug() << "[MainWindow] 用户点击了「清空」- 脉冲激光告警信息";
    ui->lineEdit_PulseChannel1->clear();
    ui->lineEdit_PulseChannel2->clear();
    ui->lineEdit_PulseChannel3->clear();
}
// 清空告警
void MainWindow::on_pushButton_RadarClear_clicked()
{
    logEvent(QString::fromUtf8("用户清空了雷达告警状态"));
    qDebug() << "[MainWindow] 用户点击了「清空」- 雷达告警状态";
    ui->lineEdit_RadarWarningStatus1->setText("NULL");
    ui->lineEdit_RadarWarningStatus2->setText("NULL");
}
