#include "accountwindow.h"
#include "ui_accountwindow.h"
#include <sstream>
#include <QMessageBox>
#include "timeUtils.h"
#include "RepoManager.h"

namespace {

QString itemRowBase(Item* item)
{
    if (!item) return "Unknown item";
    const QString title  = QString::fromStdString(item->getTitle());
    const QString author = QString::fromStdString(item->getAuthor());
    const QString type   = QString::fromStdString(item->typeName());
    const int id         = item->getItemId();

    return QString("%1 - %2 - %3 (ID: %4)")
        .arg(title)
        .arg(author)
        .arg(type)
        .arg(id);
}


// Helper to build item metadata text with availability status
QString buildItemMetaText(Item* item)
{
    HoldRepo* holds = &RepoManager::getInstance().getHoldRepo();
    if (!item) {
        return "No item data available.";
    }

    std::ostringstream oss;
    item->print(oss);
    std::string text = oss.str();

    int numHolds = 0;
    bool checkedOut = item->isCheckedOut();

    if (holds) {
        auto queue = holds->getHoldsByItem(item->getItemId());
        numHolds = static_cast<int>(queue.size());
    }

    std::string availability;

    if (!checkedOut && numHolds == 0) {
        availability = "Available";
    } else if (checkedOut) {
        if (numHolds > 0) {
            availability = "Checked Out - " + std::to_string(numHolds)
                           + " Patron(s) on hold";
        } else {
            availability = "Checked Out";
        }
    } else { // RESERVED
        if (numHolds > 0) {
            availability = "Reserved - " + std::to_string(numHolds)
                           + " Patron(s) on hold";
        } else {
            availability = "Reserved";
        }
    }

    const std::string marker = "Availability Status:";
    std::size_t pos = text.find(marker);

    if (pos != std::string::npos) {
        std::size_t lineEnd = text.find('\n', pos);
        if (lineEnd == std::string::npos)
            lineEnd = text.size();

        std::string replacement = marker + std::string(" ") + availability;
        text.replace(pos, lineEnd - pos, replacement);
    } else {
        text += "\nAvailability Status: " + availability;
    }

    return QString::fromStdString(text);
}

} // namespace


AccountWindow::AccountWindow(QWidget *parent, Patron *u, returnService *rs, HoldService *hs) :
    QMainWindow(parent),
    ui(new Ui::AccountWindow),
    username(),
    currentUser(u),
    returns(rs),
    holdService(hs)
{
    ui->setupUi(this);
    ui->label->setText("Account Details");
    std::ostringstream oss;

   if (u) { // Prints only if user is valid
        u->printPatron(oss);
    }
    QString mData = QString::fromStdString(oss.str());
    ui->AccountDetails->setText(mData);

    catalogue = &RepoManager::getInstance().getCatalogue();
    holds = &RepoManager::getInstance().getHoldRepo();
    // Update holds &  loans list
    refreshLoansList();
    refreshHoldsList();
}

AccountWindow::~AccountWindow()
{
    delete ui;
}

void AccountWindow::on_pushButton_clicked()
{
    this->close();
}




void AccountWindow::setUsername(const QString &u){
    username = u;
}

void AccountWindow::on_openLoan_clicked()
{
    if (!ui->listWidget->currentItem()) {
        QMessageBox::warning(this, "Loan Details", "Please select a loan first.");
        return;
    }

    int ID = ui->listWidget->currentItem()->data(Qt::UserRole).toInt();
    Item* currentItem = catalogue->getItemById(ID);
    if (!currentItem) {
        QMessageBox::warning(this, "Loan Details", "Selected item no longer exists.");
        return;
    }

    // close any existing detail windows
    closeDetailPopups();

    // rceate the new loan window
    auto *AIUI = new accountitemui(this, currentItem);
    AIUI->setAttribute(Qt::WA_DeleteOnClose);

    QString meta = buildItemMetaText(currentItem);
    AIUI->setMetaText(meta);

    connect(AIUI, &accountitemui::checkInRequested,
            this, &AccountWindow::handleCheckIn);

    AIUI->show();
}





void AccountWindow::on_openHold_clicked()
{
    if (!ui->listWidget_2->currentItem()) {
        QMessageBox::warning(this, "Hold Details", "Please select a hold first.");
        return;
    }

    int ID = ui->listWidget_2->currentItem()->data(Qt::UserRole).toInt();
    Item* currentItem = catalogue->getItemById(ID);
    if (!currentItem) {
        QMessageBox::warning(this, "Hold Details", "Selected item no longer exists.");
        return;
    }

    // close any existing detail windows
    closeDetailPopups();

    // create the new hold window
    auto *HIUI = new holditemui(this, currentItem);
    HIUI->setAttribute(Qt::WA_DeleteOnClose);

    QString meta = buildItemMetaText(currentItem);
    HIUI->setMetaText(meta);

    connect(HIUI, &holditemui::cancelHoldRequested,
            this, &AccountWindow::handleCancelHold);

    HIUI->show();
}




void AccountWindow::handleCancelHold(Item* item)
{
    if (!currentUser || !holds || !item || !holdService) {
        QMessageBox::warning(this, "Cancel Hold",
                             "Unable to cancel hold (missing user, service, or item).");
        return;
    }

    HoldResult result = holdService->cancelHold(currentUser->getPatronId(),
                                                item->getItemId());

    switch (result) {
    case HoldResult::NoHoldOnItem:
        QMessageBox::warning(this, "Cancel Hold",
                             "You don't have a hold on this item.");
        return;
    case HoldResult::CancelHoldFailed:
        QMessageBox::warning(this, "Cancel Hold",
                             "Could not cancel hold.");
        return;
    case HoldResult::Success:
        break;
    default:
        QMessageBox::warning(this, "Cancel Hold",
                             "An unexpected error occurred while cancelling the hold.");
        return;
    }

    // Rebuild the holds list after the cancellation
    refreshHoldsList();

    QMessageBox::information(this, "Hold Cancelled",
                             "Your hold has been cancelled.");
}


void AccountWindow::handleCheckIn(Item* item)
{
    if (!item) {
        return;
    }

    performReturn(item->getItemId());
}

void AccountWindow::performReturn(int itemId)
{
    if (!currentUser) {
        QMessageBox::warning(this, "Return Error",
                             "You must be signed in to return items.");
        return;
    }

    if (!returns) {
        QMessageBox::warning(this, "Return Error",
                             "Return service is not available.");
        return;
    }

    ReturnResult result = returns->returnItem(currentUser->getPatronId(), itemId);

    switch (result) {
    case ReturnResult::NoActiveLoan:
        QMessageBox::warning(this, "Return Error",
                             "This item does not have an active loan.");
        return;
    case ReturnResult::CheckedOutByAnotherPatron:
        QMessageBox::warning(this, "Return Error",
                             "This item is checked out by a different patron.");
        return;
    case ReturnResult::InvalidPatronOrItem:
        QMessageBox::warning(this, "Return Error",
                             "Invalid patron or item.");
        return;
    case ReturnResult::MarkReturnedFailed:
        QMessageBox::warning(this, "Return Error",
                             "Could not mark this item as returned.");
        return;
    case ReturnResult::Success:
        break;
    }
    // Update the loans list
    refreshLoansList();





    // Check if there are holds on this item
    int numHolds = 0;
    int firstPatronId = -1;

    if (holds) {
        auto queue = holds->getHoldsByItem(itemId);
        numHolds = static_cast<int>(queue.size());

        if (numHolds > 0 && queue[0]) {
            firstPatronId = queue[0]->getPatronId();
        }
    }

    if (numHolds > 0) {
        QString msg;

        if (firstPatronId != -1) {
            msg = QString(
                      "Item successfully returned.\n\n"
                      "This item is now RESERVED for Patron #%1.\n"
                      "There %2 currently %3 hold(s) on this item.")
                      .arg(firstPatronId)
                      .arg(numHolds == 1 ? "is" : "are")
                      .arg(numHolds);
        } else {
            // Fallback, just in case
            msg = QString(
                      "Item successfully returned.\n\n"
                      "This item is now RESERVED for the next patron in the hold queue.\n"
                      "There %1 currently %2 hold(s) on this item.")
                      .arg(numHolds == 1 ? "is" : "are")
                      .arg(numHolds);
        }

        QMessageBox::information(this, "Return", msg);
    } else {
        QMessageBox::information(this, "Return", "Item successfully returned.");
    }
}

void AccountWindow::closeDetailPopups()
{
    // Close all accountitemui children (loan details)
    const auto loanWindows = this->findChildren<accountitemui*>();
    for (auto *w : loanWindows) {
        if (w) w->close();
    }

    // Close all holditemui children (hold details)
    const auto holdWindows = this->findChildren<holditemui*>();
    for (auto *w : holdWindows) {
        if (w) w->close();
    }
}

void AccountWindow::refreshHoldsList()
{
    ui->listWidget_2->clear();

    if (!currentUser || !holds || !catalogue) {
        ui->listWidget_2->update();
        return;
    }

    auto myHolds = holds->getHoldsByPatron(currentUser->getPatronId());

    for (Hold* hold : myHolds) {
        if (!hold) continue;

        auto itemQueue = holds->getHoldsByItem(hold->getItemId());

        int queuePosition = 1;
        for (size_t i = 0; i < itemQueue.size(); ++i) {
            if (itemQueue[i] && itemQueue[i]->getHoldId() == hold->getHoldId()) {
                queuePosition = static_cast<int>(i) + 1;
                break;
            }
        }

        Item* it = catalogue->getItemById(hold->getItemId());
        // Split the first part and the due date
        QString text;
        if (it) {
            text = QString("%1 - Queue position: %2")
                       .arg(itemRowBase(it))
                       .arg(queuePosition);
        } else {
            text = QString("Unknown item (ID: %1) - Queue position: %2")
                       .arg(hold->getItemId())
                       .arg(queuePosition);
        }

        auto *listItem = new QListWidgetItem(text);
        listItem->setData(Qt::UserRole, hold->getItemId());
        ui->listWidget_2->addItem(listItem);
    }

    ui->listWidget_2->update();
}



void AccountWindow::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    Q_UNUSED(item);
    on_openLoan_clicked();
}

void AccountWindow::on_listWidget_2_itemDoubleClicked(QListWidgetItem *item)
{
    Q_UNUSED(item);
    on_openHold_clicked();
}

void AccountWindow::refreshLoansList()
{
    ui->listWidget->clear();

    if (!currentUser || !catalogue) {
        ui->listWidget->update();
        return;
    }

    auto *loansRepo = &RepoManager::getInstance().getLoanRepo();
    auto activeLoans = loansRepo->getLoanByPatron(currentUser->getPatronId());

    for (Loan* loan : activeLoans) {
        if (!loan) continue;

        Item* item = catalogue->getItemById(loan->getItemId());
        const QString dueStr = QString::fromStdString(ymd(loan->getDueAt()));
        // Split the first part and the due date
        QString text;
        if (item) {
            text = QString("%1 - Due: %2")
                       .arg(itemRowBase(item))
                       .arg(dueStr);
        } else {
            text = QString("Unknown item (ID: %1) - Due: %2")
                       .arg(loan->getItemId())
                       .arg(dueStr);
        }

        auto *listItem = new QListWidgetItem(text);
        listItem->setData(Qt::UserRole, loan->getItemId());
        ui->listWidget->addItem(listItem);
    }

    ui->listWidget->update();
}

