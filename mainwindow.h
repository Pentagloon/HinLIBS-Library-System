#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDebug>
#include <vector>
#include <QMessageBox>
#include "ui_mainwindow.h"
#include "loginui.h"
#include "accountwindow.h"
#include "timeUtils.h"
#include "DBManager.h"
#include "UserDefs.h"
#include "ObjectDefs.h"
#include "catalogueitemui.h"
#include "Catalogue.h"
#include "UserRepo.h"
#include "LoanRepo.h"
#include "checkOutService.h"
#include "HoldRepo.h"
#include "ReturnService.h"
#include "HoldService.h"
#include "additem.h"
#include <QPointer>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(Catalogue& c, PatronRepo& pr, LibrarianRepo& lr, SysAdmRepo& sar, LoanRepo&, HoldRepo& h, checkOutService& cs, returnService& rs, HoldService& hs, QWidget *parent = nullptr);
    ~MainWindow();
    void loadCatalogue();
    Patron* getUser(){return currentUser;}

private slots:
    void on_pushButton_clicked();
    void handleLoginAttempt(const QString& username, const QString& password);
    void on_CatalogueUI_itemDoubleClicked(QListWidgetItem *item);
    void on_CatalogueUI_itemActivated(QListWidgetItem *item);
    void on_PatronUI_itemDoubleClicked(QListWidgetItem *item);
    void openAddItem();

private:
    Ui::MainWindow *ui;
    loginUI *l;
    AccountWindow *acc;
    Catalogue& catalogue;
    QPointer<AddItem> addItemWin;
    PatronRepo& patrons;
    LibrarianRepo& librarians;
    SysAdmRepo& sysadms;
    LoanRepo& loans;
    HoldRepo& holds;
    Patron* currentUser;
    checkOutService& checkoutS;
    returnService& returns;
    HoldService& holdService;
    CatalogueItemUI* currentCataloguePopup = nullptr;
    int UserType = 0;
    void closeCataloguePopups();

    void quit();
    void login();
    void view();
    void loginSuccessHandlerPatron();
    void loginSuccessHandlerLibrarian();
    void loginSuccessHandlerSysAdm();
    void handleCheckout(Item* item);
    void handlePlaceHold(Item* item);
    void handleDeleteItem(Item* item);
    void logout();
};

#endif // MAINWINDOW_H
