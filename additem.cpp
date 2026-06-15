#include "additem.h"
#include "ui_additem.h"
#include <QMessageBox>
#include <memory>
#include "RepoManager.h"
#include "ObjectDefs.h"

AddItem::AddItem(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::AddItem),
    type(0)
{
    ui->setupUi(this);
    ui->ISBN->setVisible(false);
    ui->DeweyDecimal->setVisible(false);
    ui->Genre->setVisible(false);
    ui->Rating->setVisible(false);
}

AddItem::~AddItem()
{
    delete ui;
}

void AddItem::on_radioButton_clicked()
{
    ui->ISBN->setVisible(true);
    ui->DeweyDecimal->setVisible(true);
    ui->Genre->setVisible(false);
    ui->Rating->setVisible(false);
    ui->pushButton->setVisible(true);
    type = 1; //Non-Fiction
}


void AddItem::on_radioButton_3_clicked()
{
    ui->ISBN->setVisible(true);
    ui->DeweyDecimal->setVisible(false);
    ui->Genre->setVisible(false);
    ui->Rating->setVisible(false);
    ui->pushButton->setVisible(true);
    type = 3; //Fiction
}


void AddItem::on_radioButton_4_clicked()
{
    ui->ISBN->setVisible(false);
    ui->DeweyDecimal->setVisible(false);
    ui->Genre->setVisible(true);
    ui->Rating->setVisible(true);
    ui->pushButton->setVisible(true);
    type = 4; //Video Game
}


void AddItem::on_radioButton_2_clicked()
{
    ui->ISBN->setVisible(false);
    ui->DeweyDecimal->setVisible(false);
    ui->Genre->setVisible(true);
    ui->Rating->setVisible(true);
    ui->pushButton->setVisible(true);
    type = 2; //Movie
}


void AddItem::on_pushButton_clicked()
{
    if (type == 0) {
        QMessageBox::warning(this, "Add Item", "Please select an item type first.");
        return;
    }

    const QString titleQ  = ui->Title->text().trimmed();
    const QString authorQ = ui->Author->text().trimmed();

    if (titleQ.isEmpty() || authorQ.isEmpty()) {
        QMessageBox::warning(this, "Add Item", "Title and Author are required.");
        return;
    }

    std::unique_ptr<Item> newItem;

    switch (type) {
    case 1: { // Non-Fiction
        const QString isbnQ  = ui->ISBN->text().trimmed();
        const QString deweyQ = ui->DeweyDecimal->text().trimmed();
        if (isbnQ.isEmpty() || deweyQ.isEmpty()) {
            QMessageBox::warning(this, "Add Item", "ISBN and Dewey Decimal are required for Non-Fiction.");
            return;
        }
        newItem = std::make_unique<NonFictionBook>(
            titleQ.toStdString(), authorQ.toStdString(),
            isbnQ.toStdString(), deweyQ.toStdString()
        );
        break;
    }
    case 3: { // Fiction
        const QString isbnQ = ui->ISBN->text().trimmed();
        if (isbnQ.isEmpty()) {
            QMessageBox::warning(this, "Add Item", "ISBN is required for Fiction.");
            return;
        }
        newItem = std::make_unique<FictionBook>(
            titleQ.toStdString(), authorQ.toStdString(),
            isbnQ.toStdString()
        );
        break;
    }
    case 2: { // Movie
        const QString genreQ  = ui->Genre->text().trimmed();
        const QString ratingQ = ui->Rating->text().trimmed();
        if (genreQ.isEmpty() || ratingQ.isEmpty()) {
            QMessageBox::warning(this, "Add Item", "Genre and Rating are required for Movies.");
            return;
        }
        newItem = std::make_unique<Movie>(
            titleQ.toStdString(), authorQ.toStdString(),
            genreQ.toStdString(), ratingQ.toStdString()
        );
        break;
    }
    case 4: { // Video Game
        const QString genreQ  = ui->Genre->text().trimmed();
        const QString ratingQ = ui->Rating->text().trimmed();
        if (genreQ.isEmpty() || ratingQ.isEmpty()) {
            QMessageBox::warning(this, "Add Item", "Genre and Rating are required for Video Games.");
            return;
        }
        newItem = std::make_unique<VideoGame>(
            titleQ.toStdString(), authorQ.toStdString(),
            genreQ.toStdString(), ratingQ.toStdString()
        );
        break;
    }
    default:
        QMessageBox::warning(this, "Add Item", "Unknown item type.");
        return;
    }

    // Add the new item to the catalogue
    RepoManager::getInstance().getCatalogue().addItem(std::move(newItem));

    QMessageBox::information(this, "Add Item", "Item added successfully.");
    emit itemAdded();
    close();
}
