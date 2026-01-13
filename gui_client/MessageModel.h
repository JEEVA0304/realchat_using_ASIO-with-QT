#ifndef MESSAGEMODEL_H
#define MESSAGEMODEL_H

#include <QAbstractListModel>
#include <QTime>
#include <QString>

enum UserType {
    USER_ME = 0,
    USER_THEM = 1,
    USER_SYSTEM = 2
};

struct ChatMessage {
    UserType user;
    QString text;
    QString timestamp;
};

Q_DECLARE_METATYPE(ChatMessage)

class MessageModel : public QAbstractListModel
{
    Q_OBJECT

public:
    explicit MessageModel(QObject *parent = nullptr);
    
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    
    void addMessage(UserType user, const QString &text, const QString &timestamp = QString());

private:
    QList<ChatMessage> messages;
};

#endif // MESSAGEMODEL_H
