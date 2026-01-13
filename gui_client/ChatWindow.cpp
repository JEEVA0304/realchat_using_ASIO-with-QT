#include "ChatWindow.h"
#include "MessageModel.h"
#include "MessageDelegate.h"
#include "NetworkManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QListView>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QTimer>
#include <QScrollBar>
#include <QSplitter>
#include <QGroupBox>
#include <QApplication>
#include <QCloseEvent>
#include <QTime>

ChatWindow::ChatWindow(const QString& username, const QString& password, QWidget *parent)
    : QMainWindow(parent), currentUsername(username), currentPassword(password)
{
    setupUI();
    
    // Initialize network manager
    networkManager = new NetworkManager(this);
    
    // Connect network signals
    connect(networkManager, &NetworkManager::messageReceived, this, &ChatWindow::onMessageReceived);
    connect(networkManager, &NetworkManager::connected, this, &ChatWindow::onConnected);
    connect(networkManager, &NetworkManager::disconnected, this, &ChatWindow::onDisconnected);
    connect(networkManager, &NetworkManager::loginResult, this, &ChatWindow::onLoginResult);
    
    // Connect to server
    addSystemMessage("Connecting to server...");
    networkManager->connectToServer("localhost", 12345);
    
    showConnectionStatus(false);
}

void ChatWindow::setupUI()
{
    setWindowTitle("RealChat - " + currentUsername);
    setMinimumSize(500, 600);
    resize(700, 700);
    
    // Central widget with splitter
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    mainSplitter = new QSplitter(Qt::Horizontal, this);
    
    // Left panel - Chat messages
    auto* leftPanel = new QWidget();
    auto* leftLayout = new QVBoxLayout(leftPanel);
    
    // Messages display
    messagesView = new QListView(this);
    messagesView->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    messagesView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    messagesView->setWordWrap(true);
    messagesView->setResizeMode(QListView::Adjust);
    messagesView->setSelectionMode(QAbstractItemView::NoSelection);
    
    // Set up model and delegate
    messageModel = new MessageModel(this);
    messageDelegate = new MessageDelegate(this);
    
    messagesView->setModel(messageModel);
    messagesView->setItemDelegate(messageDelegate);
    
    // Input area
    auto* inputWidget = new QWidget();
    auto* inputLayout = new QHBoxLayout(inputWidget);
    inputLayout->setContentsMargins(5, 5, 5, 5);
    
    messageInput = new QLineEdit(this);
    // In setupUI(), right after messageInput = new QLineEdit(this);
messageInput->setStyleSheet("QLineEdit { color: black; background-color: white; }");

    messageInput->setPlaceholderText("Type a message... (/help for commands)");
    messageInput->setMinimumHeight(40);
    messageInput->setEnabled(false);
    
    sendButton = new QPushButton("Send", this);
    sendButton->setMinimumSize(70, 40);
    sendButton->setEnabled(false);
    
    inputLayout->addWidget(messageInput, 1);
    inputLayout->addWidget(sendButton);
    
    leftLayout->addWidget(messagesView, 1);
    leftLayout->addWidget(inputWidget);
    
    // Right panel - Status and controls
    auto* rightPanel = new QWidget();
    rightPanel->setMaximumWidth(200);
    auto* rightLayout = new QVBoxLayout(rightPanel);
    
    // Connection status
    auto* statusGroup = new QGroupBox("Connection");
    auto* statusLayout = new QVBoxLayout(statusGroup);
    statusLabel = new QLabel("Disconnected");
    statusLabel->setStyleSheet("color: red; font-weight: bold;");
    statusLayout->addWidget(statusLabel);
    
    // Online users
    auto* usersGroup = new QGroupBox("Online Users");
    auto* usersLayout = new QVBoxLayout(usersGroup);
    usersLabel = new QLabel("Not connected");
    usersLabel->setWordWrap(true);
    usersLayout->addWidget(usersLabel);
    
    // Commands
    auto* commandsGroup = new QGroupBox("Commands");
    auto* commandsLayout = new QVBoxLayout(commandsGroup);
    
    auto* helpButton = new QPushButton("Show Help");
    auto* listButton = new QPushButton("Refresh Users");
    auto* historyButton = new QPushButton("Load History");
    
    commandsLayout->addWidget(helpButton);
    commandsLayout->addWidget(listButton);
    commandsLayout->addWidget(historyButton);
    
    rightLayout->addWidget(statusGroup);
    rightLayout->addWidget(usersGroup);
    rightLayout->addWidget(commandsGroup);
    rightLayout->addStretch();
    
    // Add panels to splitter
    mainSplitter->addWidget(leftPanel);
    mainSplitter->addWidget(rightPanel);
    mainSplitter->setSizes({500, 200});
    
    // Main layout
    auto* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->addWidget(mainSplitter);
    
    // Connect signals
    connect(sendButton, &QPushButton::clicked, this, &ChatWindow::sendMessage);
    connect(messageInput, &QLineEdit::returnPressed, this, &ChatWindow::sendMessage);
    connect(helpButton, &QPushButton::clicked, this, &ChatWindow::showCommands);
    connect(listButton, &QPushButton::clicked, [this]() {
        if (networkManager->isConnected()) {
            networkManager->sendMessage("/list");
        }
    });
    connect(historyButton, &QPushButton::clicked, [this]() {
        if (networkManager->isConnected()) {
            networkManager->sendMessage("/history");
        }
    });
    
    // Auto-scroll to bottom
    connect(messageModel, &QAbstractListModel::rowsInserted, this, [this]() {
        QTimer::singleShot(50, [this]() {
            messagesView->scrollToBottom();
        });
    });
    
    // Apply WhatsApp-style theme
    setStyleSheet(R"(
        QMainWindow {
            background-color: #f0f2f5;
        }
        QListView {
            background-color: #e5ddd5;
            border: none;
            outline: none;
            padding: 10px;
        }
        QLineEdit {
            border: 2px solid #d1d7db;
            border-radius: 20px;
            padding: 8px 15px;
            font-size: 14px;
            background-color: white;
        }
        QLineEdit:focus {
            border-color: #25D366;
        }
        QPushButton {
            background-color: #25D366;
            color: white;
            border: none;
            border-radius: 20px;
            font-weight: bold;
            font-size: 13px;
        }
        QPushButton:hover {
            background-color: #1ea952;
        }
        QPushButton:disabled {
            background-color: #cccccc;
            color: #666666;
        }
        QGroupBox {
            font-weight: bold;
            border: 2px solid #d1d7db;
            border-radius: 8px;
            margin-top: 10px;
            padding-top: 10px;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 10px 0 10px;
        }
    )");
}
void ChatWindow::sendMessage()
{
    QString message = messageInput->text().trimmed();
    if (message.isEmpty() || !networkManager->isConnected()) return;
    
    qDebug() << "Sending:" << message;  // Add debug output
    
    // Handle local commands
    if (message == "/help") {
        showCommands();
        messageInput->clear();
        return;
    }
    
    // Send to server
    networkManager->sendMessage(message);
    messageInput->clear();
}

void ChatWindow::onMessageReceived(const QString& message)
{
    qDebug() << "Received:" << message;  // Add debug output
    
    // Parse server responses based on your protocol [file:111]
    if (message.contains("Recent Chat History") || message.contains("End History")) {
        addSystemMessage(message);
    }
    else if (message.startsWith("Online users: ")) {
        QString usersList = message.mid(14);
        usersLabel->setText(usersList.isEmpty() ? "No users online" : usersList);
    }
    else if (message.startsWith("[PM from ")) {
        messageModel->addMessage(USER_THEM, message, QTime::currentTime().toString("hh:mm"));
    }
    else if (message.startsWith("[PM to ")) {
        messageModel->addMessage(USER_ME, message, QTime::currentTime().toString("hh:mm"));
    }
    else if (message.contains("]: ")) {
        // Regular chat message [username]: message [file:111]
        int colonPos = message.indexOf("]: ");
        if (colonPos != -1) {
            QString sender = message.left(colonPos + 1); // Get [username]
            QString content = message.mid(colonPos + 3);
            
            // Check if message is from current user
            QString myPrefix = "[" + currentUsername + "]";
            UserType userType = sender == myPrefix ? USER_ME : USER_THEM;
            
            // Display the message
            messageModel->addMessage(userType, sender + ": " + content, 
                                   QTime::currentTime().toString("hh:mm"));
        }
    }
    else if (message.contains("joined") || message.contains("left")) {
        addSystemMessage(message);
        // Refresh user list
        QTimer::singleShot(500, [this]() {
            if (networkManager && networkManager->isConnected()) {
                networkManager->sendMessage("/list");
            }
        });
    }
    else {
        addSystemMessage(message);
    }
}


void ChatWindow::onConnected()
{
    showConnectionStatus(true);
    addSystemMessage("✓ Connected! Logging in...");
    networkManager->login(currentUsername, currentPassword);
}

void ChatWindow::onDisconnected()
{
    showConnectionStatus(false);
    addSystemMessage("✗ Connection lost. Reconnecting...");
}

void ChatWindow::onLoginResult(bool success, const QString& message)
{
    if (success) {
        addSystemMessage("✓ " + message);
        sendButton->setEnabled(true);
        messageInput->setEnabled(true);
        messageInput->setFocus();
        
        // Load initial data
        QTimer::singleShot(1000, [this]() {
            networkManager->sendMessage("/list");
        });
    } else {
        addSystemMessage("✗ Login failed: " + message);
        QMessageBox::critical(this, "Login Failed", message);
    }
}

void ChatWindow::showCommands()
{
    QString help = R"(Available Commands:

• Regular message: Just type and press Enter
• /msg <username> <message> - Private message
• /list - Show online users
• /history - Load recent messages
• /help - Show this help

Your server supports all these commands!)";
    
    QMessageBox::information(this, "Chat Commands", help);
}

void ChatWindow::addSystemMessage(const QString& message)
{
    messageModel->addMessage(USER_SYSTEM, message, QTime::currentTime().toString("hh:mm"));
}

void ChatWindow::showConnectionStatus(bool connected)
{
    if (connected) {
        statusLabel->setText("Connected");
        statusLabel->setStyleSheet("color: #25D366; font-weight: bold;");
    } else {
        statusLabel->setText("Disconnected");
        statusLabel->setStyleSheet("color: #e53e3e; font-weight: bold;");
        usersLabel->setText("Not connected");
    }
}

void ChatWindow::setupSystemTray() {}
void ChatWindow::closeEvent(QCloseEvent *event) { event->accept(); }
