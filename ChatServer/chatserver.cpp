#include "chatserver.h"
#include "serverworker.h"
#include <QJsonValue>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>

ChatServer::ChatServer(QObject *parent)
    : QTcpServer(parent)
{
    emit logMessage("聊天室服务器初始化完成");
}

ChatServer::~ChatServer()
{
    stopServer(); // 停止服务器时断开所有客户端
}

void ChatServer::incomingConnection(qintptr socketDescriptor)
{
    emit logMessage("新客户端连接，socket描述符: " + QString::number(socketDescriptor));

    ServerWorker *worker = new ServerWorker(this);
    if (!worker->setSocketDescriptor(socketDescriptor)) {
        worker->deleteLater();
        emit logMessage("客户端连接失败：socket描述符设置失败");
        return;
    }

    // 连接worker信号
    connect(worker, &ServerWorker::logMessage, this, &ChatServer::logMessage);
    connect(worker, &ServerWorker::jsonReceived, this, &ChatServer::jsonReceived);
    connect(worker, &ServerWorker::disconnectFromClient, this, [this, worker]() {
        userDisconnected(worker);
    });

    m_clients.append(worker);
    emit logMessage("客户端添加到列表，当前在线数: " + QString::number(m_clients.size()));
}

void ChatServer::broadcast(const QJsonObject &message, ServerWorker *exclude)
{
    emit logMessage("广播消息，排除客户端: " + (exclude ? exclude->userName() : "无"));

    for (ServerWorker *worker : m_clients) {
        // 排除指定客户端（避免自己收到自己的消息）
        if (worker != exclude) {
            worker->sendJson(message);
        }
    }
}

void ChatServer::stopServer()
{
    emit logMessage("停止服务器，断开所有客户端连接");

    // 断开所有客户端
    for (ServerWorker *worker : m_clients) {
        worker->socket()->disconnectFromHost();
        worker->deleteLater();
    }
    m_clients.clear();

    // 停止监听
    if (isListening()) {
        close();
        emit logMessage("服务器已停止监听");
    }
}

void ChatServer::jsonReceived(ServerWorker *sender, const QJsonObject &docObj)
{
    const QJsonValue typeVal = docObj.value("type");
    if (typeVal.isNull() || !typeVal.isString()) {
        emit logMessage("无效的消息类型：非字符串类型");
        return;
    }

    QString type = typeVal.toString().toLower();
    emit logMessage("收到客户端消息类型: " + type + " 发送者: " + sender->userName());

    if (type == "message") {
        // 处理普通消息
        const QJsonValue textVal = docObj.value("text");
        if (textVal.isNull() || !textVal.isString()) {
            emit logMessage("普通消息格式错误：text字段无效");
            return;
        }

        QString text = textVal.toString().trimmed();
        if (text.isEmpty()) {
            emit logMessage("普通消息内容为空");
            return;
        }

        // 构造广播消息（包含发送者）
        QJsonObject message;
        message["type"] = "message";
        message["text"] = text;
        message["sender"] = sender->userName();

        // 广播给所有客户端（排除发送者）
        broadcast(message, sender);

    } else if (type == "login") {
        // 处理登录消息
        const QJsonValue usernameVal = docObj.value("text");
        if (usernameVal.isNull() || !usernameVal.isString()) {
            emit logMessage("登录消息格式错误：username字段无效");
            return;
        }

        QString username = usernameVal.toString().trimmed();
        if (username.isEmpty()) {
            emit logMessage("登录用户名为空");
            return;
        }

        // 设置客户端用户名
        sender->setUserName(username);

        // 广播新用户加入
        QJsonObject newUserMsg;
        newUserMsg["type"] = "newuser";
        newUserMsg["username"] = username;
        broadcast(newUserMsg, sender);

        // 给新登录用户发送在线列表
        QJsonObject userListMsg;
        userListMsg["type"] = "userlist";
        QJsonArray userArray;

        for (ServerWorker *worker : m_clients) {
            if (!worker->userName().isEmpty()) {
                userArray.append(worker->userName()); // 纯用户名，去掉*
            }
        }

        userListMsg["userlist"] = userArray;
        sender->sendJson(userListMsg);

    } else {
        emit logMessage("未知的消息类型: " + type);
    }
}

void ChatServer::userDisconnected(ServerWorker *sender)
{
    // 从列表中移除客户端
    m_clients.removeAll(sender);
    emit logMessage("客户端已移除，当前在线数: " + QString::number(m_clients.size()));

    // 广播用户离开
    const QString userName = sender->userName();
    if (!userName.isEmpty()) {
        QJsonObject disconnectedMsg;
        disconnectedMsg["type"] = "userdisconnected";
        disconnectedMsg["username"] = userName;
        broadcast(disconnectedMsg);
    }

    // 清理资源
    sender->deleteLater();
}
