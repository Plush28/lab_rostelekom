#include "FigureCanvasScene.h"
#include <QGraphicsSceneMouseEvent>
#include <QPen>

FigureCanvasScene::FigureCanvasScene(QObject *parent)
    : QGraphicsScene(parent), m_pendingW(60), m_pendingH(40), m_pendingSides(3),
      m_adding(false), m_linking(false),
      m_firstForLink(nullptr), m_previewLine(nullptr) {}

void FigureCanvasScene::beginAddFigure(GraphicFigure::FigureKind kind, qreal w, qreal h, int sides) {
    m_pendingKind = kind;
    m_pendingW = w;
    m_pendingH = h;
    m_pendingSides = sides;
    m_adding = true;
    m_linking = false;
}

void FigureCanvasScene::setLinkMode(bool enable) {
    m_linking = enable;
    m_adding = false;
    if (!enable) m_firstForLink = nullptr;
}

void FigureCanvasScene::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (m_adding) {
        if (!event->scenePos().isNull()) {
            auto *fig = new GraphicFigure(m_pendingKind, m_pendingW, m_pendingH, m_pendingSides);
            fig->setPos(event->scenePos());
            addItem(fig);
            emit figureCreated(-1, m_pendingKind);
        }
        m_adding = false;
    } else if (m_linking) {
        auto *item = dynamic_cast<GraphicFigure*>(itemAt(event->scenePos(), QTransform()));
        if (item) {
            if (!m_firstForLink) {
                m_firstForLink = item;
                item->setSelected(true);
            } else {
                if (m_firstForLink != item) {
                    int a = m_firstForLink->dbId();
                    int b = item->dbId();
                    auto *line = addLine(QLineF(m_firstForLink->pos(), item->pos()),
                                         QPen(Qt::black, 2));
                    m_linkLines[qMakePair(a, b)] = line;
                    emit linkCreated(a, b);
                }
                m_firstForLink->setSelected(false);
                m_firstForLink = nullptr;
            }
        }
    } else {
        QGraphicsScene::mousePressEvent(event);
    }
}

void FigureCanvasScene::mouseMoveEvent(QGraphicsSceneMouseEvent *event) {
    if (m_linking && m_firstForLink) {
        if (m_previewLine) {
            removeItem(m_previewLine);
            delete m_previewLine;
        }
        m_previewLine = addLine(QLineF(m_firstForLink->pos(), event->scenePos()),
                                QPen(Qt::gray, 2, Qt::DashLine));
    } else {
        QGraphicsScene::mouseMoveEvent(event);
        refreshLinks();
    }
}

void FigureCanvasScene::mouseReleaseEvent(QGraphicsSceneMouseEvent *event) {
    if (m_previewLine) {
        removeItem(m_previewLine);
        delete m_previewLine;
        m_previewLine = nullptr;
    }
    QGraphicsScene::mouseReleaseEvent(event);
}

void FigureCanvasScene::refreshLinks() {
    QMap<int, GraphicFigure*> byId;
    for (QGraphicsItem *it : items()) {
        auto *f = dynamic_cast<GraphicFigure*>(it);
        if (f) byId[f->dbId()] = f;
    }
    for (auto it = m_linkLines.begin(); it != m_linkLines.end(); ++it) {
        int a = it.key().first;
        int b = it.key().second;
        if (byId.contains(a) && byId.contains(b)) {
            it.value()->setLine(QLineF(byId[a]->pos(), byId[b]->pos()));
        }
    }
}

void FigureCanvasScene::removeLinksForFigure(int dbId) {
    for (auto it = m_linkLines.begin(); it != m_linkLines.end(); ) {
        int a = it.key().first;
        int b = it.key().second;
        if (a == dbId || b == dbId) {
            removeItem(it.value());
            delete it.value();
            it = m_linkLines.erase(it);
        } else {
            ++it;
        }
    }
}

void FigureCanvasScene::clearAll() {
    for (auto *line : m_linkLines) {
        removeItem(line);
        delete line;
    }
    m_linkLines.clear();

    for (QGraphicsItem *it : items()) {
        if (auto *f = dynamic_cast<GraphicFigure*>(it)) {
            removeItem(f);
            delete f;
        }
    }
    m_firstForLink = nullptr;
    if (m_previewLine) {
        removeItem(m_previewLine);
        delete m_previewLine;
        m_previewLine = nullptr;
    }
}