#ifndef ADDITEM_H
#define ADDITEM_H

#include <QWidget>

namespace Ui {
class AddItem;
}

class AddItem : public QWidget
{
    Q_OBJECT

public:
    explicit AddItem(QWidget *parent = nullptr);
    ~AddItem();
    
signals:
    void itemAdded();

private slots:
    void on_radioButton_clicked();

    void on_radioButton_3_clicked();

    void on_radioButton_4_clicked();

    void on_radioButton_2_clicked();

    void on_pushButton_clicked();

private:
    Ui::AddItem *ui;
    int type;
};

#endif // ADDITEM_H
