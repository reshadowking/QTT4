#ifndef SERVERWORKER_H
#define SERVERWORKER_H

#include <QObject>
#include <QTcpSocket>
#include <QJsonObject>

class ServerWorker : public QObject
{
    Q_OBJECT
public:
    explicit ServerWorker(QObject *parent = nullptr);
    virtual bool setSocketDescriptor(qintptr socketDescriptor);

    QString userName() const;
    void setUserName(const QString &user);
    QTcpSocket* socket() const { return m_serverSocket; } // 获取socket

signals:
    void logMessage(const QString &msg);
    void jsonReceived(ServerWorker *sender, const QJsonObject &docObj);
    void disconnectFromClient(); // 客户端断开连接信号

private slots:
    void onReadyRead();          // 读取客户端数据
    void onSocketDisconnected(); // socket断开处理

public slots:
    void sendMessage(const QString &text, const QString &type = "message");
    void sendJson(const QJsonObject &json);

private:
    QTcpSocket *m_serverSocket;
    QString m_userName;
};

#endif // SERVERWORKER_H
