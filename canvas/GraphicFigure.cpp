#include "GraphicFigure.h"
#include <QPainter>
#include <QStyleOption>
#include <QPolygonF>
#include <QGraphicsScene>
#include <cmath>

GraphicFigure::GraphicFigure(FigureKind kind, qreal w, qreal h, int sides, QGraphicsItem *parent)
    : QGraphicsItem(parent), m_kind(kind), m_w(w), m_h(h), m_sides(sides), m_dbId(-1) {
    setFlag(QGraphicsItem::ItemIsSelectable);
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);
}

GraphicFigure::FigureKind GraphicFigure::kind() const { return m_kind; }
void GraphicFigure::setKind(FigureKind k) { m_kind = k; update(); }
void GraphicFigure::assignDbId(int id) { m_dbId = id; }
int GraphicFigure::dbId() const { return m_dbId; }
int GraphicFigure::sides() const { return m_sides; }
void GraphicFigure::setSides(int s) { m_sides = s; update(); }

QRectF GraphicFigure::boundingRect() const {
    return QRectF(-m_w / 2, -m_h / 2, m_w, m_h);
}

void GraphicFigure::paint(QPainter *painter, const QStyleOptionGraphicsItem *opt, QWidget *) {
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush((opt->state & QStyle::State_Selected) ? Qt::lightGray : Qt::white);

    if (m_kind == Rect) {
        painter->drawRect(boundingRect());
    } else if (m_kind == Oval) {
        painter->drawEllipse(boundingRect());
    } else {
        int n = qMax(3, qMin(8, m_sides));
        QPolygonF poly;
        qreal cx = 0;
        qreal cy = 0;
        qreal rx = m_w / 2;
        qreal ry = m_h / 2;
        for (int i = 0; i < n; ++i) {
            qreal angle = -M_PI / 2 + 2 * M_PI * i / n;
            poly << QPointF(cx + rx * cos(angle), cy + ry * sin(angle));
        }
        painter->drawPolygon(poly);
    }
}

QVariant GraphicFigure::itemChange(GraphicsItemChange change, const QVariant &value) {
    if (change == ItemPositionHasChanged) {
        if (scene()) scene()->update();
    }
    return QGraphicsItem::itemChange(change, value);
}