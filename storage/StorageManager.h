#pragma once
#include <QSqlDatabase>

class StorageManager {
public:
    static bool openDatabase();
    static QSqlDatabase database();
private:
    static QSqlDatabase db;
};