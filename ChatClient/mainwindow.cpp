#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHostAddress>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHostAddress>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QMessageBox>
#include <QDebug>
#include <QTimer>
#include <QScrollBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_chatClient(new ChatClient(this))
    , m_isReallyConnected(false)
    , m_hasReceivedUserList(false)
{
    ui->setupUi(this);

    // 绑定核心信号
    connect(m_chatClient, &ChatClient::connected, this, &MainWindow::connectedToServer);
    connect(m_chatClient, &ChatClient::disconnected, this, &MainWindow::disconnectedFromServer);
    connect(m_chatClient, &ChatClient::errorOccurred, this, &MainWindow::onConnectionError);
    connect(m_chatClient, &ChatClient::userListReceived, this, &MainWindow::updateUserList);
    connect(m_chatClient, &ChatClient::newMessageReceived, this, [this](const QString &from, const QString &text) {
        ui->roomTextEdit->append(QString("<font color='darkblue'>%1：%2</font>").arg(from, text));
        QScrollBar *scrollBar = ui->roomTextEdit->verticalScrollBar();
        scrollBar->setValue(scrollBar->maximum());
    });

    connect(ui->clearButton, &QPushButton::clicked, this, &MainWindow::on_clearButton_clicked);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_loginButton_clicked()
{
    QString serverAddress = ui->serverEdit->text().trimmed();
    m_username = ui->usernameEdit->text().trimmed();

    if (serverAddress.isEmpty() || m_username.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "地址/昵称不能为空");
        return;
    }

    if (m_isReallyConnected || m_chatClient->socketState() == QAbstractSocket::ConnectedState) {
        QMessageBox::information(this, "提示", "已登录，无需重复连接");
        ui->stackedWidget->setCurrentWidget(ui->chatPage);
        return;
    }

    ui->loginButton->setEnabled(false);
    ui->roomTextEdit->append("<font color='gray'>正在连接到服务器...</font>");
    m_chatClient->connectToServer(QHostAddress(serverAddress), 8080);
}

void MainWindow::connectedToServer()
{
    m_isReallyConnected = true;
    m_hasReceivedUserList = false;
    ui->loginButton->setEnabled(true);
    ui->stackedWidget->setCurrentWidget(ui->chatPage);
    m_chatClient->sendMessage(m_username, "login");
    ui->roomTextEdit->append("<font color='green'>✓ 已成功连接到服务器</font>");
    ui->roomTextEdit->append("<font color='gray'>欢迎 " + m_username + " 进入聊天室</font>");
}

void MainWindow::disconnectedFromServer()
{
    if (m_isReallyConnected && !m_hasReceivedUserList) {
        m_isReallyConnected = false;
        m_hasReceivedUserList = false;
        ui->roomTextEdit->append("<font color='red'>✗ 与服务器断开连接</font>");
        ui->stackedWidget->setCurrentWidget(ui->loginPage);
    }
}

void MainWindow::onConnectionError(const QString &errorMessage)
{
    ui->loginButton->setEnabled(true);
    QMessageBox::warning(this, "连接错误", errorMessage);
}

void MainWindow::updateUserList(const QStringList &userList)
{
    m_hasReceivedUserList = true;
    ui->userListWidget->clear();
    ui->userListWidget->addItems(userList);
    ui->roomTextEdit->append("<font color='blue'>📢 当前在线：" + userList.join(", ") + "</font>");
    ui->stackedWidget->setCurrentWidget(ui->chatPage);
}

// 发送按钮核心逻辑（匹配 msgInputEdit / sendButton）
void MainWindow::on_sendButton_clicked()
{
    // 1. 检查连接状态
    if (!m_isReallyConnected || m_chatClient->socketState() != QAbstractSocket::ConnectedState) {
        QMessageBox::warning(this, "发送失败", "未连接到服务器，请先登录！");
        return;
    }

    // 2. 获取输入框内容（匹配 msgInputEdit）
    QString msg = ui->msgInputEdit->text().trimmed();
    if (msg.isEmpty()) {
        QMessageBox::information(this, "提示", "消息内容不能为空！");
        return;
    }

    // 3. 发送消息
    m_chatClient->sendMessage(msg, "message");

    // 4. 本地显示
    ui->roomTextEdit->append(QString("<font color='darkgreen'>我：%1</font>").arg(msg));

    // 5. 清空输入框
    ui->msgInputEdit->clear();

    // 6. 滚动到最新消息
    QScrollBar *scrollBar = ui->roomTextEdit->verticalScrollBar();
    scrollBar->setValue(scrollBar->maximum());
}

// 清空按钮
void MainWindow::on_clearButton_clicked()
{
    ui->msgInputEdit->clear(); // 匹配 msgInputEdit
}

// 退出按钮
void MainWindow::on_logoutButton_clicked()
{
    if (!m_isReallyConnected) {
        QMessageBox::information(this, "提示", "未连接到服务器！");
        return;
    }

    m_chatClient->disconnectFromHost();
    m_isReallyConnected = false;
    m_hasReceivedUserList = false;
    ui->roomTextEdit->append("<font color='orange'>🔌 已主动退出登录</font>");
    ui->stackedWidget->setCurrentWidget(ui->loginPage);
    ui->msgInputEdit->clear(); // 匹配 msgInputEdit
}

// Enter键发送
void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if ((event->key() == Qt::Key_Enter || event->key() == Qt::Key_Return)
        && ui->stackedWidget->currentWidget() == ui->chatPage
        && ui->msgInputEdit->hasFocus()) { // 匹配 msgInputEdit
        on_sendButton_clicked();
    }
    QMainWindow::keyPressEvent(event);
}
