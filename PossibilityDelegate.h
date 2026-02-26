#ifndef POSSIBILITYDELEGATE_H
#define POSSIBILITYDELEGATE_H

#include <QStyledItemDelegate>
#include <QPainter>
#include <QStyleOptionButton>
#include <QApplication>

class PossibilityDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit PossibilityDelegate(QObject *parent = nullptr);

    // 重写核心方法
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;

private:
    // 内部绘制按钮样式
    void drawPossibilityButton(QPainter* painter, const QRect& rect, int value, bool isPressed) const;
};

#endif // POSSIBILITYDELEGATE_H
