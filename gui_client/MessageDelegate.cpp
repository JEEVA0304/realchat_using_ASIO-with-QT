#include "MessageDelegate.h"
#include "MessageModel.h"
#include <QPainter>
#include <QTextDocument>
#include <QApplication>

MessageDelegate::MessageDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

void MessageDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    auto variant = index.data(Qt::DisplayRole);
    if (!variant.canConvert<ChatMessage>()) {
        QStyledItemDelegate::paint(painter, option, index);
        return;
    }
    
    ChatMessage msg = variant.value<ChatMessage>();
    
    painter->save();
    
    // Set colors based on message type
    QColor bgColor, textColor;
    if (msg.user == USER_ME) {
        bgColor = QColor("#DCF8C6");  // Light green for sent messages
        textColor = Qt::black;
    } else if (msg.user == USER_THEM) {
        bgColor = Qt::white;          // White for received messages
        textColor = Qt::black;
    } else {
        bgColor = QColor("#FFF2CC");  // Light yellow for system messages
        textColor = QColor("#666666");
    }
    
    // Draw background
    QRect rect = option.rect.adjusted(10, 2, -10, -2);
    painter->setBrush(bgColor);
    painter->setPen(Qt::NoPen);
    painter->drawRoundedRect(rect, 8, 8);
    
    // Draw text
    painter->setPen(textColor);
    painter->drawText(rect.adjusted(10, 5, -10, -5), 
                     Qt::AlignLeft | Qt::AlignTop | Qt::TextWordWrap, 
                     msg.text);
    
    // Draw timestamp
    QFont smallFont = painter->font();
    smallFont.setPointSize(smallFont.pointSize() - 2);
    painter->setFont(smallFont);
    painter->setPen(QColor("#888888"));
    painter->drawText(rect.adjusted(10, -20, -10, -5), 
                     Qt::AlignRight | Qt::AlignBottom, 
                     msg.timestamp);
    
    painter->restore();
}

QSize MessageDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    auto variant = index.data(Qt::DisplayRole);
    if (!variant.canConvert<ChatMessage>()) {
        return QStyledItemDelegate::sizeHint(option, index);
    }
    
    ChatMessage msg = variant.value<ChatMessage>();
    
    // Calculate height based on text length
    QFontMetrics fm(option.font);
    int textWidth = option.rect.width() - 40; // Account for margins
    QRect textRect = fm.boundingRect(QRect(0, 0, textWidth, 0), 
                                   Qt::TextWordWrap, msg.text);
    
    return QSize(option.rect.width(), textRect.height() + 40); // Add padding
}
