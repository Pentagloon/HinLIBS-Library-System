#include "catalogueitemui.h"
#include "ui_catalogueitemui.h"
#include <sstream>

CatalogueItemUI::CatalogueItemUI(checkOutService& cs, HoldRepo& h,
                                 QWidget *parent, Item* i, int UserType) :
    QWidget(parent),
    ui(new Ui::CatalogueItemUI),
    item(i),
    cs(cs),
    holds(h)
{
    ui->setupUi(this);
    updateStatusLabel();
    if (UserType ==  1){
        ui->pushButton->setVisible(false);
    }
    if (UserType == 2){
        ui->pushButton->setVisible(true);
    }
}

CatalogueItemUI::~CatalogueItemUI()
{
    delete ui;
}

void CatalogueItemUI::updateStatusLabel()
{
    if (!item) {
        ui->metaData->setText("No item data available.");
        return;
    }
    // Basic item info
    std::ostringstream oss;
    item->print(oss);
    std::string text = oss.str();

    // availability status
    auto queue         = holds.getHoldsByItem(item->getItemId());
    const int numHolds = static_cast<int>(queue.size());
    const bool checkedOut = item->isCheckedOut();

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

    // Replace or append availabilityline
    const std::string marker = "Availability Status:";
    std::size_t pos = text.find(marker);

    if (pos != std::string::npos) {
        std::size_t lineEnd = text.find('\n', pos);
        if (lineEnd == std::string::npos)
            lineEnd = text.size();

        std::string replacement = marker + std::string(" ") + availability;
        text.replace(pos, lineEnd - pos, replacement);
    } else {
        // failsafe
        text += "\nAvailability Status: " + availability;
    }

    ui->metaData->setText(QString::fromStdString(text));
}


void CatalogueItemUI::on_checkout_clicked()
{
    emit checkoutInitiated(item);
    updateStatusLabel();
}

void CatalogueItemUI::on_exit_clicked()
{
    this->close();
}

void CatalogueItemUI::on_placeHold_clicked()
{
    emit holdInitiated(item);
    updateStatusLabel();
}

void CatalogueItemUI::on_pushButton_clicked()
{
    emit deleteItemInitiated(item);
    this->close()
;}

