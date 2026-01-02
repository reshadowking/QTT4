#ifndef CHATCLIENT_H
#define CHATCLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QHostAddress>

class ChatClient : public QObject
{
    Q_OBJECT
public:
    explicit ChatClient(QObject *parent = nullptr);

    void connectToServer(const QHostAddress &address, quint16 port);
    void disconnectFromHost();
    void sendMessage(const QString &text, const QString &type = "message");
    QAbstractSocket::SocketState socketState() const { return m_clientSocket->state(); }

signals:
    void connected();
    void disconnected();
    void errorOccurred(const QString &errorMessage);
    void userListReceived(const QStringList &userList);
    // 新增：补充newMessageReceived信号声明（和mainwindow绑定的信号匹配）
    void newMessageReceived(const QString &from, const QString &text);

private slots:
    void onConnected();
    void onDisconnected();
    void onError(QAbstractSocket::SocketError error);
    void readServerData();

private:
    void setupSocketConnections();
    QTcpSocket *m_clientSocket;
};

#endif // CHATCLIENT_H
