#include "UserRepo.h"

PatronRepo::PatronRepo() {
    QSqlQuery query("SELECT patronId, username, password, name, email, phoneNumber FROM patrons");

    while (query.next()) {
        int id           = query.value("patronId").toInt();
        std::string user = query.value("username").toString().toStdString();
        std::string pass = query.value("password").toString().toStdString();
        std::string name = query.value("name").toString().toStdString();
        std::string mail = query.value("email").toString().toStdString();
        std::string phone= query.value("phoneNumber").toString().toStdString();

        auto patron = std::make_unique<Patron>(id, user, pass, name, mail, phone);
        patrons.push_back(std::move(patron));
    }
}


void PatronRepo::addPatron(string user, string pass, string name, string email, string phoneNum) {
    QSqlQuery query;
    query.prepare("INSERT INTO patrons(username, password, name, email, phoneNumber)"
                    "VALUES (?, ?, ?, ?, ?)");

    query.addBindValue(QString::fromStdString(user));
    query.addBindValue(QString::fromStdString(pass));
    query.addBindValue(QString::fromStdString(name));
    query.addBindValue(QString::fromStdString(email));
    query.addBindValue(QString::fromStdString(phoneNum));

    if (!query.exec()) {
        auto err = query.lastError();
        qDebug() << "Failed to insert patron:"
                 << err.number()          // SQLite / driver error code
                 << err.text();           // Human-readable description
        return;
    }

    QVariant idVar = query.lastInsertId();
    int newId = idVar.toInt();

    auto patron = std::make_unique<Patron>(newId, user, pass, name, email, phoneNum);
    patrons.push_back(std::move(patron));

    return;
}

Patron* PatronRepo::getPatronById(int id) const {
    for(size_t i=0; i < patrons.size(); i++) {
        if (patrons.at(i)->getPatronId() == id)
            return patrons.at(i).get();
    }
    
    return nullptr;
}

Patron* PatronRepo::getPatronByUsername(string username) const {
    for(size_t i=0; i < patrons.size(); i++) {
        if (patrons.at(i)->getUsername() == username)
            return patrons.at(i).get();
    }
    //patron not found
    return nullptr;
}

void PatronRepo::printPatronById(int id) const {
    Patron *p1 = getPatronById(id);
    if (p1) {
        p1->printPatron(cout);
    }
    else {

        p1 = nullptr;
    }
}

void PatronRepo::printAllPatrons() const {
    for(size_t i=0; i < patrons.size(); i++) {
        patrons.at(i)->printPatron(cout);
        cout << endl;
    }
}

LibrarianRepo::LibrarianRepo(){
    QSqlQuery query("SELECT libId, username, password FROM librarians");

    while (query.next()) {
        int id           = query.value("libId").toInt();
        std::string user = query.value("username").toString().toStdString();
        std::string pass = query.value("password").toString().toStdString();

        auto librarian = std::make_unique<Librarian>(id, user, pass);
        librarians.push_back(std::move(librarian));
    } 
}

Librarian* LibrarianRepo::getLibrarianByUsername(string username) const {
    for(size_t i=0; i < librarians.size(); i++) {
        if (librarians.at(i)->getUsername() == username)
            return librarians.at(i).get();
    }
    //patron not found
    return nullptr;
}

Librarian* LibrarianRepo::getLibrarianById(int id) const {
    for (size_t i = 0; i < librarians.size(); ++i) {
        if (librarians.at(i)->getLibId() == id) return librarians.at(i).get();
    }
    return nullptr;
}

void LibrarianRepo::addLibrarian(string user, string pass) {
    QSqlQuery query;
    query.prepare("INSERT INTO librarians(username, password)"
                    "VALUES (?, ?)");

    query.addBindValue(QString::fromStdString(user));
    query.addBindValue(QString::fromStdString(pass));

    if (!query.exec()) {
        auto err = query.lastError();
        qDebug() << "Failed to insert librarian:"
                 << err.number()         
                 << err.text(); 
        return;
    }

    QVariant idVar = query.lastInsertId();
    int newId = idVar.toInt();

    auto librarian = std::make_unique<Librarian>(newId, user, pass);
    librarians.push_back(std::move(librarian));

    return;
}

SysAdmRepo::SysAdmRepo(){
    QSqlQuery query("SELECT sysAdmId, username, password FROM sysAdmins");

    while (query.next()) {
        int id           = query.value("sysAdmId").toInt();
        std::string user = query.value("username").toString().toStdString();
        std::string pass = query.value("password").toString().toStdString();

        auto sysadmin = std::make_unique<SysAdm>(id, user, pass);
        sysAdms.push_back(std::move(sysadmin));
    }   
}

SysAdm* SysAdmRepo::getSysAdmByUsername(string username) const {
    for(size_t i=0; i < sysAdms.size(); i++) {
        if (sysAdms.at(i)->getUsername() == username)
            return sysAdms.at(i).get();
    }
    return nullptr;
}

void SysAdmRepo::addSysAdm(string user, string pass) {
    QSqlQuery query;
    query.prepare("INSERT INTO sysAdmins(username, password)"
                    "VALUES (?, ?)");

    query.addBindValue(QString::fromStdString(user));
    query.addBindValue(QString::fromStdString(pass));

    if (!query.exec()) {
        auto err = query.lastError();
        qDebug() << "Failed to insert system admin:"
                 << err.number()         
                 << err.text(); 
        return;
    }

    QVariant idVar = query.lastInsertId();
    int newId = idVar.toInt();

    auto sysadmin = std::make_unique<SysAdm>(newId, user, pass);
    sysAdms.push_back(std::move(sysadmin));

    return;
}
