#pragma once
#include <QGraphicsScene>
#include <QGraphicsLineItem>
#include <QMap>
#include "GraphicFigure.h"

class FigureCanvasScene : public QGraphicsScene {
    Q_OBJECT
public:
    explicit FigureCanvasScene(QObject *parent = nullptr);

    void beginAddFigure(GraphicFigure::FigureKind kind, qreal w, qreal h, int sides);
    void setLinkMode(bool enable);

    void removeLinksForFigure(int dbId);
    void clearAll();

signals:
    void figureCreated(int dbId, GraphicFigure::FigureKind kind);
    void linkCreated(int firstId, int secondId);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;

private:
    void refreshLinks();

    GraphicFigure::FigureKind m_pendingKind;
    qreal m_pendingW;
    qreal m_pendingH;
    int m_pendingSides;
    bool m_adding;
    bool m_linking;
    GraphicFigure *m_firstForLink;
    QGraphicsLineItem *m_previewLine;

    QMap<QPair<int,int>, QGraphicsLineItem*> m_linkLines;
};