#include "WaitingWidget.h"
#include "ui_WaitingWidget.h"

WaitingWidget::WaitingWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WaitingWidget)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);
}

WaitingWidget::~WaitingWidget() {
    delete ui;
}

void WaitingWidget::setEventInfo(QString eventName, int price) {
    ui->labelEventName->setText("Welcome to: " + eventName);
    ui->labelPrice->setText("Price Limit: $" + QString::number(price));
}
