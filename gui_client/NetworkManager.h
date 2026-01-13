#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include <QObject>

class NetworkManagerPrivate;

class NetworkManager : public QObject
{
    Q_OBJECT

public:
    explicit NetworkManager(QObject *parent = nullptr);
    ~NetworkManager();
    
    void connectToServer(const QString& host = "localhost", quint16 port = 12345);
    void sendMessage(const QString& message);
    void login(const QString& username, const QString& password);
    bool isConnected() const;

signals:
    void messageReceived(const QString& message);
    void connected();
    void disconnected();
    void loginResult(bool success, const QString& message);

private:
    NetworkManagerPrivate* d;
};

#endif // NETWORKMANAGER_H
