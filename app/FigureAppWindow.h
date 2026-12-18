#pragma once
#include <QMainWindow>
#include <QGraphicsView>
#include <QTableView>
#include <QSqlTableModel>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include "../canvas/FigureCanvasScene.h"

class FigureAppWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit FigureAppWindow(QWidget *parent = nullptr);

private slots:
    void addFigure();
    void deleteSelected();
    void applyFilter();
    void clearEverything();

private:
    void buildUi();
    void bindModel();
    void appendLinkedId(int idA, int idB);
    void removeLinkedId(int removedId);

    FigureCanvasScene *scene;
    QGraphicsView *view;
    QTableView *table;
    QSqlTableModel *model;
    QComboBox *kindFilter;
    QLineEdit *idFilter;
    QLineEdit *countFilter;
    QSpinBox *widthBox;
    QSpinBox *heightBox;
    QSpinBox *angleBox;
    QSpinBox *sidesBox;
    int currentKind;
};