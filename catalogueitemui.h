#ifndef CATALOGUEITEMUI_H
#define CATALOGUEITEMUI_H

#include <QWidget>
#include "ObjectDefs.h"
#include "checkOutService.h"
#include "HoldRepo.h"
#include <iostream>
#include <sstream>
#include <string>

namespace Ui {
class CatalogueItemUI;
}

class CatalogueItemUI : public QWidget
{
    Q_OBJECT

public:
    explicit CatalogueItemUI(checkOutService& cs, HoldRepo& h, QWidget *parent = nullptr, Item* i = nullptr, int UserType = 0);
    ~CatalogueItemUI();

signals:
    void checkoutInitiated(Item* item);
    void holdInitiated(Item* item);
    void deleteItemInitiated(Item* item);

private slots:

    void on_checkout_clicked();

    void on_exit_clicked();

    void on_placeHold_clicked();

    void on_pushButton_clicked();

private:
    Ui::CatalogueItemUI *ui;
    Item*  item;
    checkOutService& cs;
    HoldRepo& holds;

    void updateStatusLabel();
};

#endif // CATALOGUEITEMUI_H
