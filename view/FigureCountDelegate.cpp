#include "FigureCountDelegate.h"
#include <QPainter>
#include <QModelIndex>
#include <QApplication>
#include <QStyle>

FigureCountDelegate::FigureCountDelegate(int kindColumn, QObject *parent)
    : QStyledItemDelegate(parent), m_kindColumn(kindColumn) {}

void FigureCountDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                                const QModelIndex &index) const {
    if (index.column() == 1) {
        int kind = index.data().toInt();
        QString text = (kind == 0 ? "прямоугольник" : kind == 1 ? "эллипс" : "многоугольник");
        QStyleOptionViewItem opt = option;
        initStyleOption(&opt, index);
        opt.text = text;
        QApplication::style()->drawControl(QStyle::CE_ItemViewItem, &opt, painter);
        return;
    }

    if (index.column() == 2) {
        int count = index.data().toInt();
        int kind = index.sibling(index.row(), m_kindColumn).data().toInt();
        QStyleOptionViewItem opt = option;
        initStyleOption(&opt, index);
        opt.text.clear();
        QApplication::style()->drawControl(QStyle::CE_ItemViewItem, &opt, painter);

        int icons = 0;
        if (count >= 1 && count <= 3) icons = 1;
        else if (count >= 4 && count <= 10) icons = 2;
        else if (count > 10) icons = 3;

        QRect cell = option.rect;
        int sz = qMin(cell.width(), cell.height()) / 2;
        int sx = cell.left() + (cell.width() - icons * sz) / 2;
        int sy = cell.top() + (cell.height() - sz) / 2;
        for (int i = 0; i < icons; ++i) {
            drawIcon(painter, QRect(sx + i * sz, sy, sz, sz), kind);
        }
        return;
    }

    QStyledItemDelegate::paint(painter, option, index);
}

void FigureCountDelegate::drawIcon(QPainter *painter, const QRect &r, int kind) const {
    painter->setPen(QPen(Qt::black, 1));
    painter->setBrush(Qt::lightGray);
    if (kind == 0) painter->drawRect(r);
    else if (kind == 1) painter->drawEllipse(r);
    else {
        QPolygonF p;
        p << QPointF(r.center().x(), r.top())
          << QPointF(r.right(), r.bottom())
          << QPointF(r.left(), r.bottom());
        painter->drawPolygon(p);
    }
}