#pragma once
#include <QGraphicsItem>

class GraphicFigure : public QGraphicsItem {
public:
    enum FigureKind { Rect = 0, Oval = 1, Triangle = 2 };

    GraphicFigure(FigureKind kind, qreal w, qreal h, int sides = 3, QGraphicsItem *parent = nullptr);

    FigureKind kind() const;
    void setKind(FigureKind k);
    void assignDbId(int id);
    int dbId() const;
    int sides() const;
    void setSides(int s);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *opt, QWidget *w) override;

protected:
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;

private:
    FigureKind m_kind;
    qreal m_w;
    qreal m_h;
    int m_sides;
    int m_dbId;
};