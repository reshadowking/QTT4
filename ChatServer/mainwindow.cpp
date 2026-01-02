#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QDateTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_chatServer(new ChatServer(this))
{
    ui->setupUi(this);
    setWindowTitle("聊天室服务器 - 陈志凯");

    // 连接服务器日志信号
    connect(m_chatServer, &ChatServer::logMessage, this, &MainWindow::logMessage);
}

MainWindow::~MainWindow()
{
    // 停止服务器
    if (m_chatServer->isListening()) {
        m_chatServer->stopServer();
    }
    delete ui;
}

void MainWindow::on_startStopButton_clicked()
{
    if (m_chatServer->isListening()) {
        // 停止服务器
        m_chatServer->stopServer();
        ui->startStopButton->setText("启动服务器");
        logMessage("服务器已停止监听");
    } else {
        // 启动服务器（监听所有地址，端口8080）
        if (!m_chatServer->listen(QHostAddress::Any, 8080)) {
            QMessageBox::critical(this, "启动失败", "无法启动服务器：" + m_chatServer->errorString());
            return;
        }

        ui->startStopButton->setText("停止服务器");
        logMessage("服务器已启动，监听端口：8080");
    }
}

void MainWindow::logMessage(const QString &msg)
{
    // 添加时间戳显示日志
    QString timestamp = QDateTime::currentDateTime().toString("[yyyy-MM-dd hh:mm:ss]");
    ui->logEditor->appendPlainText(timestamp + " " + msg);
}
