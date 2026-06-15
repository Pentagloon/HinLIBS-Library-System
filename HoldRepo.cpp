#include "HoldRepo.h"

HoldRepo::HoldRepo(){
    holds.clear();

    QSqlQuery query;
    query.prepare(
        "SELECT holdId, patronId, itemId, placedAt "
        "FROM holds "
        "ORDER BY placedAt ASC"
    );

    if (!query.exec()) {
        qDebug() << "Failed to load holds:"
                 << query.lastError().number()
                 << query.lastError().text();
        return;
    }

    while (query.next()) {
        int holdId = query.value("holdId").toInt();
        int patronId = query.value("patronId").toInt();
        int itemId = query.value("itemId").toInt();

        std::time_t placedAt = static_cast<std::time_t>(query.value("placedAt").toLongLong());

        std::unique_ptr<Hold> hold = std::make_unique<Hold>(holdId, patronId, itemId, placedAt);
        holds.push_back(std::move(hold));
    }

}

Hold& HoldRepo::addHold(int patronId, int itemId) {
    std::unique_ptr<Hold> hold = std::make_unique<Hold>(patronId, itemId);

    QSqlQuery query;
    query.prepare(
        "INSERT INTO holds (patronId, itemId, placedAt) "
        "VALUES (?, ?, ?)"
    );
    
    query.addBindValue(patronId);
    query.addBindValue(itemId);
    query.addBindValue(static_cast<qint64>(hold->getPlacedAt()));

    if (!query.exec()) {
        qDebug() << "Failed to insert hold:"
                 << query.lastError().number()
                 << query.lastError().text();
    }

    int newId = query.lastInsertId().toInt();
    hold->setHoldId(newId);

    holds.push_back(std::move(hold));
    return *holds.back();
}

Hold* HoldRepo::getHoldById(int id) {
    for (size_t i = 0; i < holds.size(); i++) {
        if (holds.at(i)->getHoldId() == id)
            return holds.at(i).get();
    }
    // no hold found w given id
    return nullptr;
}

void HoldRepo::printHoldById(int id) {
    Hold* H1 = getHoldById(id);
    if (H1)
        H1->printHold();
    else {
        // no hold found send msg
        cout << "Hold with ID " << id << " not found." << endl;
    }
}

vector<Hold*> HoldRepo::getHoldsByPatron(int patronId) {
    vector<Hold*> patronHolds;

    for (size_t i = 0; i < holds.size(); i++) {
        if (holds.at(i)->getPatronId() == patronId) {
            patronHolds.push_back(holds.at(i).get());
        }
        // maybe check size in case it's empty
    }

    return patronHolds;
}

vector<Hold*> HoldRepo::getHoldsByItem(int itemId) {
    vector<Hold*> itemHolds;

    for (size_t i = 0; i < holds.size(); i++) {
        if (holds.at(i)->getItemId() == itemId) {
            itemHolds.push_back(holds.at(i).get());
        }
        // maybe check size in case it's empty
    }

    return itemHolds;
}

bool HoldRepo::removeHold(int holdId) {

    QSqlQuery query;
    query.prepare("DELETE FROM holds WHERE holdId = ?");
    query.addBindValue(holdId);

    if (!query.exec()) {
        qDebug() << "Failed to remove hold:"
                 << query.lastError().number()
                 << query.lastError().text();
        return false;
    }

    for (size_t i = 0; i < holds.size(); i++) {
        if (holds.at(i)->getHoldId() == holdId) {
            holds.erase(holds.begin() + i);
            return true;
        }
    }
    return false;
}