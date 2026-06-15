#include "LoanRepo.h"


LoanRepo::LoanRepo(){
    loans.clear();

    QSqlQuery query;
    query.prepare(
        "SELECT loanId, patronId, itemId, borrowedAt, dueAt, returnedDate "
        "FROM loans"
    );

    if (!query.exec()) {
        qDebug() << "Failed to load loans:"
                 << query.lastError().number()
                 << query.lastError().text();
        return;
    }

    while (query.next()) {
        int loanId = query.value("loanId").toInt();
        int patronId = query.value("patronId").toInt();
        int itemId = query.value("itemId").toInt();

        std::time_t borrowedAt = static_cast<std::time_t>(query.value("borrowedAt").toLongLong());
        std::time_t dueAt = static_cast<std::time_t>(query.value("dueAt").toLongLong());

        std::time_t returnedDate = 0;
        if (!query.value("returnedDate").isNull()) {
            returnedDate = static_cast<std::time_t>(query.value("returnedDate").toLongLong());
        }

        std::unique_ptr<Loan> loan =
            std::make_unique<Loan>(
                loanId,
                patronId,
                itemId,
                borrowedAt,
                dueAt,
                returnedDate
            );

        loans.push_back(std::move(loan));
    }
}

Loan& LoanRepo::addLoan(int patronId, int itemId, int lengthInDays) {

    std::unique_ptr<Loan> L1 = std::make_unique<Loan>(patronId, itemId, lengthInDays);

    QSqlQuery query;
    query.prepare(
        "INSERT INTO loans (patronId, itemId, borrowedAt, dueAt, returnedDate) "
        "VALUES (?, ?, ?, ?, NULL)"
    );

    query.addBindValue(patronId);
    query.addBindValue(itemId);
    query.addBindValue(static_cast<qint64>(L1->getBorrowedAt()));
    query.addBindValue(static_cast<qint64>(L1->getDueAt()));

    if (!query.exec()) {
        qDebug() << "Failed to insert loan:"
                 << query.lastError().number()
                 << query.lastError().text();
    } else {
        int newId = query.lastInsertId().toInt();
        L1->setLoanId(newId);
    }

    loans.push_back(std::move(L1));
    return *loans.back();
}

Loan* LoanRepo::getLoanById(int id) {
    for (size_t i=0; i < loans.size(); i++) {
        if (loans.at(i)->getLoanId() == id && loans.at(i)->isActive())
            return loans.at(i).get();
    }
    // no loan found w given id
    return nullptr;
}

void LoanRepo::printLoanById(int id) {
    Loan* L1 = getLoanById(id);
    if (L1) L1->printLoan();
}

vector<Loan*> LoanRepo::getLoanByPatron(int patronId) {
    vector<Loan*> v1;

    for (size_t i=0; i < loans.size(); i++) {
        if (loans.at(i)->getPatronId() == patronId && loans.at(i)->isActive()) {
            v1.push_back(loans.at(i).get());
        }
        //maybe check size incase its empty? same for getloansbyItem below
    }

    return v1;
}

Loan* LoanRepo::getLoanByItem(int itemId){

    for (size_t i=0; i < loans.size(); i++) {
        if (loans.at(i)->getItemId() == itemId && loans.at(i)->isActive()) {
            return loans.at(i).get();
        }
        //item has no loan attached to it
    }
    return nullptr;
}

bool LoanRepo::markReturned(int itemId, std::time_t retDate) {
    Loan* L1 = getLoanByItem(itemId);

    if (!L1) {
        return false;  // no active loan for this item
    }

    QSqlQuery query;
    query.prepare(
        "UPDATE loans "
        "SET returnedDate = ? "
        "WHERE loanId = ?"
    );
    query.addBindValue(static_cast<qint64>(retDate));
    query.addBindValue(L1->getLoanId());

    if (!query.exec()) {
        qDebug() << "Failed to mark loan as returned:"
                 << query.lastError().number();
        return false;
    }

    L1->setReturned(retDate);
    return true;
}