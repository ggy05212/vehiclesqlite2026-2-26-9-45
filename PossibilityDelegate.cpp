#include "PossibilityDelegate.h"

PossibilityDelegate::PossibilityDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{}

void PossibilityDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);

    // 去除默认选中背景干扰
    QStyleOptionViewItem opt = option;
    initStyleOption(&opt, index);

    // 获取概率值
    bool ok = false;
    int value = index.data(Qt::DisplayRole).toInt(&ok);
    QString text;
    if (ok && value >= 0 && value <= 100) {
        text = QString("%1%").arg(value);
    } else {
        text = "无效值";
        value = -1;
    }

    // 计算按钮绘制区域（居中）
    QRect btnRect = QRect(
        opt.rect.center().x() - 45,
        opt.rect.center().y() - 13,
        90, 26
    );

    // 判断按压状态
    bool isPressed = opt.state & QStyle::State_Sunken;
    drawPossibilityButton(painter, btnRect, value, isPressed);

    // 绘制文本
    painter->setPen(Qt::white);
    if ((ok && value < 70) || !ok) {
        painter->setPen(Qt::black);
    }
    painter->drawText(btnRect, Qt::AlignCenter, text);

    painter->restore();
}

QSize PossibilityDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED(option);
    Q_UNUSED(index);
    return QSize(100, 36);
}

void PossibilityDelegate::drawPossibilityButton(QPainter* painter, const QRect& rect, int value, bool isPressed) const
{
    QColor bgColor, borderColor;
    // 匹配原有的样式配色
    if (value == -1) {
        bgColor = isPressed ? QColor(200,200,200) : QColor(220,220,220);
        borderColor = isPressed ? QColor(150,150,150) : QColor(180,180,180);
    } else if (value >= 70) {
        bgColor = isPressed ? QColor(220,80,80) : QColor(255,102,102);
        borderColor = isPressed ? QColor(150,30,30) : QColor(204,51,51);
    } else if (value >= 30) {
        bgColor = isPressed ? QColor(220,200,120) : QColor(255,230,153);
        borderColor = isPressed ? QColor(180,150,50) : QColor(204,180,80);
    } else {
        bgColor = isPressed ? QColor(120,220,120) : QColor(153,255,153);
        borderColor = isPressed ? QColor(50,180,50) : QColor(80,204,80);
    }

    // 绘制圆角矩形按钮
    painter->setBrush(bgColor);
    painter->setPen(QPen(borderColor, 2));
    painter->drawRoundedRect(rect, 4, 4);
}
