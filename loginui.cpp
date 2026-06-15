#include "loginui.h"
#include "ui_loginui.h"
#include <QLineEdit>

loginUI::loginUI(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::loginUI)
{
    ui->setupUi(this);
    connect(ui->Username, &QLineEdit::returnPressed,
            this, &loginUI::on_loginButton_clicked);
    connect(ui->Password, &QLineEdit::returnPressed,
            this, &loginUI::on_loginButton_clicked);
}
loginUI::~loginUI()
{
    delete ui;
}

void loginUI::on_QuitLogin_clicked()
{
    this->close();
}


void loginUI::on_loginButton_clicked()
{
    QString username = ui->Username->text();
    QString password = ui->Password->text();
    emit loginAttempt(username, password);
}

