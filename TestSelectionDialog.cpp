#include "TestSelectionDialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QGraphicsDropShadowEffect>
#include <QFont>
#include <QDebug>

TestSelectionDialog::TestSelectionDialog(const QString &userName, QWidget *parent)
    : QDialog(parent)
    , m_selectedMode(ModeNone)
    , m_userName(userName)
{
    setupUI();
    applyStyle();
}

TestSelectionDialog::~TestSelectionDialog()
{
}

void TestSelectionDialog::setupUI()
{
    // 全屏无边框
    setWindowFlags(Qt::FramelessWindowHint | Qt::Window);
    setWindowState(Qt::WindowFullScreen);
    setObjectName("TestSelectionDialog");

    // 字体
    {
        QFont f = this->font();
        f.setPointSize(12);
#ifdef Q_OS_WIN
        f.setFamily(QStringLiteral("Microsoft YaHei UI"));
#endif
        this->setFont(f);
    }

    // 外层布局：居中面板
    QVBoxLayout *outerLayout = new QVBoxLayout(this);
    outerLayout->setAlignment(Qt::AlignCenter);

    // 卡片面板
    m_panelFrame = new QFrame(this);
    m_panelFrame->setObjectName("panelFrame");
    m_panelFrame->setFixedSize(700, 520);

    QVBoxLayout *panelLayout = new QVBoxLayout(m_panelFrame);
    panelLayout->setAlignment(Qt::AlignCenter);
    panelLayout->setSpacing(16);
    panelLayout->setContentsMargins(40, 40, 40, 40);

    // 图标/标题
    m_titleLabel = new QLabel(QString::fromUtf8("\xe2\x9a\xa1 综合告警装置检测设备"), this);
    m_titleLabel->setObjectName("title");
    m_titleLabel->setAlignment(Qt::AlignCenter);

    // 用户信息
    m_userLabel = new QLabel(QString::fromUtf8("当前用户：%1").arg(m_userName), this);
    m_userLabel->setObjectName("userLabel");
    m_userLabel->setAlignment(Qt::AlignCenter);

    // 分隔提示
    m_subtitleLabel = new QLabel(QString::fromUtf8("请选择测试项目"), this);
    m_subtitleLabel->setObjectName("subtitleLabel");
    m_subtitleLabel->setAlignment(Qt::AlignCenter);

    // 按钮容器
    QVBoxLayout *buttonLayout = new QVBoxLayout();
    buttonLayout->setSpacing(20);
    buttonLayout->setContentsMargins(30, 10, 30, 10);

    // 激光告警测试按钮
    m_laserButton = new QPushButton(QString::fromUtf8("\xf0\x9f\x94\xa6 激光告警测试"), this);
    m_laserButton->setObjectName("laserButton");
    m_laserButton->setMinimumHeight(70);
    m_laserButton->setCursor(Qt::PointingHandCursor);

    // 雷达告警测试按钮
    m_radarButton = new QPushButton(QString::fromUtf8("\xf0\x9f\x93\xa1 雷达告警测试"), this);
    m_radarButton->setObjectName("radarButton");
    m_radarButton->setMinimumHeight(70);
    m_radarButton->setCursor(Qt::PointingHandCursor);

    buttonLayout->addWidget(m_laserButton);
    buttonLayout->addWidget(m_radarButton);

    // 返回按钮
    QHBoxLayout *bottomLayout = new QHBoxLayout();
    bottomLayout->setContentsMargins(30, 10, 30, 0);
    m_returnButton = new QPushButton(QString::fromUtf8("\xe2\x86\xa9 返回登录"), this);
    m_returnButton->setObjectName("returnButton");
    m_returnButton->setMinimumHeight(45);
    m_returnButton->setFixedWidth(200);
    m_returnButton->setCursor(Qt::PointingHandCursor);
    bottomLayout->addStretch();
    bottomLayout->addWidget(m_returnButton);
    bottomLayout->addStretch();

    // 组装
    panelLayout->addSpacing(10);
    panelLayout->addWidget(m_titleLabel);
    panelLayout->addSpacing(5);
    panelLayout->addWidget(m_userLabel);
    panelLayout->addSpacing(5);
    panelLayout->addWidget(m_subtitleLabel);
    panelLayout->addSpacing(20);
    panelLayout->addLayout(buttonLayout);
    panelLayout->addSpacing(10);
    panelLayout->addLayout(bottomLayout);
    panelLayout->addSpacing(10);

    outerLayout->addWidget(m_panelFrame);

    // 信号连接
    connect(m_laserButton,  &QPushButton::clicked, this, &TestSelectionDialog::onLaserClicked);
    connect(m_radarButton,  &QPushButton::clicked, this, &TestSelectionDialog::onRadarClicked);
    connect(m_returnButton, &QPushButton::clicked, this, &TestSelectionDialog::onReturnClicked);

    // 卡片阴影
    if (auto *shadow = new QGraphicsDropShadowEffect(this)) {
        shadow->setBlurRadius(40);
        shadow->setOffset(0, 10);
        shadow->setColor(QColor(0, 0, 0, 80));
        m_panelFrame->setGraphicsEffect(shadow);
    }
}

void TestSelectionDialog::applyStyle()
{
    this->setStyleSheet(R"(
        /* 全局背景：图片 */
        QDialog#TestSelectionDialog {
            border-image: url(:/13.png);
        }

        /* 中间卡片 */
        #panelFrame {
            background-color: rgba(255, 255, 255, 0.96);
            border-radius: 16px;
        }

        /* 标题 */
        #title {
            color: #0f2027;
            font-size: 28px;
            font-weight: bold;
            letter-spacing: 2px;
            background: transparent;
        }

        /* 用户名 */
        #userLabel {
            color: #555;
            font-size: 16px;
            background: transparent;
            font-weight: normal;
        }

        /* 子标题 */
        #subtitleLabel {
            color: #888;
            font-size: 18px;
            background: transparent;
            font-weight: normal;
            letter-spacing: 1px;
        }

        /* 激光告警按钮 — 蓝色调 */
        #laserButton {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                                        stop:0 #1E88E5, stop:1 #42A5F5);
            color: white;
            border: none;
            border-radius: 12px;
            font-size: 22px;
            font-weight: bold;
            letter-spacing: 2px;
        }
        #laserButton:hover {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                                        stop:0 #1565C0, stop:1 #1E88E5);
        }
        #laserButton:pressed {
            background: #0D47A1;
            padding-top: 4px;
        }

        /* 雷达告警按钮 — 绿色调 */
        #radarButton {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                                        stop:0 #2E7D32, stop:1 #43A047);
            color: white;
            border: none;
            border-radius: 12px;
            font-size: 22px;
            font-weight: bold;
            letter-spacing: 2px;
        }
        #radarButton:hover {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                                        stop:0 #1B5E20, stop:1 #2E7D32);
        }
        #radarButton:pressed {
            background: #1B5E20;
            padding-top: 4px;
        }

        /* 返回按钮 */
        #returnButton {
            background: rgba(0, 0, 0, 0.08);
            color: #666;
            border: 1px solid #ddd;
            border-radius: 8px;
            font-size: 15px;
            font-weight: bold;
        }
        #returnButton:hover {
            background: rgba(0, 0, 0, 0.15);
            color: #333;
        }
        #returnButton:pressed {
            background: rgba(0, 0, 0, 0.25);
        }
    )");
}

void TestSelectionDialog::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        return; // 拦截 ESC，防止意外退出
    }
    QDialog::keyPressEvent(event);
}

void TestSelectionDialog::onLaserClicked()
{
    qDebug() << "[TestSelection] ========== 用户点击了「激光告警测试」==========";
    m_selectedMode = ModeLaser;
    emit testModeSelected(ModeLaser);
    accept();
}

void TestSelectionDialog::onRadarClicked()
{
    qDebug() << "[TestSelection] ========== 用户点击了「雷达告警测试」==========";
    m_selectedMode = ModeRadar;
    emit testModeSelected(ModeRadar);
    accept();
}

void TestSelectionDialog::onReturnClicked()
{
    qDebug() << "[TestSelection] 用户点击了「返回登录」";
    m_selectedMode = ModeNone;
    emit requestReturnToLogin();
    reject();
}
