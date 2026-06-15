#ifndef DBMANAGER_H
#define DBMANAGER_H
#include <iostream>
#include <QListWidget>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlDatabase>
#include <QSqlRecord>
#include <QDebug>

enum class DBResult {
    FailedToOpen,
    Success
};

class DBManager {
private:
    static DBManager* instance;
    QSqlDatabase database;
    DBManager() {}


public:
    static DBManager& getInstance() {
        if (!instance) instance = new DBManager();
        return *instance;
    }


    QSqlDatabase& getDatabase(){
            return database;
    }

    static DBResult initialize(std::string path);
};


#endif