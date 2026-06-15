#include "holditemui.h"
#include "ui_holditemui.h"
#include <sstream>

holditemui::holditemui(QWidget *parent,Item* i): QWidget(parent), ui(new Ui::holditemui), currentItem(i) {
    ui->setupUi(this);

    if (currentItem) {
        std::ostringstream oss;
        currentItem->print(oss);
        ui->label->setText(QString::fromStdString(oss.str()));
    } else {
        ui->label->setText("No item selected.");
    }

}


holditemui::~holditemui()
{
    delete ui;
}
void holditemui::setMetaText(const QString &text)
{
    ui->label->setText(text);
}



void holditemui::on_return_2_clicked()
{
    this->close();
}


void holditemui::on_pushButton_clicked()
{
    if (currentItem) {
        emit cancelHoldRequested(currentItem);
    }
    this->close();
}

