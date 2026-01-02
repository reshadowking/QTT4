/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_2;
    QGroupBox *groupBox;
    QVBoxLayout *verticalLayout;
    QPlainTextEdit *logEditor;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *startStopButton;
    QSpacerItem *horizontalSpacer_2;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        MainWindow->setStyleSheet(QString::fromUtf8("\n"
"/* \345\205\250\345\261\200\346\240\267\345\274\217 */\n"
"QMainWindow {\n"
"    background-color: #f0f8ff; /* \346\267\241\350\223\235\345\272\225 */\n"
"}\n"
"\n"
"/* \346\227\245\345\277\227\351\235\242\346\235\277\345\210\206\347\273\204\346\241\206 */\n"
"QGroupBox#groupBox {\n"
"    font: bold 16pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"    color: #409eff; /* \350\223\235\350\211\262\346\240\207\351\242\230 */\n"
"    border: 2px solid #c6e2ff;\n"
"    border-radius: 15px;\n"
"    margin-top: 10px;\n"
"    padding-top: 20px;\n"
"}\n"
"QGroupBox#groupBox::title {\n"
"    subcontrol-origin: margin;\n"
"    left: 20px;\n"
"    padding: 0 10px 0 10px;\n"
"}\n"
"\n"
"/* \346\227\245\345\277\227\347\274\226\350\276\221\346\241\206 */\n"
"QPlainTextEdit#logEditor {\n"
"    background-color: white;\n"
"    border: none;\n"
"    border-radius: 10px;\n"
"    padding: 10px;\n"
"    font: 14pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"    color: #333;\n"
"    line-height: 1.5;"
                        "\n"
"    selection-background-color: #409eff;\n"
"}\n"
"\n"
"/* \345\220\257\345\212\250/\345\201\234\346\255\242\346\214\211\351\222\256 */\n"
"QPushButton#startStopButton {\n"
"    border-radius: 10px;\n"
"    padding: 10px 30px;\n"
"    font: bold 16pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"    color: white;\n"
"    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #409eff, stop:1 #66b1ff);\n"
"    border: none;\n"
"    box-shadow: 0 6px 12px rgba(64, 158, 255, 0.2);\n"
"}\n"
"QPushButton#startStopButton:hover {\n"
"    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #3399ff, stop:1 #55aaff);\n"
"    transform: translateY(-2px);\n"
"}\n"
"QPushButton#startStopButton:pressed {\n"
"    background: #2d8cf0;\n"
"    transform: translateY(0);\n"
"}\n"
"/* \346\214\211\351\222\256\344\270\215\345\220\214\347\212\266\346\200\201\351\205\215\350\211\262\357\274\210\345\220\257\345\212\250/\345\201\234\346\255\242\345\214\272\345\210\206\357\274\211*/\n"
"QPushButton#startStopB"
                        "utton[text=\"\345\201\234\346\255\242\346\234\215\345\212\241\345\231\250\"] {\n"
"    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #f56c6c, stop:1 #f78989);\n"
"}\n"
"QPushButton#startStopButton[text=\"\345\201\234\346\255\242\346\234\215\345\212\241\345\231\250\"]:hover {\n"
"    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #f45454, stop:1 #f67272);\n"
"}\n"
"   "));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_2 = new QVBoxLayout(centralwidget);
        verticalLayout_2->setObjectName("verticalLayout_2");
        groupBox = new QGroupBox(centralwidget);
        groupBox->setObjectName("groupBox");
        verticalLayout = new QVBoxLayout(groupBox);
        verticalLayout->setObjectName("verticalLayout");
        logEditor = new QPlainTextEdit(groupBox);
        logEditor->setObjectName("logEditor");
        logEditor->setReadOnly(true);

        verticalLayout->addWidget(logEditor);


        verticalLayout_2->addWidget(groupBox);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        startStopButton = new QPushButton(centralwidget);
        startStopButton->setObjectName("startStopButton");
        startStopButton->setMinimumSize(QSize(200, 60));

        horizontalLayout->addWidget(startStopButton);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);


        verticalLayout_2->addLayout(horizontalLayout);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\342\234\250 \350\201\212\345\244\251\345\256\244\346\234\215\345\212\241\345\231\250\357\274\2108080\347\253\257\345\217\243\357\274\211\342\234\250", nullptr));
        groupBox->setTitle(QCoreApplication::translate("MainWindow", "\360\237\223\234 \346\234\215\345\212\241\345\231\250\350\277\220\350\241\214\346\227\245\345\277\227\357\274\2108080\347\253\257\345\217\243\357\274\211", nullptr));
        logEditor->setPlaceholderText(QCoreApplication::translate("MainWindow", "\346\234\215\345\212\241\345\231\250\346\234\252\345\220\257\345\212\250\357\274\214\347\202\271\345\207\273\343\200\214\345\220\257\345\212\250\346\234\215\345\212\241\345\231\250\343\200\215\345\274\200\345\247\213\347\233\221\345\220\2548080\347\253\257\345\217\243...", nullptr));
        startStopButton->setText(QCoreApplication::translate("MainWindow", "\360\237\232\200 \345\220\257\345\212\250\346\234\215\345\212\241\345\231\250", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
