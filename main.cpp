//USB5633 2025.12.31 不需要，不写。


#include <QApplication>
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QDir>
#include "UserAdminDialog.h"

// 全局日志文件
static QFile g_logFile;

// 自定义消息处理器：同时输出到控制台和文件
void logMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    // 格式化时间戳
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    QString level;
    switch (type) {
    case QtDebugMsg:    level = "DEBUG"; break;
    case QtInfoMsg:     level = "INFO";  break;
    case QtWarningMsg:  level = "WARN";  break;
    case QtCriticalMsg: level = "CRIT";  break;
    case QtFatalMsg:    level = "FATAL"; break;
    }

    QString line = QString("[%1] [%2] %3\n").arg(timestamp, level, msg);

    // 输出到控制台
    QTextStream cout(stdout);
    cout << line;
    cout.flush();

    // 输出到文件
    if (g_logFile.isOpen()) {
        QTextStream out(&g_logFile);
        out << line;
        out.flush();
    }
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 初始化日志文件
    QString logPath = QApplication::applicationDirPath() + "/app_log.txt";
    g_logFile.setFileName(logPath);
    if (g_logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        qInstallMessageHandler(logMessageHandler);
        qDebug() << "========== 日志开始 ==========";
    }

    UserAdminDialog dlg;
    //dlg.setAppIcon(QIcon(":/icons/device_x.png")); // 可选：设备对应图标
    dlg.show();

    int ret = a.exec();

    // 关闭日志文件
    if (g_logFile.isOpen()) {
        qDebug() << "========== 日志结束 ==========";
        g_logFile.close();
    }

    return ret;
}
