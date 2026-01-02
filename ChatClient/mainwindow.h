#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QAbstractSocket>
#include <QKeyEvent>
#include "chatclient.h"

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

protected:
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void on_loginButton_clicked();
    void connectedToServer();
    void disconnectedFromServer();
    void onConnectionError(const QString &errorMessage);
    void updateUserList(const QStringList &userList);
    void on_sendButton_clicked(); // 匹配发送按钮名 sendButton
    void on_clearButton_clicked(); // 清空按钮（保留）
    void on_logoutButton_clicked(); // 退出按钮（保留）

private:
    Ui::MainWindow *ui;
    ChatClient *m_chatClient;
    QString m_username;
    bool m_isReallyConnected = false;
    bool m_hasReceivedUserList = false;
};

#endif // MAINWINDOW_H
