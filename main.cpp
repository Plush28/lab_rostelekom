#include <QApplication>
#include "app/FigureAppWindow.h"
#include "storage/StorageManager.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    if (!StorageManager::openDatabase()) {
        return -1;
    }

    FigureAppWindow window;
    window.resize(1000, 800);
    window.show();

    return app.exec();
}