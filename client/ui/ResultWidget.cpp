#include "ResultWidget.h"
#include "ui_ResultWidget.h"

ResultWidget::ResultWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ResultWidget)
{

    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);
}

ResultWidget::~ResultWidget() {
    delete ui;
}

void ResultWidget::showResult(QString receiverName, QString receiverWish) {
    ui->labelReceiver->setText("You send gift to: " + receiverName);
    ui->labelWish->setText("Their wishlist:\n" + receiverWish);
}
