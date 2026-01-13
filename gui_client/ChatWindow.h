#ifndef CHATWINDOW_H
#define CHATWINDOW_H

#include <QMainWindow>
#include <QListView>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSplitter>
#include <QTimer>
#include <QSystemTrayIcon>

#include "NetworkManager.h"
#include "MessageModel.h"
#include "MessageDelegate.h"

class ChatWindow : public QMainWindow
{
    Q_OBJECT

public:
    ChatWindow(const QString& username, const QString& password, QWidget *parent = nullptr);

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void sendMessage();
    void onMessageReceived(const QString& message);
    void onConnected();
    void onDisconnected();
    void onLoginResult(bool success, const QString& message);
    void showCommands();

private:
    void setupUI();
    void setupSystemTray();
    void addSystemMessage(const QString& message);
    void showConnectionStatus(bool connected);
    
    // UI Components
    QWidget* centralWidget;
    QSplitter* mainSplitter;
    QListView* messagesView;
    QLineEdit* messageInput;
    QPushButton* sendButton;
    QLabel* statusLabel;
    QLabel* usersLabel;
    QPushButton* commandsButton;
    
    // Models and Network
    NetworkManager* networkManager;
    MessageModel* messageModel;
    MessageDelegate* messageDelegate;
    
    // User info
    QString currentUsername;
    QString currentPassword;
    
    // System tray
    QSystemTrayIcon* trayIcon;
    QTimer* reconnectTimer;
};

#endif // CHATWINDOW_H
