#ifndef TESTSELECTIONDIALOG_H
#define TESTSELECTIONDIALOG_H

#include <QDialog>
#include <QPushButton>
#include <QLabel>
#include <QFrame>

/**
 * TestSelectionDialog
 * - 登录后显示的测试选择界面
 * - 两个大按钮：激光告警测试 / 雷达告警测试
 * - 全屏蓝色科技风，与 UserAdminDialog 风格一致
 */
class TestSelectionDialog : public QDialog
{
    Q_OBJECT
public:
    explicit TestSelectionDialog(const QString &userName, QWidget *parent = nullptr);
    ~TestSelectionDialog();

    enum TestMode {
        ModeNone = 0,
        ModeLaser,   // 激光告警测试
        ModeRadar    // 雷达告警测试
    };

    TestMode selectedMode() const { return m_selectedMode; }

signals:
    void testModeSelected(TestMode mode);
    void requestReturnToLogin();

protected:
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void onLaserClicked();
    void onRadarClicked();
    void onReturnClicked();

private:
    void setupUI();
    void applyStyle();

    TestMode m_selectedMode;
    QString  m_userName;

    // UI 组件
    QFrame     *m_panelFrame;
    QLabel     *m_titleLabel;
    QLabel     *m_userLabel;
    QLabel     *m_subtitleLabel;
    QPushButton *m_laserButton;
    QPushButton *m_radarButton;
    QPushButton *m_returnButton;
};

#endif // TESTSELECTIONDIALOG_H
