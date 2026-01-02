#include "chatclient.h"
#include <QDataStream>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonParseError>
#include <QDebug>

ChatClient::ChatClient(QObject *parent) : QObject(parent)
{
    m_clientSocket = new QTcpSocket(this);
    setupSocketConnections();

    connect(m_clientSocket, &QTcpSocket::readyRead, this, &ChatClient::readServerData);
    connect(m_clientSocket, &QTcpSocket::disconnected, this, &ChatClient::onDisconnected);
    connect(m_clientSocket, &QTcpSocket::errorOccurred, this, &ChatClient::onError);
}

void ChatClient::setupSocketConnections()
{
    connect(m_clientSocket, &QTcpSocket::connected, this, &ChatClient::onConnected);
}

void ChatClient::onConnected()
{
    qDebug() << "=== Socket连接成功 ===";
    emit connected();
}

void ChatClient::onDisconnected()
{
    qDebug() << "=== Socket已断开连接 ===";
    emit disconnected();
}

void ChatClient::onError(QAbstractSocket::SocketError error)
{
    if (error == QAbstractSocket::RemoteHostClosedError) {
        qDebug() << "服务器主动断开";
    } else {
        qDebug() << "Socket错误：" << m_clientSocket->errorString();
    }
    emit errorOccurred(m_clientSocket->errorString());
}

void ChatClient::readServerData()
{
    if (!m_clientSocket->isReadable()) {
        qWarning() << "Socket不可读";
        return;
    }

    // 修复：用QDataStream读取服务器发送的二进制封装数据
    QByteArray jsonData;
    QDataStream socketStream(m_clientSocket);
    socketStream.setVersion(QDataStream::Qt_6_9);

    while (m_clientSocket->bytesAvailable() > 0) {
        socketStream.startTransaction();
        socketStream >> jsonData;

        if (socketStream.commitTransaction()) {
            qDebug() << "原始服务器数据：" << jsonData; // 打印原始数据

            // 过滤非JSON开头的非法数据
            if (!jsonData.startsWith('{') && !jsonData.startsWith('[')) {
                qWarning() << "非JSON格式数据：" << jsonData;
                continue;
            }

            QJsonParseError parseError;
            QJsonDocument doc = QJsonDocument::fromJson(jsonData, &parseError);
            if (parseError.error != QJsonParseError::NoError) {
                qWarning() << "解析服务器数据失败：" << parseError.errorString() << "，原始数据：" << jsonData;
                continue;
            }

            QJsonObject obj = doc.object();
            QString type = obj.value("type").toString();

            // 处理用户列表
            if (type == "userlist") {
                QJsonArray userArray = obj.value("userlist").toArray();
                QStringList userList;
                for (const QJsonValue &val : userArray) {
                    userList.append(val.toString());
                }
                emit userListReceived(userList);
            }

            // 处理普通聊天消息
            if (type == "message") {
                QString from = obj.value("from").toString();
                QString text = obj.value("text").toString();
                emit newMessageReceived(from, text);
            }
        } else {
            qDebug() << "等待完整的JSON数据";
            break;
        }
    }
}

void ChatClient::sendMessage(const QString &text, const QString &type)
{
    if (m_clientSocket->state() != QAbstractSocket::ConnectedState) {
        qWarning() << "尝试发送消息时未连接";
        emit errorOccurred("未连接到服务器，无法发送消息");
        return;
    }

    QString trimmedText = text.trimmed();
    if (trimmedText.isEmpty()) {
        qWarning() << "尝试发送空消息";
        return;
    }

    QJsonObject message;
    message["type"] = type;
    message["text"] = trimmedText;

    // 修复：和服务器一致，用QDataStream封装发送
    QByteArray jsonData = QJsonDocument(message).toJson(QJsonDocument::Compact);
    QDataStream socketStream(m_clientSocket);
    socketStream.setVersion(QDataStream::Qt_6_9);
    socketStream << jsonData;
    m_clientSocket->flush(); // 强制刷出数据
}

void ChatClient::connectToServer(const QHostAddress &address, quint16 port)
{
    if (m_clientSocket->state() == QAbstractSocket::ConnectedState || m_clientSocket->state() == QAbstractSocket::ConnectingState) {
        qWarning() << "已在连接中/已连接，无需重复操作";
        emit errorOccurred("已在连接中，请等待结果");
        return;
    }

    if (address.isNull()) {
        emit errorOccurred("无效的服务器地址");
        return;
    }

    if (port == 0 || port > 65535) {
        emit errorOccurred("无效的端口号（范围：1-65535）");
        return;
    }

    qDebug() << "正在连接到服务器:" << address.toString() << ":" << port;
    m_clientSocket->connectToHost(address, port);
}

void ChatClient::disconnectFromHost()
{
    if (m_clientSocket->state() == QAbstractSocket::ConnectedState) {
        m_clientSocket->disconnectFromHost();
    }
}
