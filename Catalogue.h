#ifndef CATALOGUE_H
#define CATALOGUE_H
#include <string>
#include <iostream>
#include <memory>
#include <vector>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlDatabase>
#include <QSqlRecord>
#include <QVariant>
#include <QDebug>
#include "ObjectDefs.h"
#include "UserDefs.h"
using namespace std;


class Catalogue {
    public:
        Catalogue();
        void addItem(std::unique_ptr<Item>);
        void  deleteItem(Item* item);
        Item* getItemById(int id);    
        void printItemById(int id);    
        void printItems();
        const std::vector<int> getItemIds();
        bool setCheckedOut(int itemId, bool checkedOut);
        bool setOnHold(int itemId, bool onHold);

    private:
        vector<unique_ptr<Item>> items;


};

#endif 
