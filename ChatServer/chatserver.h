#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <QObject>
#include <QTcpServer>
#include <QVector>
#include "serverworker.h"

class ChatServer : public QTcpServer
{
    Q_OBJECT
public:
    explicit ChatServer(QObject *parent= nullptr);
    ~ChatServer() override; // 析构函数

protected:
    void incomingConnection(qintptr socketDescriptor) override;

signals:
    void logMessage(const QString &msg);

public slots:
    void stopServer();                      // 停止服务器
    void jsonReceived(ServerWorker *sender, const QJsonObject &docObj); // 收到JSON数据
    void userDisconnected(ServerWorker *sender); // 客户端断开连接

private:
    void broadcast(const QJsonObject &message, ServerWorker *exclude = nullptr); // 广播消息
    QVector<ServerWorker *> m_clients;      // 客户端列表
};

#endif // CHATSERVER_H
