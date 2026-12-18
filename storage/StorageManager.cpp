#include "StorageManager.h"
#include <QSqlError>
#include <QSqlQuery>
#include <QDebug>

QSqlDatabase StorageManager::db;

bool StorageManager::openDatabase() {
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("figures.db");

    if (!db.open()) {
        qDebug() << "Ошибка открытия БД:" << db.lastError().text();
        return false;
    }

    QSqlQuery q;
    q.exec("CREATE TABLE IF NOT EXISTS figures ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT, "
           "figure_type INTEGER NOT NULL, "
           "total_count INTEGER NOT NULL DEFAULT 0, "
           "linked_ids TEXT DEFAULT '')");

    q.exec("CREATE TABLE IF NOT EXISTS figure_links ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT, "
           "first_id INTEGER NOT NULL, "
           "second_id INTEGER NOT NULL, "
           "FOREIGN KEY(first_id) REFERENCES figures(id) ON DELETE CASCADE, "
           "FOREIGN KEY(second_id) REFERENCES figures(id) ON DELETE CASCADE)");

    return true;
}

QSqlDatabase StorageManager::database() {
    return db;
}