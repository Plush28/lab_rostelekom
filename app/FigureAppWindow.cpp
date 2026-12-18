#include "FigureAppWindow.h"
#include "view/FigureCountDelegate.h"
#include "storage/StorageManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSqlQuery>

FigureAppWindow::FigureAppWindow(QWidget *parent) : QMainWindow(parent), currentKind(0) {
    buildUi();
    bindModel();
}

void FigureAppWindow::buildUi() {
    auto *central = new QWidget(this);
    setCentralWidget(central);

    scene = new FigureCanvasScene(this);
    view = new QGraphicsView(scene);
    table = new QTableView;
    table->setSelectionBehavior(QAbstractItemView::SelectRows);

    auto *bRect = new QPushButton("Прямоугольник");
    auto *bOval = new QPushButton("Эллипс");
    auto *bTri = new QPushButton("Многоугольник");
    auto *bLink = new QPushButton("Связь");
    auto *bDel = new QPushButton("Удалить");
    auto *bClear = new QPushButton("Очистить всё");

    idFilter = new QLineEdit; idFilter->setPlaceholderText("id");
    kindFilter = new QComboBox;
    kindFilter->addItems({"Все", "прямоугольник", "эллипс", "многоугольник"});
    countFilter = new QLineEdit; countFilter->setPlaceholderText("кол-во");

    widthBox = new QSpinBox; widthBox->setRange(10, 300); widthBox->setValue(60);
    heightBox = new QSpinBox; heightBox->setRange(10, 300); heightBox->setValue(40);
    angleBox = new QSpinBox; angleBox->setRange(0, 360); angleBox->setValue(0);
    sidesBox = new QSpinBox; sidesBox->setRange(3, 8); sidesBox->setValue(3);

    auto *bApply = new QPushButton("Фильтр");
    auto *bReset = new QPushButton("Сброс");

    auto *top = new QHBoxLayout;
    top->addWidget(bRect); top->addWidget(bOval); top->addWidget(bTri);
    top->addWidget(bLink); top->addWidget(bDel); top->addWidget(bClear);
    top->addWidget(new QLabel("Ш:")); top->addWidget(widthBox);
    top->addWidget(new QLabel("В:")); top->addWidget(heightBox);
    top->addWidget(new QLabel("Угол:")); top->addWidget(angleBox);
    top->addWidget(new QLabel("Углы мн-ка:")); top->addWidget(sidesBox);

    auto *flt = new QHBoxLayout;
    flt->addWidget(new QLabel("ID:")); flt->addWidget(idFilter);
    flt->addWidget(new QLabel("Тип:")); flt->addWidget(kindFilter);
    flt->addWidget(new QLabel("Кол-во:")); flt->addWidget(countFilter);
    flt->addWidget(bApply); flt->addWidget(bReset);

    auto *main = new QVBoxLayout(central);
    main->addLayout(top);
    main->addLayout(flt);
    main->addWidget(view, 1);
    main->addWidget(table, 1);

    connect(bRect, &QPushButton::clicked, [this]() { currentKind = 0; addFigure(); });
    connect(bOval, &QPushButton::clicked, [this]() { currentKind = 1; addFigure(); });
    connect(bTri, &QPushButton::clicked, [this]() { currentKind = 2; addFigure(); });

    bLink->setCheckable(true);
    connect(bLink, &QPushButton::toggled, [this](bool on) {
        scene->setLinkMode(on);
    });

    connect(bDel, &QPushButton::clicked, this, &FigureAppWindow::deleteSelected);
    connect(bClear, &QPushButton::clicked, this, &FigureAppWindow::clearEverything);
    connect(bApply, &QPushButton::clicked, this, &FigureAppWindow::applyFilter);
    connect(bReset, &QPushButton::clicked, [this]() {
        idFilter->clear();
        kindFilter->setCurrentIndex(0);
        countFilter->clear();
        model->setFilter("");
        model->select();
    });

    connect(angleBox, QOverload<int>::of(&QSpinBox::valueChanged), [this](int angle) {
        for (QGraphicsItem *it : scene->selectedItems()) {
            if (auto *f = dynamic_cast<GraphicFigure*>(it)) {
                f->setRotation(angle);
            }
        }
    });

    connect(scene, &FigureCanvasScene::figureCreated, this, [this](int, GraphicFigure::FigureKind kind) {
        QSqlQuery q;
        q.prepare("INSERT INTO figures (figure_type, total_count, linked_ids) VALUES (:t, 0, '')");
        q.bindValue(":t", static_cast<int>(kind));
        q.exec();
        int newId = q.lastInsertId().toInt();

        QSqlQuery upd;
        upd.prepare("UPDATE figures SET total_count = (SELECT COUNT(*) FROM figures WHERE figure_type = :t) WHERE figure_type = :t");
        upd.bindValue(":t", static_cast<int>(kind));
        upd.exec();

        model->select();
        for (QGraphicsItem *it : scene->items()) {
            auto *f = dynamic_cast<GraphicFigure*>(it);
            if (f && f->dbId() == -1) { f->assignDbId(newId); break; }
        }
    });

    connect(scene, &FigureCanvasScene::linkCreated, this, [this](int a, int b) {
        QSqlQuery q;
        q.prepare("INSERT INTO figure_links (first_id, second_id) VALUES (:a, :b)");
        q.bindValue(":a", a);
        q.bindValue(":b", b);
        q.exec();

        appendLinkedId(a, b);
        appendLinkedId(b, a);
        model->select();
    });
}

void FigureAppWindow::appendLinkedId(int idA, int idB) {
    QSqlQuery q;
    q.prepare("SELECT linked_ids FROM figures WHERE id = :id");
    q.bindValue(":id", idA);
    q.exec();
    if (!q.next()) return;

    QString current = q.value(0).toString();
    QStringList parts;
    if (!current.isEmpty()) parts = current.split(',', Qt::SkipEmptyParts);
    if (!parts.contains(QString::number(idB))) {
        parts.append(QString::number(idB));
    }
    QString updated = parts.join(',');

    QSqlQuery upd;
    upd.prepare("UPDATE figures SET linked_ids = :l WHERE id = :id");
    upd.bindValue(":l", updated);
    upd.bindValue(":id", idA);
    upd.exec();
}

void FigureAppWindow::removeLinkedId(int removedId) {
    QSqlQuery q;
    q.exec("SELECT id, linked_ids FROM figures");
    while (q.next()) {
        int id = q.value(0).toInt();
        QStringList parts = q.value(1).toString().split(',', Qt::SkipEmptyParts);
        parts.removeAll(QString::number(removedId));
        QString updated = parts.join(',');

        QSqlQuery upd;
        upd.prepare("UPDATE figures SET linked_ids = :l WHERE id = :id");
        upd.bindValue(":l", updated);
        upd.bindValue(":id", id);
        upd.exec();
    }
}

void FigureAppWindow::bindModel() {
    model = new QSqlTableModel(this, StorageManager::database());
    model->setTable("figures");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    model->select();
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Тип");
    model->setHeaderData(2, Qt::Horizontal, "Количество");
    model->setHeaderData(3, Qt::Horizontal, "Связи");

    table->setModel(model);
    table->setItemDelegate(new FigureCountDelegate(1, this));
}

void FigureAppWindow::addFigure() {
    scene->beginAddFigure(static_cast<GraphicFigure::FigureKind>(currentKind),
                          widthBox->value(), heightBox->value(), sidesBox->value());
}

void FigureAppWindow::deleteSelected() {
    auto rows = table->selectionModel()->selectedRows();
    if (rows.isEmpty()) return;

    for (const QModelIndex &idx : rows) {
        int id = idx.sibling(idx.row(), 0).data().toInt();
        scene->removeLinksForFigure(id);
        removeLinkedId(id);

        for (QGraphicsItem *it : scene->items()) {
            auto *f = dynamic_cast<GraphicFigure*>(it);
            if (f && f->dbId() == id) {
                scene->removeItem(f);
                delete f;
                break;
            }
        }
        model->removeRow(idx.row());
    }
    model->submitAll();

    QSqlQuery rec;
    rec.exec("UPDATE figures SET total_count = (SELECT COUNT(*) FROM figures f2 WHERE f2.figure_type = figures.figure_type)");
    model->select();
}

void FigureAppWindow::clearEverything() {
    scene->clearAll();

    QSqlQuery q;
    q.exec("DELETE FROM figure_links");
    q.exec("DELETE FROM figures");
    q.exec("DELETE FROM sqlite_sequence WHERE name='figures'");
    q.exec("DELETE FROM sqlite_sequence WHERE name='figure_links'");

    model->select();
}

void FigureAppWindow::applyFilter() {
    QString filter;
    if (!idFilter->text().isEmpty()) filter += QString("id = %1").arg(idFilter->text());
    int k = kindFilter->currentIndex();
    if (k > 0) {
        if (!filter.isEmpty()) filter += " AND ";
        filter += QString("figure_type = %1").arg(k - 1);
    }
    if (!countFilter->text().isEmpty()) {
        if (!filter.isEmpty()) filter += " AND ";
        filter += QString("total_count = %1").arg(countFilter->text());
    }
    model->setFilter(filter);
    model->select();
}