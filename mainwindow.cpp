#include "mainwindow.h"
#include <QTimer>


MainWindow::MainWindow(Catalogue& c, PatronRepo& p, LibrarianRepo& lr, SysAdmRepo& sar, LoanRepo& l, HoldRepo& h, checkOutService& cs, returnService& rs, HoldService& hs, QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow),
      l(nullptr),
      acc(nullptr),
      catalogue(c),
      patrons(p),
      librarians(lr),
      sysadms(sar),
      loans(l),
      holds(h),
      currentUser(nullptr),
      checkoutS(cs),
      returns(rs),
      holdService(hs)
{
    ui->setupUi(this);
    ui->libOnlyLabel->setVisible(false);
    ui->PatronUI->setVisible(false);
    ui->pushButton->setVisible(false);
    ui->CatalogueUI->setVisible(false);

    connect(ui->actionQuit, &QAction::triggered, this, &MainWindow::quit);
    connect(ui->actionSign_In, &QAction::triggered, this, &MainWindow::login);
    connect(ui->actionSign_Out, &QAction::triggered, this, &MainWindow::logout);
    connect(ui->actionView, &QAction::triggered, this, &MainWindow::view);

    logout();
    loadCatalogue();
    login();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::quit(){
    this->close();
}

void MainWindow::login(){
    if (l && l->isVisible()) {
        l->raise();
        l->activateWindow();
        return;
    }

    l = new loginUI(this);
    l->setAttribute(Qt::WA_DeleteOnClose);
    connect(l, &QObject::destroyed, this, [this]() { l = nullptr; });
    // pointer is reset
    connect(l, &loginUI::loginAttempt, this, &MainWindow::handleLoginAttempt);
    l->show();
}


void MainWindow::view(){
    if (acc && acc->isVisible())
        { acc->raise();
        acc->activateWindow();
        return; }
    acc = new AccountWindow(this, currentUser, &returns, &holdService);
    acc->show();
}




void MainWindow::loginSuccessHandlerPatron()
{
    QMessageBox::information(this, "Login Success", "You have successfully logged in!");

    ui->actionSign_In->setVisible(false);
    ui->actionView->setVisible(true);
    ui->label->setVisible(true);
    ui->CatalogueUI->setVisible(true);
    ui->pushButton->setVisible(false);
    ui->libOnlyLabel->setVisible(false);
    ui->PatronUI->setVisible(false);
    if (l) l->close();

    UserType = 1;
}

void MainWindow::loginSuccessHandlerLibrarian()
{
    QMessageBox::information(this, "Login Success", "You have successfully logged in!");

    ui->actionSign_In->setVisible(false);
    ui->actionView->setVisible(true);
    ui->label->setVisible(true);
    ui->CatalogueUI->setVisible(true);
    ui->pushButton->setVisible(true);
    ui->libOnlyLabel->setVisible(true);
    ui->PatronUI->setVisible(true);
    if (l) l->close();

    UserType = 2;
}

void MainWindow::loginSuccessHandlerSysAdm(){
    QMessageBox::information(this, "Login Success", "You have successfully logged in!");
    ui->actionSign_In->setVisible(false);
    //more functionality in D2
    ui->CatalogueUI->setVisible(false);
    ui->label->setVisible(false);
    ui->pushButton->setVisible(false);
    l->close();

    UserType = 3;
}


void MainWindow::logout()
{
    // reset user/state
    currentUser = nullptr;
    UserType = 0;
    // menu
    ui->actionSign_In->setVisible(true);
    ui->actionView->setVisible(false);
    // hide everything that should not show when logged out
    ui->CatalogueUI->setVisible(false);
    ui->PatronUI->setVisible(false);
    ui->libOnlyLabel->setVisible(false);
    // hide add item button
    ui->pushButton->setVisible(false);
    ui->label->setVisible(false);
    // close any open windows
    closeCataloguePopups();
    if (addItemWin) addItemWin->close();
    if (acc) acc->close();
    QTimer::singleShot(0, this, [this]() {
        this->login();
    });
}



void MainWindow::loadCatalogue()
{
    ui->CatalogueUI->clear();
    ui->PatronUI->clear();

    const auto itemids = catalogue.getItemIds();
    for (int id : itemids) {
        Item* it = catalogue.getItemById(id);
        if (!it) continue;
    
        const QString title  = QString::fromStdString(it->getTitle());
        const QString author = QString::fromStdString(it->getAuthor());
        const QString type   = QString::fromStdString(it->typeName());
        const int itemId     = it->getItemId();
        // Format: "Title - Author - Type (ID: itemId)"
        const QString rowText = QString("%1 - %2 - %3 (ID: %4)")
                                    .arg(title)
                                    .arg(author)
                                    .arg(type)
                                    .arg(itemId);

        auto *listItem = new QListWidgetItem(rowText);
        listItem->setData(Qt::UserRole, itemId);
        ui->CatalogueUI->addItem(listItem);
    }
    ui->CatalogueUI->update();

    for (size_t i = 0; i < patrons.patrons.size(); i++) {
        auto *p = patrons.patrons.at(i).get();
        if (!p) continue;

        auto *listItem = new QListWidgetItem(QString::fromStdString(p->getUsername()));
        listItem->setData(Qt::UserRole, p->getPatronId());
        ui->PatronUI->addItem(listItem);
    }
    ui->PatronUI->update();
}




// Close all existing CatalogueItemUI windows that belong to this MainWindow
void MainWindow::closeCataloguePopups()
{
    // findChildren will find all child widgets of type CatalogueItemUI
    const auto children = this->findChildren<CatalogueItemUI*>();
    for (auto *w : children) {
        if (w) w->close();   // close hides them (and deletes later if you set WA_DeleteOnClose)
    }
}



void MainWindow::on_pushButton_clicked()
{
    openAddItem();
}


void MainWindow::openAddItem()
{
    // If already open bring to front
    if (addItemWin && addItemWin->isVisible()) {
        addItemWin->raise();
        addItemWin->activateWindow();
        return;
    }

    // creates widget
    addItemWin = new AddItem(nullptr);

    addItemWin->setWindowFlag(Qt::Window, true);
    addItemWin->setAttribute(Qt::WA_DeleteOnClose);
    addItemWin->setAutoFillBackground(true);
    addItemWin->setAttribute(Qt::WA_StyledBackground, true);

    addItemWin->setWindowTitle("Add Item");

    connect(addItemWin, &AddItem::itemAdded, this, [this]() {
        closeCataloguePopups();
        loadCatalogue();
    });
    // Center the AddItem window on the MainWindow
    addItemWin->adjustSize();
    const QRect mw = this->frameGeometry();
    addItemWin->move(mw.center() - QPoint(addItemWin->width() / 2, addItemWin->height() / 2));

    addItemWin->setWindowModality(Qt::ApplicationModal); // Prevent interaction with MainWindow
    addItemWin->show();
    addItemWin->raise();
    addItemWin->activateWindow();
}



void MainWindow::handleLoginAttempt(const QString& username, const QString& password)
{
    std::string uname = username.toStdString();
    std::string pwd   = password.toStdString();

    QSqlQuery query;
    query.prepare(
    "SELECT username, password FROM patrons "
    "UNION ALL "
    "SELECT username, password FROM librarians "
    "UNION ALL "
    "SELECT username, password FROM sysadmins"
    );

    if (!query.exec()) {
        QMessageBox::critical(this, "DB Error",
                              "Failed to load catalogue:\n" + query.lastError().text());
        return;
    }

     while (query.next()) {
         string temp = query.value("username").toString().toStdString();
         if (uname == temp){
             Patron*    p  = patrons.getPatronByUsername(uname);
             Librarian* lu = librarians.getLibrarianByUsername(uname);
             SysAdm*    su = sysadms.getSysAdmByUsername(uname);

             int type = 0; // 1 = Patron, 2 = Librarian, 3 = SysAdm

             if (p)       type = 1;
             else if (lu) type = 2;
             else if (su) type = 3;
             else {
                 QMessageBox::warning(this, "LoginFailed", "That user does not exist.");
                 return;
             }

             switch (type) {
             case 2:
                 if (lu->validateLogin(pwd)) {
                     loginSuccessHandlerLibrarian();
                 } else {
                     QMessageBox::warning(this, "LoginFailed", "Incorrect password.");
                 }
                 break;
             case 3:
                 if (su->validateLogin(pwd)) {
                     loginSuccessHandlerSysAdm();
                 } else {
                     QMessageBox::warning(this, "LoginFailed", "Incorrect password.");
                 }
                 break;
             default: // Patron
                 if (p->validateLogin(pwd)) {
                     currentUser = p;
                     loginSuccessHandlerPatron();
                 } else {
                     QMessageBox::warning(this, "LoginFailed", "Incorrect password.");
                 }
                 break;
             }
         }
     }
}

void MainWindow::handleDeleteItem(Item *item){
    cout<<"Delete attempt"<<endl;
     catalogue.deleteItem(item);
     loadCatalogue();
}

void MainWindow::handleCheckout(Item* item){
//Displayes a QMessageBox based on the CheckoutResult returned by the checkOutService
    if (currentUser == nullptr){
        QMessageBox::warning(this, "Checkout Error", "You are not logged in.");
    }else{
        CheckoutResult result = checkoutS.checkOutItem(currentUser->getPatronId(), item->getItemId());

        switch (result) {
        case CheckoutResult::TooManyLoans:
            QMessageBox::warning(this, "Checkout Error", "You have too many active loans.");
            break;
        case CheckoutResult::AlreadyCheckedOut:
            QMessageBox::warning(this, "Checkout Error", "Item already checked out.");
            break;
        case CheckoutResult::ItemDoesNotExist:
            QMessageBox::warning(this, "Checkout Error", "You have somehow attempted to check out an item that doen't exist!");
            break;
        case CheckoutResult::PatronDoesNotExist:
            QMessageBox::warning(this, "Checkout Error", "You have somehow logged in to a patron that does not exist.");
            break;
        case CheckoutResult::ItemOnHold:
            QMessageBox::warning(this, "Checkout Error", "This Item is on hold, please join the queue.");
            break;
        default:
            QMessageBox::information(this, "Success", "Item checked out!");
            break;
        }
    }
}

void MainWindow::handlePlaceHold(Item* item)
{
    if (!currentUser) {
        QMessageBox::warning(this, "Hold Error", "You must be signed in to place a hold.");
        return;
    }

    if (!item) {
        QMessageBox::warning(this, "Hold Error", "No item selected.");
        return;
    }

    HoldResult result = holdService.placeHold(currentUser->getPatronId(),
                                              item->getItemId());

    switch (result) {
    case HoldResult::CurrentlyAvailable:
        QMessageBox::warning(
            this,
            "Hold Error",
            "This item is currently available.\n"
            "Holds can only be placed on items that are checked out or already on hold."
        );
        break;

    case HoldResult::AlreadyCheckedOut:
        QMessageBox::warning(this,"Hold","You already have this item checked out.");
        break;

    case HoldResult::AlreadyHasHold:
        QMessageBox::warning(this, "Hold", "You already have a hold on this item.");
        break;

    case HoldResult::Success: {
        // ask service for the hold we just created
        Hold* h = holdService.getHoldForPatronItem(currentUser->getPatronId(), item->getItemId());

        if (!h) {
            QMessageBox::information(this, "Hold Placed", "Hold placed successfully.");
            break;
        }

        // Determine position in the hold queue for this item
        auto queue = holds.getHoldsByItem(item->getItemId());
        int position = 1;
        for (size_t i = 0; i < queue.size(); ++i) {
            if (queue[i] && queue[i]->getHoldId() == h->getHoldId()) {
                position = static_cast<int>(i) + 1;
                break;
            }
        }

        QString msg = QString("Hold placed.\n\n"
                              "Hold ID: %1\n"
                              "Item: %2\n"
                              "Placed: %3\n"
                              "Position in hold queue: %4")
                          .arg(h->getHoldId())
                          .arg(QString::fromStdString(item->getTitle()))
                          .arg(QString::fromStdString(ymd(h->getPlacedAt())))
                          .arg(position);

        QMessageBox::information(this, "Hold Placed", msg);
        break;
    }

    default:
        QMessageBox::warning(this, "Hold Error", "An unexpected error occurred while placing a hold.");
        break;
    }
}

void MainWindow::on_CatalogueUI_itemDoubleClicked(QListWidgetItem *item)
{
    Q_UNUSED(item);
    // show warning instead of crash
    if (!ui->CatalogueUI->currentItem()) {
        QMessageBox::warning(this, "Open Item", "Please select an item first.");
        return;
    }

    int ID = ui->CatalogueUI->currentItem()->data(Qt::UserRole).toInt();
    Item* currentItem = catalogue.getItemById(ID);
    if (!currentItem) {
        QMessageBox::warning(this, "Open Item", "Selected item no longer exists.");
        return;
    }

    // Close any existing item windows owned by this MainWindow
    closeCataloguePopups();

    // Create the new one
    auto *CIUI = new CatalogueItemUI(checkoutS, holds, this, currentItem, UserType);

    CIUI->setAttribute(Qt::WA_DeleteOnClose);

    connect(CIUI, &CatalogueItemUI::checkoutInitiated,
            this, &MainWindow::handleCheckout);
    connect(CIUI, &CatalogueItemUI::holdInitiated,
            this, &MainWindow::handlePlaceHold);
    connect(CIUI, &CatalogueItemUI::deleteItemInitiated,
             this, &MainWindow::handleDeleteItem);

    CIUI->show();
}

void MainWindow::on_CatalogueUI_itemActivated(QListWidgetItem *item)
{
    Q_UNUSED(item);
    // show warning instead of crash
    if (!ui->CatalogueUI->currentItem()) {
        QMessageBox::warning(this, "Open Item", "Please select an item first.");
        return;
    }

    int ID = ui->CatalogueUI->currentItem()->data(Qt::UserRole).toInt();
    Item* currentItem = catalogue.getItemById(ID);
    if (!currentItem) {
        QMessageBox::warning(this, "Open Item", "Selected item no longer exists.");
        return;
    }

    // Close any existing item windows owned by this MainWindow
    closeCataloguePopups();

    // Create the new one
    auto *CIUI = new CatalogueItemUI(checkoutS, holds, this, currentItem, UserType);

    CIUI->setAttribute(Qt::WA_DeleteOnClose);

    connect(CIUI, &CatalogueItemUI::checkoutInitiated,
            this, &MainWindow::handleCheckout);
    connect(CIUI, &CatalogueItemUI::holdInitiated,
            this, &MainWindow::handlePlaceHold);
    connect(CIUI, &CatalogueItemUI::deleteItemInitiated,
             this, &MainWindow::handleDeleteItem);

    CIUI->show();
}

void MainWindow::on_PatronUI_itemDoubleClicked(QListWidgetItem *item)
{
    if (acc && acc->isVisible())
        { acc->raise();
        acc->activateWindow();
        return; }
    int ID = ui->PatronUI->currentItem()->data(Qt::UserRole).toInt();
    Patron* pat = patrons.getPatronById(ID);
    acc = new AccountWindow(this, pat, &returns, &holdService);
    acc->show();
}
