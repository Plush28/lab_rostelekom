#pragma once
#include <QStyledItemDelegate>

class FigureCountDelegate : public QStyledItemDelegate {
public:
    explicit FigureCountDelegate(int kindColumn, QObject *parent = nullptr);

    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override;

private:
    int m_kindColumn;
    void drawIcon(QPainter *painter, const QRect &rect, int kind) const;
};