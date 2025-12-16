#include "CreateEventWidget.h"
#include "ui_CreateEventWidget.h"
#include <QMessageBox>

CreateEventWidget::CreateEventWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CreateEventWidget)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);
}

CreateEventWidget::~CreateEventWidget() {
    delete ui;
}

void CreateEventWidget::on_btnOK_clicked() {


    QString name = ui->lineEditName->text().trimmed();
    int price = ui->spinBoxPrice->value();

    // Валідація
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please enter event name!");
        return;
    }

    if (price <= 0) {
        QMessageBox::warning(this, "Error", "Price must be greater than 0!");
        return;
    }

    // Відправляємо сигнал
    emit eventCreated(name, price);
}
