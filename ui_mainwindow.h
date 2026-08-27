/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.12.9
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "circlelineedit.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGridLayout *gridLayout_6;
    QVBoxLayout *verticalLayout_3;
    QVBoxLayout *verticalLayout_2;
    QLabel *label_title;
    QSpacerItem *verticalSpacer_2;
    QVBoxLayout *verticalLayout;
    QGroupBox *groupBox;
    QGridLayout *gridLayout_2;
    QGroupBox *groupBox_3;
    QGridLayout *gridLayout;
    QSpacerItem *horizontalSpacer_12;
    QSpacerItem *horizontalSpacer_13;
    QLabel *label_2;
    CircleLineEdit *lineEdit_SelfCheckingChannel3;
    QLabel *label_3;
    QPushButton *pushButton_RadarSelfTest;
    CircleLineEdit *lineEdit_SelfCheckingChannel2;
    QLabel *label;
    CircleLineEdit *lineEdit_SelfCheckingChannel1;
    QGroupBox *groupBox_4;
    QGridLayout *gridLayout_4;
    QLabel *label_4;
    QSpacerItem *horizontalSpacer_9;
    QLabel *label_5;
    CircleLineEdit *lineEdit_BundleChannel2;
    QSpacerItem *horizontalSpacer_8;
    CircleLineEdit *lineEdit_BundleChannel1;
    CircleLineEdit *lineEdit_BundleChannel3;
    QLabel *label_6;
    QPushButton *pushButton_DrivingHarnessClear;
    QGroupBox *groupBox_5;
    QGridLayout *gridLayout_3;
    CircleLineEdit *lineEdit_PulseChannel2;
    CircleLineEdit *lineEdit_PulseChannel1;
    QLabel *label_9;
    QLabel *label_7;
    CircleLineEdit *lineEdit_PulseChannel3;
    QLabel *label_8;
    QSpacerItem *horizontalSpacer_10;
    QSpacerItem *horizontalSpacer_11;
    QPushButton *pushButton_PulseClear;
    QSpacerItem *verticalSpacer_3;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout_5;
    QGroupBox *groupBox_6;
    QGridLayout *gridLayout_9;
    QLabel *label_17;
    CircleLineEdit *lineEdit_RadarSelfTest;
    QSpacerItem *horizontalSpacer_4;
    QSpacerItem *horizontalSpacer_7;
    QLabel *label_18;
    QSpacerItem *horizontalSpacer_5;
    QPushButton *pushButton_RadarClear;
    QGroupBox *groupBox_7;
    QGridLayout *gridLayout_7;
    QLineEdit *lineEdit_RadarWarningStatus1;
    QLabel *label_19;
    QGroupBox *groupBox_8;
    QGridLayout *gridLayout_8;
    QLabel *label_20;
    QLineEdit *lineEdit_RadarWarningStatus2;
    QSpacerItem *horizontalSpacer_6;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton_close;
    QSpacerItem *horizontalSpacer_3;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1220, 715);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        gridLayout_6 = new QGridLayout(centralwidget);
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        label_title = new QLabel(centralwidget);
        label_title->setObjectName(QString::fromUtf8("label_title"));

        verticalLayout_2->addWidget(label_title);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_2);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        groupBox = new QGroupBox(centralwidget);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout_2 = new QGridLayout(groupBox);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        groupBox_3 = new QGroupBox(groupBox);
        groupBox_3->setObjectName(QString::fromUtf8("groupBox_3"));
        gridLayout = new QGridLayout(groupBox_3);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        horizontalSpacer_12 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer_12, 1, 0, 1, 1);

        horizontalSpacer_13 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer_13, 1, 3, 1, 1);

        label_2 = new QLabel(groupBox_3);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        gridLayout->addWidget(label_2, 1, 1, 1, 1);

        lineEdit_SelfCheckingChannel3 = new CircleLineEdit(groupBox_3);
        lineEdit_SelfCheckingChannel3->setObjectName(QString::fromUtf8("lineEdit_SelfCheckingChannel3"));

        gridLayout->addWidget(lineEdit_SelfCheckingChannel3, 2, 2, 1, 1);

        label_3 = new QLabel(groupBox_3);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        gridLayout->addWidget(label_3, 2, 1, 1, 1);

        pushButton_RadarSelfTest = new QPushButton(groupBox_3);
        pushButton_RadarSelfTest->setObjectName(QString::fromUtf8("pushButton_RadarSelfTest"));

        gridLayout->addWidget(pushButton_RadarSelfTest, 3, 0, 1, 4);

        lineEdit_SelfCheckingChannel2 = new CircleLineEdit(groupBox_3);
        lineEdit_SelfCheckingChannel2->setObjectName(QString::fromUtf8("lineEdit_SelfCheckingChannel2"));

        gridLayout->addWidget(lineEdit_SelfCheckingChannel2, 1, 2, 1, 1);

        label = new QLabel(groupBox_3);
        label->setObjectName(QString::fromUtf8("label"));

        gridLayout->addWidget(label, 0, 1, 1, 1);

        lineEdit_SelfCheckingChannel1 = new CircleLineEdit(groupBox_3);
        lineEdit_SelfCheckingChannel1->setObjectName(QString::fromUtf8("lineEdit_SelfCheckingChannel1"));

        gridLayout->addWidget(lineEdit_SelfCheckingChannel1, 0, 2, 1, 1);


        gridLayout_2->addWidget(groupBox_3, 0, 0, 1, 1);

        groupBox_4 = new QGroupBox(groupBox);
        groupBox_4->setObjectName(QString::fromUtf8("groupBox_4"));
        gridLayout_4 = new QGridLayout(groupBox_4);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        label_4 = new QLabel(groupBox_4);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        gridLayout_4->addWidget(label_4, 2, 1, 1, 1);

        horizontalSpacer_9 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_4->addItem(horizontalSpacer_9, 0, 3, 1, 1);

        label_5 = new QLabel(groupBox_4);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        gridLayout_4->addWidget(label_5, 0, 1, 1, 1);

        lineEdit_BundleChannel2 = new CircleLineEdit(groupBox_4);
        lineEdit_BundleChannel2->setObjectName(QString::fromUtf8("lineEdit_BundleChannel2"));

        gridLayout_4->addWidget(lineEdit_BundleChannel2, 1, 2, 1, 1);

        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_4->addItem(horizontalSpacer_8, 0, 0, 1, 1);

        lineEdit_BundleChannel1 = new CircleLineEdit(groupBox_4);
        lineEdit_BundleChannel1->setObjectName(QString::fromUtf8("lineEdit_BundleChannel1"));

        gridLayout_4->addWidget(lineEdit_BundleChannel1, 0, 2, 1, 1);

        lineEdit_BundleChannel3 = new CircleLineEdit(groupBox_4);
        lineEdit_BundleChannel3->setObjectName(QString::fromUtf8("lineEdit_BundleChannel3"));

        gridLayout_4->addWidget(lineEdit_BundleChannel3, 2, 2, 1, 1);

        label_6 = new QLabel(groupBox_4);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        gridLayout_4->addWidget(label_6, 1, 1, 1, 1);

        pushButton_DrivingHarnessClear = new QPushButton(groupBox_4);
        pushButton_DrivingHarnessClear->setObjectName(QString::fromUtf8("pushButton_DrivingHarnessClear"));

        gridLayout_4->addWidget(pushButton_DrivingHarnessClear, 3, 2, 1, 1);


        gridLayout_2->addWidget(groupBox_4, 0, 1, 1, 1);

        groupBox_5 = new QGroupBox(groupBox);
        groupBox_5->setObjectName(QString::fromUtf8("groupBox_5"));
        gridLayout_3 = new QGridLayout(groupBox_5);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        lineEdit_PulseChannel2 = new CircleLineEdit(groupBox_5);
        lineEdit_PulseChannel2->setObjectName(QString::fromUtf8("lineEdit_PulseChannel2"));

        gridLayout_3->addWidget(lineEdit_PulseChannel2, 1, 2, 1, 1);

        lineEdit_PulseChannel1 = new CircleLineEdit(groupBox_5);
        lineEdit_PulseChannel1->setObjectName(QString::fromUtf8("lineEdit_PulseChannel1"));

        gridLayout_3->addWidget(lineEdit_PulseChannel1, 0, 2, 1, 1);

        label_9 = new QLabel(groupBox_5);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        gridLayout_3->addWidget(label_9, 1, 1, 1, 1);

        label_7 = new QLabel(groupBox_5);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        gridLayout_3->addWidget(label_7, 2, 1, 1, 1);

        lineEdit_PulseChannel3 = new CircleLineEdit(groupBox_5);
        lineEdit_PulseChannel3->setObjectName(QString::fromUtf8("lineEdit_PulseChannel3"));

        gridLayout_3->addWidget(lineEdit_PulseChannel3, 2, 2, 1, 1);

        label_8 = new QLabel(groupBox_5);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        gridLayout_3->addWidget(label_8, 0, 1, 1, 1);

        horizontalSpacer_10 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_3->addItem(horizontalSpacer_10, 0, 0, 1, 1);

        horizontalSpacer_11 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_3->addItem(horizontalSpacer_11, 0, 3, 1, 1);

        pushButton_PulseClear = new QPushButton(groupBox_5);
        pushButton_PulseClear->setObjectName(QString::fromUtf8("pushButton_PulseClear"));

        gridLayout_3->addWidget(pushButton_PulseClear, 3, 2, 1, 1);


        gridLayout_2->addWidget(groupBox_5, 0, 2, 1, 1);


        verticalLayout->addWidget(groupBox);

        verticalSpacer_3 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer_3);

        groupBox_2 = new QGroupBox(centralwidget);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        gridLayout_5 = new QGridLayout(groupBox_2);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        groupBox_6 = new QGroupBox(groupBox_2);
        groupBox_6->setObjectName(QString::fromUtf8("groupBox_6"));
        groupBox_6->setVisible(false);
        gridLayout_9 = new QGridLayout(groupBox_6);
        gridLayout_9->setObjectName(QString::fromUtf8("gridLayout_9"));
        label_17 = new QLabel(groupBox_6);
        label_17->setObjectName(QString::fromUtf8("label_17"));

        gridLayout_9->addWidget(label_17, 0, 1, 1, 1);

        lineEdit_RadarSelfTest = new CircleLineEdit(groupBox_6);
        lineEdit_RadarSelfTest->setObjectName(QString::fromUtf8("lineEdit_RadarSelfTest"));

        gridLayout_9->addWidget(lineEdit_RadarSelfTest, 0, 2, 1, 1);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_9->addItem(horizontalSpacer_4, 0, 3, 1, 1);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_9->addItem(horizontalSpacer_7, 0, 0, 1, 1);

        label_18 = new QLabel(groupBox_6);
        label_18->setObjectName(QString::fromUtf8("label_18"));

        gridLayout_9->addWidget(label_18, 1, 0, 1, 4);


        gridLayout_5->addWidget(groupBox_6, 0, 0, 1, 1);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_5->addItem(horizontalSpacer_5, 0, 1, 1, 1);

        pushButton_RadarClear = new QPushButton(groupBox_2);
        pushButton_RadarClear->setObjectName(QString::fromUtf8("pushButton_RadarClear"));

        gridLayout_5->addWidget(pushButton_RadarClear, 1, 2, 1, 1);

        groupBox_7 = new QGroupBox(groupBox_2);
        groupBox_7->setObjectName(QString::fromUtf8("groupBox_7"));
        gridLayout_7 = new QGridLayout(groupBox_7);
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        lineEdit_RadarWarningStatus1 = new QLineEdit(groupBox_7);
        lineEdit_RadarWarningStatus1->setObjectName(QString::fromUtf8("lineEdit_RadarWarningStatus1"));
        lineEdit_RadarWarningStatus1->setMinimumSize(QSize(150, 150));
        QFont font;
        font.setPointSize(48);
        font.setBold(true);
        font.setWeight(75);
        lineEdit_RadarWarningStatus1->setFont(font);

        gridLayout_7->addWidget(lineEdit_RadarWarningStatus1, 1, 0, 1, 1);

        label_19 = new QLabel(groupBox_7);
        label_19->setObjectName(QString::fromUtf8("label_19"));

        gridLayout_7->addWidget(label_19, 0, 0, 1, 1);


        gridLayout_5->addWidget(groupBox_7, 0, 2, 1, 1);

        groupBox_8 = new QGroupBox(groupBox_2);
        groupBox_8->setObjectName(QString::fromUtf8("groupBox_8"));
        gridLayout_8 = new QGridLayout(groupBox_8);
        gridLayout_8->setObjectName(QString::fromUtf8("gridLayout_8"));
        label_20 = new QLabel(groupBox_8);
        label_20->setObjectName(QString::fromUtf8("label_20"));

        gridLayout_8->addWidget(label_20, 0, 0, 1, 1);

        lineEdit_RadarWarningStatus2 = new QLineEdit(groupBox_8);
        lineEdit_RadarWarningStatus2->setObjectName(QString::fromUtf8("lineEdit_RadarWarningStatus2"));
        lineEdit_RadarWarningStatus2->setMinimumSize(QSize(150, 150));
        lineEdit_RadarWarningStatus2->setFont(font);

        gridLayout_8->addWidget(lineEdit_RadarWarningStatus2, 1, 0, 1, 1);


        gridLayout_5->addWidget(groupBox_8, 0, 4, 1, 1);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_5->addItem(horizontalSpacer_6, 0, 3, 1, 1);


        verticalLayout->addWidget(groupBox_2);


        verticalLayout_2->addLayout(verticalLayout);


        verticalLayout_3->addLayout(verticalLayout_2);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_3->addItem(verticalSpacer);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        pushButton_close = new QPushButton(centralwidget);
        pushButton_close->setObjectName(QString::fromUtf8("pushButton_close"));

        horizontalLayout->addWidget(pushButton_close);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_3);


        verticalLayout_3->addLayout(horizontalLayout);


        gridLayout_6->addLayout(verticalLayout_3, 0, 0, 1, 1);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 1220, 23));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "MainWindow", nullptr));
        label_title->setText(QApplication::translate("MainWindow", "15\347\273\274\345\220\210\345\221\212\350\255\246\350\243\205\347\275\256\346\243\200\346\265\213\350\256\276\345\244\207", nullptr));
        groupBox->setTitle(QApplication::translate("MainWindow", "\346\277\200\345\205\211\345\221\212\350\255\246\345\211\215\347\253\257", nullptr));
        groupBox_3->setTitle(QApplication::translate("MainWindow", "\350\207\252\346\243\200\347\273\223\346\236\234", nullptr));
        label_2->setText(QApplication::translate("MainWindow", "\351\200\232\351\201\2232", nullptr));
        label_3->setText(QApplication::translate("MainWindow", "\351\200\232\351\201\2233", nullptr));
        pushButton_RadarSelfTest->setText(QApplication::translate("MainWindow", "\345\220\257\345\212\250\350\207\252\346\243\200", nullptr));
        label->setText(QApplication::translate("MainWindow", "\351\200\232\351\201\2231", nullptr));
        groupBox_4->setTitle(QApplication::translate("MainWindow", "\346\236\266\346\235\237\346\277\200\345\205\211\345\221\212\350\255\246\344\277\241\346\201\257", nullptr));
        label_4->setText(QApplication::translate("MainWindow", "\351\200\232\351\201\2233", nullptr));
        label_5->setText(QApplication::translate("MainWindow", "\351\200\232\351\201\2231", nullptr));
        label_6->setText(QApplication::translate("MainWindow", "\351\200\232\351\201\2232", nullptr));
        pushButton_DrivingHarnessClear->setText(QApplication::translate("MainWindow", "\346\270\205\347\251\272", nullptr));
        groupBox_5->setTitle(QApplication::translate("MainWindow", "\350\204\211\345\206\262\346\277\200\345\205\211\345\221\212\350\255\246\344\277\241\346\201\257", nullptr));
        label_9->setText(QApplication::translate("MainWindow", "\351\200\232\351\201\2232", nullptr));
        label_7->setText(QApplication::translate("MainWindow", "\351\200\232\351\201\2233", nullptr));
        label_8->setText(QApplication::translate("MainWindow", "\351\200\232\351\201\2231", nullptr));
        pushButton_PulseClear->setText(QApplication::translate("MainWindow", "\346\270\205\347\251\272", nullptr));
        groupBox_2->setTitle(QApplication::translate("MainWindow", "\351\233\267\350\276\276\345\221\212\350\255\246\345\211\215\347\253\257", nullptr));
        groupBox_6->setTitle(QApplication::translate("MainWindow", "\346\216\245\346\224\266\346\234\272\350\207\252\346\243\200\347\212\266\346\200\201", nullptr));
        label_17->setText(QApplication::translate("MainWindow", "\346\214\207\347\244\272\347\201\257", nullptr));
        label_18->setText(QApplication::translate("MainWindow", "\346\263\250\357\274\232\346\214\207\347\244\272\347\201\257\347\273\277\350\211\262\350\241\250\347\244\272\346\255\243\345\270\270\357\274\214\347\272\242\350\211\262\350\241\250\347\244\272\346\225\205\351\232\234\343\200\202", nullptr));
        pushButton_RadarClear->setText(QApplication::translate("MainWindow", "\346\270\205\347\251\272", nullptr));
        groupBox_7->setTitle(QApplication::translate("MainWindow", "\346\216\245\346\224\266\346\250\241\345\235\227\346\243\200\346\265\213-\351\200\232\351\201\2231", nullptr));
        lineEdit_RadarWarningStatus1->setText(QApplication::translate("MainWindow", "NULL", nullptr));
        label_19->setText(QApplication::translate("MainWindow", "\345\221\212\350\255\246\347\212\266\346\200\201", nullptr));
        groupBox_8->setTitle(QApplication::translate("MainWindow", "\346\216\245\346\224\266\346\250\241\345\235\227\346\243\200\346\265\213-\351\200\232\351\201\2232", nullptr));
        label_20->setText(QApplication::translate("MainWindow", "\345\221\212\350\255\246\347\212\266\346\200\201", nullptr));
        lineEdit_RadarWarningStatus2->setText(QApplication::translate("MainWindow", "NULL", nullptr));
        pushButton_close->setText(QApplication::translate("MainWindow", "\350\277\224\345\233\236", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
