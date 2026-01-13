#include "NetworkManager.h"
#include <QTcpSocket>
#include <QTimer>
#include <QDebug>

class NetworkManagerPrivate
{
public:
    QTcpSocket* socket;
    QTimer* reconnectTimer;
    QString pendingLogin;
    bool loginSent;
    QString currentHost;
    quint16 currentPort;
};

NetworkManager::NetworkManager(QObject *parent)
    : QObject(parent), d(new NetworkManagerPrivate)
{
    d->socket = new QTcpSocket(this);
    d->reconnectTimer = new QTimer(this);
    d->reconnectTimer->setSingleShot(true);
    d->reconnectTimer->setInterval(3000);
    d->loginSent = false;
    d->currentHost = "localhost";
    d->currentPort = 12345;
    
    // Connect socket signals
    connect(d->socket, &QTcpSocket::connected, this, [this]() {
        qDebug() << "Connected to server";
        emit connected();
        
        // Send pending login if available
        if (!d->pendingLogin.isEmpty() && !d->loginSent) {
            sendMessage(d->pendingLogin);
            d->loginSent = true;
        }
    });
    
    connect(d->socket, &QTcpSocket::disconnected, this, [this]() {
        qDebug() << "Disconnected from server";
        d->loginSent = false;
        emit disconnected();
        d->reconnectTimer->start();
    });
    
    connect(d->socket, &QTcpSocket::readyRead, this, [this]() {
        while (d->socket->canReadLine()) {
            QString message = QString::fromUtf8(d->socket->readLine()).trimmed();
            
            // Handle login responses
            if (message.contains("Logged in") || message.contains("Registered")) {
                emit loginResult(true, message);
            } else if (message.contains("Invalid credentials") || message.contains("username taken")) {
                emit loginResult(false, message);
            } else {
                emit messageReceived(message);
            }
        }
    });
    
    connect(d->socket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::errorOccurred),
            this, [this]() {
        qDebug() << "Socket error:" << d->socket->errorString();
        d->reconnectTimer->start();
    });
    
    connect(d->reconnectTimer, &QTimer::timeout, this, [this]() {
        if (!isConnected()) {
            connectToServer(d->currentHost, d->currentPort);
        }
    });
}

void NetworkManager::connectToServer(const QString& host, quint16 port)
{
    d->currentHost = host;
    d->currentPort = port;
    
    if (d->socket->state() != QAbstractSocket::ConnectedState) {
        qDebug() << "Connecting to" << host << ":" << port;
        d->socket->connectToHost(host, port);
    }
}

void NetworkManager::sendMessage(const QString& message)
{
    if (isConnected()) {
        d->socket->write((message + "\n").toUtf8());
        qDebug() << "Sent:" << message;
    }
}

void NetworkManager::login(const QString& username, const QString& password)
{
    d->pendingLogin = QString("LOGIN %1 %2").arg(username, password);
    if (isConnected() && !d->loginSent) {
        sendMessage(d->pendingLogin);
        d->loginSent = true;
    }
}

bool NetworkManager::isConnected() const
{
    return d->socket->state() == QAbstractSocket::ConnectedState;
}

NetworkManager::~NetworkManager()
{
    delete d;
}
