#include <QApplication>
#include "LoginDialog.h"
#include "ChatWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    app.setApplicationName("RealChat");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("YourName");
    
    // Show login dialog first
    LoginDialog loginDialog;
    if (loginDialog.exec() == QDialog::Accepted) {
        // Get login credentials
        QString username = loginDialog.getUsername();
        QString password = loginDialog.getPassword();
        
        // Create and show main chat window
        ChatWindow* chatWindow = new ChatWindow(username, password);
        chatWindow->show();
        
        return app.exec();
    }
    
    return 0;
}
