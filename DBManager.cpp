#include "DBManager.h"

DBManager* DBManager::instance = nullptr;

//setup connection w given path
DBResult DBManager::initialize(std::string path) {
    if (instance == nullptr) instance = new DBManager();

    instance->database = QSqlDatabase::addDatabase("QSQLITE");
    instance->database.setDatabaseName(QString::fromStdString(path));
    if (!instance->database.open()) return DBResult::FailedToOpen;
    return DBResult::Success;
}