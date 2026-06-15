#include "Catalogue.h"
#include <QSqlError>

Catalogue::Catalogue() {
    items.clear();

    QSqlQuery query("SELECT itemId, title, author, checkedOut, onHold, typeOfItem FROM items");

    if (!query.exec()) {
        qDebug() << "Failed to load items:"
                 << query.lastError().number()
                 << query.lastError().text();
        return;
    }

    while (query.next()) {
        int id          = query.value("itemId").toInt();
        QString titleQ  = query.value("title").toString();
        QString authorQ = query.value("author").toString();
        bool checkedOut = query.value("checkedOut").toInt() != 0;
        bool onHold     = query.value("onHold").toInt() != 0;
        QString typeQ   = query.value("typeOfItem").toString();

        std::string title  = titleQ.toStdString();
        std::string author = authorQ.toStdString();

        std::unique_ptr<Item> item;

        if (typeQ == "FICTION") {
            QSqlQuery sub;
            sub.prepare("SELECT isbn FROM fictionbook WHERE itemId = ?");
            sub.addBindValue(id);
            if (sub.exec() && sub.next()) {
                std::string isbn = sub.value("isbn").toString().toStdString();
                item = std::make_unique<FictionBook>(title, author, isbn);
            }
        }
        else if (typeQ == "NONFICTION") {
            QSqlQuery sub;
            sub.prepare("SELECT isbn, DeweyDecimal FROM nonfictionbook WHERE itemId = ?");
            sub.addBindValue(id);
            if (sub.exec() && sub.next()) {
                std::string isbn  = sub.value("isbn").toString().toStdString();
                std::string dewey = sub.value("DeweyDecimal").toString().toStdString();
                item = std::make_unique<NonFictionBook>(title, author, isbn, dewey);
            }
        }
        else if (typeQ == "MAGAZINE") {
            QSqlQuery sub;
            sub.prepare("SELECT issueNumber, publicationDate FROM magazine WHERE itemId = ?");
            sub.addBindValue(id);
            if (sub.exec() && sub.next()) {
                std::string issue  = sub.value("issueNumber").toString().toStdString();
                std::string pub    = sub.value("publicationDate").toString().toStdString();
                item = std::make_unique<Magazine>(title, author, issue, pub);
            }
        }
        else if (typeQ == "MOVIE") {
            QSqlQuery sub;
            sub.prepare("SELECT genre, rating FROM movie WHERE itemId = ?");
            sub.addBindValue(id);
            if (sub.exec() && sub.next()) {
                std::string genre  = sub.value("genre").toString().toStdString();
                std::string rating = sub.value("rating").toString().toStdString();
                item = std::make_unique<Movie>(title, author, genre, rating);
            }
        }
        else if (typeQ == "VIDEOGAME") {
            QSqlQuery sub;
            sub.prepare("SELECT genre, rating FROM videogame WHERE itemId = ?");
            sub.addBindValue(id);
            if (sub.exec() && sub.next()) {
                std::string genre  = sub.value("genre").toString().toStdString();
                std::string rating = sub.value("rating").toString().toStdString();
                item = std::make_unique<VideoGame>(title, author, genre, rating);
            }
        }

        if (!item) {
            qDebug() << "Skipping itemId" << id << "– could not construct subtype.";
            continue;
        }

        item->setItemId(id);
        if (checkedOut) {
            item->markCheckedOut();
        } else {
            item->markAvailable();
        }

        items.push_back(std::move(item));
    }

}

void Catalogue::addItem(std::unique_ptr<Item> item) {
    QSqlQuery query;
    query.prepare("INSERT INTO items(title, author, checkedOut, onHold, typeOfItem) "
                    "VALUES (?, ?, ?, ?, ?)");
    
    query.addBindValue(QString::fromStdString(item->getTitle()));
    query.addBindValue(QString::fromStdString(item->getAuthor()));
    query.addBindValue(item->isCheckedOut());
    query.addBindValue(item->isOnHold());

    string type;
    if (item->typeName() == "FictionBook") type = "FICTION";
    else if (item->typeName() == "NonFictionBook") type = "NONFICTION";
    else if (item->typeName() == "Magazine") type = "MAGAZINE";
    else if (item->typeName() == "Movie") type = "MOVIE";
    else if (item->typeName() == "VideoGame") type = "VIDEOGAME";
    else return; // unknown typeName()


    query.addBindValue(QString::fromStdString(type));

    if (!query.exec()) {
        auto err = query.lastError();
        qDebug() << "Failed to insert item:"
                 << err.number()  
                 << err.text(); 
        return;
    }

    int newId = query.lastInsertId().toInt();
    QSqlQuery subquery;

    if (type == "FICTION") {
        subquery.prepare("INSERT INTO fictionbook(itemId, isbn) VALUES (?, ?)");
        subquery.addBindValue(newId);
        subquery.addBindValue(QString::fromStdString((dynamic_cast<FictionBook*>(item.get()))->getIsbn()));
    } 
    else if (type == "NONFICTION") {
        subquery.prepare("INSERT INTO nonfictionbook(itemId, isbn, DeweyDecimal) VALUES (?, ?, ?)");
        subquery.addBindValue(newId);
        subquery.addBindValue(QString::fromStdString((dynamic_cast<NonFictionBook*>(item.get()))->getIsbn()));
        subquery.addBindValue(QString::fromStdString((dynamic_cast<NonFictionBook*>(item.get()))->getDeweyDecimal()));
    } 
    else if (type == "MAGAZINE") {
        subquery.prepare("INSERT INTO magazine(itemId, issueNumber, publicationDate) VALUES (?, ?, ?)");
        subquery.addBindValue(newId);
        subquery.addBindValue(QString::fromStdString((dynamic_cast<Magazine*>(item.get()))->getIssueNumber()));
        subquery.addBindValue(QString::fromStdString((dynamic_cast<Magazine*>(item.get()))->getPublicationDate()));
    } 
    else if (type == "MOVIE") {
        subquery.prepare("INSERT INTO movie(itemId, genre, rating) VALUES (?, ?, ?)");
        subquery.addBindValue(newId);
        subquery.addBindValue(QString::fromStdString((dynamic_cast<Movie*>(item.get()))->getGenre()));
        subquery.addBindValue(QString::fromStdString((dynamic_cast<Movie*>(item.get()))->getRating()));
    }
    else if (type == "VIDEOGAME") {
        subquery.prepare("INSERT INTO videogame(itemId, genre, rating) VALUES (?, ?, ?)");
        subquery.addBindValue(newId);
        subquery.addBindValue(QString::fromStdString((dynamic_cast<VideoGame*>(item.get()))->getGenre()));
        subquery.addBindValue(QString::fromStdString((dynamic_cast<VideoGame*>(item.get()))->getRating()));
    }

    if (!subquery.exec()) {
        auto err = subquery.lastError();
        qDebug() << "Failed to insert into item subclass table!:"
                << err.number()  
                << err.text(); 
        return;
    }

    item->setItemId(newId);
    items.push_back(std::move(item));
}

void Catalogue::printItems() {
    for(size_t i = 0; i < items.size(); i++) {
        items.at(i)->print(cout);
        cout << endl;
    }
}

Item* Catalogue::getItemById(int id) {
    for(size_t i = 0; i < items.size(); i++) {
        if (items.at(i)->getItemId() == id)
            return items.at(i).get();
    }
    // Else Item with given ID not found, send error msg
    return nullptr;
}  

void Catalogue::printItemById(int id) {
    Item* i1 = getItemById(id);
    if (i1)
        i1->print(cout);
    else {
        //Item not found send error msg
        i1 = nullptr;
    }

}

const std::vector<int>  Catalogue::getItemIds(){
    std::vector<int> ids;
    for (size_t i = 0; i < items.size(); i++){
        ids.push_back(items[i]->getItemId());
    }
    return ids;
}

// Update items.checkedOut AND keep in-memory Item consistent
bool Catalogue::setCheckedOut(int itemId, bool checkedOut)
{
    QSqlQuery q;
    q.prepare("UPDATE items SET checkedOut = ? WHERE itemId = ?");
    q.addBindValue(checkedOut ? 1 : 0);
    q.addBindValue(itemId);

    if (!q.exec()) {
        qDebug() << "Failed to update checkedOut:"
                 << q.lastError().number()
                 << q.lastError().text();
        return false;
    }

    if (Item* it = getItemById(itemId)) {
        checkedOut ? it->markCheckedOut() : it->markAvailable();
    }
    return true;
}

// Update items.onHold AND keep in-memory Item consistent
bool Catalogue::setOnHold(int itemId, bool onHold)
{
    QSqlQuery q;
    q.prepare("UPDATE items SET onHold = ? WHERE itemId = ?");
    q.addBindValue(onHold ? 1 : 0);
    q.addBindValue(itemId);

    if (!q.exec()) {
        qDebug() << "Failed to update onHold:"
                 << q.lastError().number()
                 << q.lastError().text();
        return false;
    }
    return true;
}

void Catalogue::deleteItem(Item* item){
    int itemID = item->getItemId();

    string type;
    if (item->typeName() == "FictionBook") type = "FICTION";
    else if (item->typeName() == "NonFictionBook") type = "NONFICTION";
    else if (item->typeName() == "Magazine") type = "MAGAZINE";
    else if (item->typeName() == "Movie") type = "MOVIE";
    else if (item->typeName() == "VideoGame") type = "VIDEOGAME";
    else return; // unknown typeName()

    QSqlQuery subquery;

    if (type == "FICTION") {
        subquery.prepare("DELETE FROM fictionbook WHERE itemId = ?");
        subquery.addBindValue(itemID);
    }
    else if (type == "NONFICTION") {
        subquery.prepare("DELETE FROM nonfictionbook WHERE itemId =?");
        subquery.addBindValue(itemID);
    }
    else if (type == "MAGAZINE") {
        subquery.prepare("DELETE FROM magazine WHERE itemId = ?");
        subquery.addBindValue(itemID);
    }
    else if (type == "MOVIE") {
        subquery.prepare("DELETE FROM movie WHERE itemId = ?");
        subquery.addBindValue(itemID);
    }
    else if (type == "VIDEOGAME") {
        subquery.prepare("DELETE FROM videogame WHERE itemId = ?");
        subquery.addBindValue(itemID);
    }

    for (size_t i = 0; i < items.size(); i++){
        if (items[i]->getItemId() == itemID){
            items.erase(items.begin() + i);
            break;
        }
    }

    if (!subquery.exec()) {
        auto err = subquery.lastError();
        qDebug() << "Failed to delete item!:"
                << err.number()
                << err.text();
        return;
    }

}
