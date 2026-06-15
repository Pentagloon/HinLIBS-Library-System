#include "Catalogue.h"
#include "UserRepo.h"
#include "checkOutService.h"
#include "ReturnService.h"
#include "AccountService.h"
#include "HoldService.h"
#include "LoanRepo.h"
#include "mainwindow.h"
#include "HoldRepo.h"
#include "RepoManager.h"
#include "DBManager.h"

#include <QApplication>
#include <QDebug>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QDir>
#include <QStandardPaths>
#include <QFile>
#include <QFileInfo>
#include <QCoreApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // Set application metadata
    QCoreApplication::setOrganizationName("HinLIBS");
    QCoreApplication::setApplicationName("HinLIBS");

    // Template DB in resources
    const QString resourcePath = ":/hinlibs.sqlite3";

    // Live DB on disk writable and persistent
    const QString appDataDir  = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    const QString localDbPath = appDataDir + "/local_data.sqlite3";
    qDebug() << "Resource DB:" << resourcePath;
    qDebug() << "AppDataDir:"  << appDataDir;
    qDebug() << "Using DB:"    << localDbPath; // debugging

    // Ensure local directory exists
    QDir dir;
    if (!dir.mkpath(appDataDir)) {
        qDebug() << "Error: Could not create app data directory:" << appDataDir;
        return 1;
    }

    // If DB file doesn't exist yet, copy it from resources
    if (!QFile::exists(localDbPath)) {
        if (!QFile::copy(resourcePath, localDbPath)) {
            qDebug() << "Error: Failed to copy database from resources to:" << localDbPath;
            return 1;
        }
        qDebug() << "Database copied to:" << localDbPath;
    } else {
        qDebug() << "Local database already exists:" << localDbPath;
    }

    // Directory & DB FILE are writable
    QFile::setPermissions(appDataDir,
        QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner |
        QFileDevice::ReadUser  | QFileDevice::WriteUser  | QFileDevice::ExeUser);

    QFile::setPermissions(localDbPath,
        QFileDevice::ReadOwner | QFileDevice::WriteOwner |
        QFileDevice::ReadUser  | QFileDevice::WriteUser  |
        QFileDevice::ReadGroup | QFileDevice::WriteGroup);

    // Debug check
    qDebug() << "AppDataDir writable?" << QFileInfo(appDataDir).isWritable();
    qDebug() << "DB file exists?" << QFileInfo(localDbPath).exists()
             << "DB file writable?" << QFileInfo(localDbPath).isWritable();

    // Open DB (local db path)
    auto res = DBManager::initialize(localDbPath.toStdString());
    if (res != DBResult::Success) {
        qDebug() << "DB open failed:"
                 << DBManager::getInstance().getDatabase().lastError().number()
                 << DBManager::getInstance().getDatabase().lastError().text();
        return 1;
    }
    // Debug write test
    {
        QSqlQuery q;
        if (!q.exec("CREATE TABLE IF NOT EXISTS __writetest(id INTEGER);")) {
            qDebug() << "CREATE TABLE FAIL:" << q.lastError().text();
        } else if (!q.exec("INSERT INTO __writetest(id) VALUES (1);")) {
            qDebug() << "INSERT FAIL:" << q.lastError().text();
        } else {
            qDebug() << "Write test OK";
        }
    }

    cout << "Hello world!" << endl;

    PatronRepo p;
    LibrarianRepo lr;
    SysAdmRepo sar;
    Catalogue c;
    LoanRepo l;
    HoldRepo h;

    RepoManager::initialize(h, l, p, c);

    checkOutService checkout;
    returnService returns;
    AccountService account;
    HoldService holds;

    MainWindow w(c, p, lr, sar, l, h, checkout, returns, holds);
    // w.loadCatalogue();
    w.show();

    return a.exec();
}

/* just a temporary loop for testing functionality
void controlLoop(Catalogue& cat, PatronRepo& pat, checkOutService& checkout, returnService& returns, AccountService& account)  {

  int opt=0;

  while(true){
    cout << "\n\n****** Option Menu *******\n" << endl;
    cout << "0: exit  1: Browse/View all catalogue Items  2: View all Patrons  3: Borrow Item  4: Return Item  5: Place Hold  6: Cancel Hold  7: View Account Status\n" << endl;
    
    cin >> opt;

    switch(opt) {
      case 1:  // Browse
        cat.printItems();
        break;

      case 2:  // view patrons
        pat.printAllPatrons();
        break;

      case 3: { // borrow
        int patronId, itemId;
        std::cout << "Patron ID: "; std::cin >> patronId;
        std::cout << "Item ID:   "; std::cin >> itemId;
        std::cout << checkout.checkOutItem(patronId, itemId) << "\n";
        break;
      }

      case 4: { // Return
        int patronId, itemId;
        std::cout << "Patron ID: "; std::cin >> patronId;
        std::cout << "Item ID:   "; std::cin >> itemId;
        std::cout << returns.returnItem(patronId, itemId) << "\n";
        break;
      }

    case 7: { // Account Status (active loans)
        int patronId;
        std::cout << "Patron ID: "; std::cin >> patronId;
        account.displayActiveLoans(patronId);  // prints title, due date, days remaining
        break;
      }

    case 0:
      return;
    }
  }


}*/
