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
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_3;
    QLabel *titleLabel;
    QStackedWidget *stackedWidget;
    QWidget *loginPage;
    QGridLayout *gridLayout;
    QSpacerItem *verticalSpacer_top;
    QFrame *loginFrame;
    QGridLayout *gridLayout_2;
    QVBoxLayout *verticalLayout;
    QFormLayout *formLayout;
    QLabel *label_2;
    QLineEdit *serverEdit;
    QLabel *label_3;
    QLineEdit *usernameEdit;
    QSpacerItem *verticalSpacer;
    QPushButton *loginButton;
    QSpacerItem *verticalSpacer_bottom;
    QSpacerItem *horizontalSpacer_left;
    QSpacerItem *horizontalSpacer_right;
    QWidget *chatPage;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout;
    QTextEdit *roomTextEdit;
    QListWidget *userListWidget;
    QHBoxLayout *horizontalLayout_2;
    QLineEdit *msgInputEdit;
    QPushButton *clearButton;
    QPushButton *sendButton;
    QPushButton *logoutButton;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        MainWindow->setStyleSheet(QString::fromUtf8("\n"
"/* \345\205\250\345\261\200\351\200\232\347\224\250\346\240\267\345\274\217 */\n"
"QMainWindow {\n"
"    background-color: #f5f8ff; /* \346\267\241\350\223\235\345\272\225\357\274\214\346\237\224\345\222\214\344\270\215\345\210\272\347\234\274 */\n"
"}\n"
"\n"
"/* \346\240\207\351\242\230\346\240\217\344\270\252\346\200\247\345\214\226 */\n"
"#titleLabel {\n"
"    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #409eff, stop:1 #66b1ff); /* \346\270\220\345\217\230\350\223\235 */\n"
"    color: white; \n"
"    font: bold 28pt \"\345\215\216\346\226\207\347\220\245\347\217\200\"; /* \344\270\252\346\200\247\345\255\227\344\275\223+\345\212\240\347\262\227 */\n"
"    border: none;\n"
"    border-radius: 10px 10px 0 0; /* \351\241\266\351\203\250\345\234\206\350\247\222 */\n"
"    padding: 10px;\n"
"    text-shadow: 2px 2px 4px rgba(0,0,0,0.2); /* \346\226\207\345\255\227\351\230\264\345\275\261 */\n"
"}\n"
"\n"
"/* \347\231\273\345\275\225\351\235\242\346\235\277\344\270\252\346\200\247\345\214\226"
                        " */\n"
"#loginFrame {\n"
"    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #e8f4f8, stop:1 #d0e8f0); /* \346\267\241\351\235\222\346\270\220\345\217\230 */\n"
"    border: 2px solid #409eff; /* \350\223\235\350\211\262\350\276\271\346\241\206 */\n"
"    border-radius: 20px; /* \345\244\247\345\234\206\350\247\222 */\n"
"    padding: 20px;\n"
"    box-shadow: 0 8px 16px rgba(64, 158, 255, 0.15); /* \346\237\224\345\222\214\351\230\264\345\275\261 */\n"
"}\n"
"\n"
"/* \350\276\223\345\205\245\346\241\206\344\270\252\346\200\247\345\214\226 */\n"
"QLineEdit {\n"
"    background-color: white;\n"
"    border: 2px solid #c6e2ff;\n"
"    border-radius: 8px; /* \345\234\206\350\247\222\350\276\223\345\205\245\346\241\206 */\n"
"    padding: 8px 12px;\n"
"    font: 14pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"    color: #333;\n"
"    selection-background-color: #409eff; /* \351\200\211\344\270\255\350\203\214\346\231\257\350\223\235 */\n"
"}\n"
"QLineEdit:focus {\n"
"    border-color: #4"
                        "09eff; /* \350\201\232\347\204\246\351\253\230\344\272\256 */\n"
"    outline: none;\n"
"}\n"
"\n"
"/* \346\214\211\351\222\256\351\200\232\347\224\250\344\270\252\346\200\247\345\214\226 */\n"
"QPushButton {\n"
"    border-radius: 8px; /* \345\234\206\350\247\222\346\214\211\351\222\256 */\n"
"    padding: 8px 16px;\n"
"    font: bold 14pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"    color: white;\n"
"    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #409eff, stop:1 #66b1ff);\n"
"    border: none;\n"
"    box-shadow: 0 4px 8px rgba(64, 158, 255, 0.2); /* \346\214\211\351\222\256\351\230\264\345\275\261 */\n"
"}\n"
"QPushButton:hover {\n"
"    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #3399ff, stop:1 #55aaff); /*  hover\345\212\240\346\267\261 */\n"
"}\n"
"QPushButton:pressed {\n"
"    background: #2d8cf0; /* \346\214\211\344\270\213\347\272\257\350\211\262 */\n"
"}\n"
"\n"
"/* \350\201\212\345\244\251\351\235\242\346\235\277\344\270\252\346\200\247\345\214\226 */"
                        "\n"
"QTextEdit#roomTextEdit {\n"
"    background-color: white;\n"
"    border: 2px solid #e6f7ff;\n"
"    border-radius: 10px;\n"
"    padding: 10px;\n"
"    font: 14pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"    color: #333;\n"
"    line-height: 1.5;\n"
"}\n"
"\n"
"/* \347\224\250\346\210\267\345\210\227\350\241\250\344\270\252\346\200\247\345\214\226 */\n"
"QListWidget#userListWidget {\n"
"    background-color: #e6f7ff;\n"
"    border: none;\n"
"    border-radius: 10px;\n"
"    padding: 5px;\n"
"    font: 14pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"    color: #1f2d3d;\n"
"}\n"
"QListWidget#userListWidget::item {\n"
"    padding: 5px;\n"
"    border-radius: 5px;\n"
"}\n"
"QListWidget#userListWidget::item:selected {\n"
"    background-color: #409eff;\n"
"    color: white;\n"
"}\n"
"\n"
"/* \351\200\200\345\207\272\346\214\211\351\222\256\347\211\271\346\256\212\351\205\215\350\211\262\357\274\210\350\255\246\347\244\272\350\211\262\357\274\211 */\n"
"#logoutButton {\n"
"   "
                        " background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #f56c6c, stop:1 #f78989);\n"
"}\n"
"#logoutButton:hover {\n"
"    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #f45454, stop:1 #f67272);\n"
"}\n"
"\n"
"/* \346\270\205\347\251\272\346\214\211\351\222\256\347\211\271\346\256\212\351\205\215\350\211\262\357\274\210\344\270\255\346\200\247\350\211\262\357\274\211 */\n"
"#clearButton {\n"
"    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #909399, stop:1 #a8abb2);\n"
"}\n"
"#clearButton:hover {\n"
"    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #73767a, stop:1 #8d9095);\n"
"}\n"
"   "));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_3 = new QVBoxLayout(centralwidget);
        verticalLayout_3->setObjectName("verticalLayout_3");
        titleLabel = new QLabel(centralwidget);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_3->addWidget(titleLabel);

        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        loginPage = new QWidget();
        loginPage->setObjectName("loginPage");
        gridLayout = new QGridLayout(loginPage);
        gridLayout->setObjectName("gridLayout");
        verticalSpacer_top = new QSpacerItem(20, 50, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        gridLayout->addItem(verticalSpacer_top, 0, 0, 1, 3);

        loginFrame = new QFrame(loginPage);
        loginFrame->setObjectName("loginFrame");
        loginFrame->setMinimumSize(QSize(300, 200));
        loginFrame->setFrameShape(QFrame::Shape::StyledPanel);
        gridLayout_2 = new QGridLayout(loginFrame);
        gridLayout_2->setObjectName("gridLayout_2");
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        formLayout = new QFormLayout();
        formLayout->setObjectName("formLayout");
        formLayout->setLabelAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);
        formLayout->setFormAlignment(Qt::AlignmentFlag::AlignCenter);
        label_2 = new QLabel(loginFrame);
        label_2->setObjectName("label_2");
        QFont font;
        font.setFamilies({QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221")});
        font.setPointSize(14);
        label_2->setFont(font);

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, label_2);

        serverEdit = new QLineEdit(loginFrame);
        serverEdit->setObjectName("serverEdit");
        QFont font1;
        font1.setFamilies({QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221")});
        font1.setPointSize(14);
        font1.setBold(false);
        font1.setItalic(false);
        serverEdit->setFont(font1);

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, serverEdit);

        label_3 = new QLabel(loginFrame);
        label_3->setObjectName("label_3");
        label_3->setFont(font);

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, label_3);

        usernameEdit = new QLineEdit(loginFrame);
        usernameEdit->setObjectName("usernameEdit");
        usernameEdit->setFont(font1);

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, usernameEdit);


        verticalLayout->addLayout(formLayout);

        verticalSpacer = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        loginButton = new QPushButton(loginFrame);
        loginButton->setObjectName("loginButton");
        loginButton->setMinimumSize(QSize(0, 40));

        verticalLayout->addWidget(loginButton);


        gridLayout_2->addLayout(verticalLayout, 0, 0, 1, 1);


        gridLayout->addWidget(loginFrame, 1, 1, 1, 1);

        verticalSpacer_bottom = new QSpacerItem(20, 50, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        gridLayout->addItem(verticalSpacer_bottom, 2, 0, 1, 3);

        horizontalSpacer_left = new QSpacerItem(100, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout->addItem(horizontalSpacer_left, 1, 0, 1, 1);

        horizontalSpacer_right = new QSpacerItem(100, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout->addItem(horizontalSpacer_right, 1, 2, 1, 1);

        stackedWidget->addWidget(loginPage);
        chatPage = new QWidget();
        chatPage->setObjectName("chatPage");
        verticalLayout_2 = new QVBoxLayout(chatPage);
        verticalLayout_2->setObjectName("verticalLayout_2");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        roomTextEdit = new QTextEdit(chatPage);
        roomTextEdit->setObjectName("roomTextEdit");
        roomTextEdit->setReadOnly(true);

        horizontalLayout->addWidget(roomTextEdit);

        userListWidget = new QListWidget(chatPage);
        userListWidget->setObjectName("userListWidget");
        userListWidget->setMaximumSize(QSize(120, 16777215));

        horizontalLayout->addWidget(userListWidget);


        verticalLayout_2->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        msgInputEdit = new QLineEdit(chatPage);
        msgInputEdit->setObjectName("msgInputEdit");
        msgInputEdit->setFont(font1);

        horizontalLayout_2->addWidget(msgInputEdit);

        clearButton = new QPushButton(chatPage);
        clearButton->setObjectName("clearButton");
        clearButton->setMinimumSize(QSize(80, 0));

        horizontalLayout_2->addWidget(clearButton);

        sendButton = new QPushButton(chatPage);
        sendButton->setObjectName("sendButton");
        sendButton->setMinimumSize(QSize(80, 0));

        horizontalLayout_2->addWidget(sendButton);

        logoutButton = new QPushButton(chatPage);
        logoutButton->setObjectName("logoutButton");
        logoutButton->setMinimumSize(QSize(80, 0));

        horizontalLayout_2->addWidget(logoutButton);


        verticalLayout_2->addLayout(horizontalLayout_2);

        stackedWidget->addWidget(chatPage);

        verticalLayout_3->addWidget(stackedWidget);

        MainWindow->setCentralWidget(centralwidget);
        QWidget::setTabOrder(usernameEdit, loginButton);
        QWidget::setTabOrder(loginButton, roomTextEdit);
        QWidget::setTabOrder(roomTextEdit, userListWidget);
        QWidget::setTabOrder(userListWidget, sendButton);
        QWidget::setTabOrder(sendButton, msgInputEdit);
        QWidget::setTabOrder(msgInputEdit, serverEdit);
        QWidget::setTabOrder(serverEdit, logoutButton);
        QWidget::setTabOrder(logoutButton, clearButton);

        retranslateUi(MainWindow);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\350\213\217\347\253\245\351\274\216\347\232\204\350\201\212\345\244\251\345\256\244", nullptr));
        titleLabel->setText(QCoreApplication::translate("MainWindow", "\342\234\250 \350\213\217\347\253\245\351\274\216\350\201\212\345\244\251\345\256\244 \342\234\250", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\360\237\214\220 \346\234\215\345\212\241\345\231\250\345\234\260\345\235\200\357\274\232", nullptr));
        serverEdit->setText(QCoreApplication::translate("MainWindow", "127.0.0.1", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "\360\237\221\244 \346\230\265\347\247\260\357\274\232", nullptr));
        usernameEdit->setText(QCoreApplication::translate("MainWindow", "STD", nullptr));
        loginButton->setText(QCoreApplication::translate("MainWindow", "\360\237\232\252 \347\231\273\345\275\225", nullptr));
        msgInputEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\360\237\222\254 \350\276\223\345\205\245\346\266\210\346\201\257\345\220\216\346\214\211\345\233\236\350\275\246\346\210\226\347\202\271\345\207\273\345\217\221\351\200\201...", nullptr));
        clearButton->setText(QCoreApplication::translate("MainWindow", "\360\237\247\271 \346\270\205\347\251\272", nullptr));
        sendButton->setText(QCoreApplication::translate("MainWindow", "\360\237\223\244 \345\217\221\351\200\201", nullptr));
        logoutButton->setText(QCoreApplication::translate("MainWindow", "\360\237\232\252 \351\200\200\345\207\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
