#include "MessageModel.h"
#include <QTime>
#include <QDebug>

MessageModel::MessageModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int MessageModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return messages.count();
}

QVariant MessageModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= messages.count())
        return QVariant();
    
    if (role == Qt::DisplayRole) {
        return QVariant::fromValue(messages.at(index.row()));
    }
    
    return QVariant();
}

void MessageModel::addMessage(UserType user, const QString &text, const QString &timestamp)
{
    beginInsertRows(QModelIndex(), messages.count(), messages.count());
    
    ChatMessage msg;
    msg.user = user;
    msg.text = text;
    msg.timestamp = timestamp.isEmpty() ? QTime::currentTime().toString("hh:mm") : timestamp;
    
    messages.append(msg);
    endInsertRows();
    
    // Debug output to verify messages are being added
    qDebug() << "Added message:" << text << "from user type:" << user;
}
