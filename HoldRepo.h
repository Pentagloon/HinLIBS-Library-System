#ifndef HOLDREPO_H
#define HOLDREPO_H

#include "Hold.h"
#include <vector>
#include <memory>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlDatabase>
#include <QSqlRecord>
#include <QVariant>
#include <QDebug>

class HoldRepo {

    public:
        HoldRepo();
        Hold& addHold(int, int);
        Hold* getHoldById(int id);
        void printHoldById(int id);
        vector<Hold*> getHoldsByPatron(int id);
        vector<Hold*> getHoldsByItem(int id);
        bool removeHold(int holdId);

    private:
        vector<unique_ptr<Hold>> holds;

};

#endif