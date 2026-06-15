#include "accountitemui.h"
#include "ui_accountitemui.h"
#include <sstream>

accountitemui::accountitemui(QWidget *parent,
                             Item* i)
    : QWidget(parent),
      ui(new Ui::accountitemui),
      currentItem(i)
{
    ui->setupUi(this);

    if (currentItem) {
        std::ostringstream oss;
        currentItem->print(oss);
        ui->label->setText(QString::fromStdString(oss.str()));
    } else {
        ui->label->setText("No item selected.");
    }
}

accountitemui::~accountitemui()
{
    delete ui;
}

void accountitemui::setMetaText(const QString &text)
{
    ui->label->setText(text);
}


void accountitemui::on_exit_clicked()
{
    this->close();
}


void accountitemui::on_CheckIn_clicked()
{
    //check In functionality
    if (currentItem) {
        emit checkInRequested(currentItem);
    }
    this->close();
}

