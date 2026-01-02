#include "serverworker.h"
#include <QDataStream>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QDebug>

ServerWorker::ServerWorker(QObject *parent)
    : QObject{parent}
    , m_serverSocket(new QTcpSocket(this))
{
    // 连接socket信号
    connect(m_serverSocket, &QTcpSocket::readyRead, this, &ServerWorker::onReadyRead);
    connect(m_serverSocket, &QTcpSocket::disconnected, this, &ServerWorker::onSocketDisconnected);
}

bool ServerWorker::setSocketDescriptor(qintptr socketDescriptor)
{
    bool success = m_serverSocket->setSocketDescriptor(socketDescriptor);
    if (success) {
        emit logMessage("客户端socket描述符设置成功: " + QString::number(socketDescriptor));
    } else {
        emit logMessage("客户端socket描述符设置失败: " + m_serverSocket->errorString());
    }
    return success;
}

QString ServerWorker::userName() const
{
    return m_userName;
}

void ServerWorker::setUserName(const QString &user)
{
    m_userName = user;
    emit logMessage("客户端用户名设置为: " + user);
}

void ServerWorker::onSocketDisconnected()
{
    emit logMessage("客户端断开连接: " + m_userName);
    emit disconnectFromClient();
}

void ServerWorker::onReadyRead()
{
    QByteArray jsonData;
    QDataStream socketStream(m_serverSocket);
    socketStream.setVersion(QDataStream::Qt_6_9);

    // 循环读取所有可用数据
    while (m_serverSocket->bytesAvailable() > 0) {
        socketStream.startTransaction();
        socketStream >> jsonData;

        if (socketStream.commitTransaction()) {
            QJsonParseError parseError;
            const QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);

            if (parseError.error == QJsonParseError::NoError && jsonDoc.isObject()) {
                emit logMessage("收到客户端数据: " + QString::fromUtf8(jsonData));
                emit jsonReceived(this, jsonDoc.object());
            } else {
                emit logMessage("JSON解析失败: " + parseError.errorString() + " 数据: " + QString::fromUtf8(jsonData));
            }
        } else {
            qDebug() << "等待完整的JSON数据";
            break;
        }
    }
}

void ServerWorker::sendMessage(const QString &text, const QString &type)
{
    if (m_serverSocket->state() != QAbstractSocket::ConnectedState) {
        emit logMessage("发送失败：客户端未连接");
        return;
    }

    QString trimmedText = text.trimmed();
    if (trimmedText.isEmpty()) {
        emit logMessage("发送失败：消息内容为空");
        return;
    }

    QJsonObject message;
    message["type"] = type;
    message["text"] = trimmedText;

    sendJson(message);
}

void ServerWorker::sendJson(const QJsonObject &json)
{
    // 修复：和读取一致，用QDataStream封装发送
    QByteArray jsonData = QJsonDocument(json).toJson(QJsonDocument::Compact);
    QDataStream socketStream(m_serverSocket);
    socketStream.setVersion(QDataStream::Qt_6_9);
    socketStream << jsonData;
    m_serverSocket->flush(); // 强制刷出数据
    qDebug() << "发送到客户端 " << m_userName << "：" << jsonData;
}
