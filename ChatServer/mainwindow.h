#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "chatserver.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_startStopButton_clicked(); // 启动/停止服务器

public slots:
    void logMessage(const QString &msg); // 显示日志

private:
    Ui::MainWindow *ui;
    ChatServer *m_chatServer;
};
#endif // MAINWINDOW_H
