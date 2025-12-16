#include "ParticipantsWidget.h"
#include "ui_ParticipantsWidget.h"
#include "../core/IPCManager.h"
#include <QMessageBox>

ParticipantsWidget::ParticipantsWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ParticipantsWidget)
    , m_ipc(nullptr)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

    // Налаштовуємо таблицю
    ui->tableWidget->setColumnCount(2);
    ui->tableWidget->setHorizontalHeaderLabels({"Name", "Wishlist"});
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setSelectionMode(QAbstractItemView::NoSelection);
}

ParticipantsWidget::~ParticipantsWidget() {
    delete ui;
}

void ParticipantsWidget::setEventInfo(QString name, int price) {
    ui->labelEventName->setText("Event: " + name);
    ui->labelPrice->setText("Price Limit: $" + QString::number(price));
}

void ParticipantsWidget::refreshTable() {
    if (!m_ipc) {
        qDebug() << "ParticipantsWidget: m_ipc is NULL!";
        return;
    }

    SharedMemoryState* shm = m_ipc->getSharedData();
    if (!shm) {
        qDebug() << "ParticipantsWidget: shm is NULL!";
        return;
    }

    // Очищаємо таблицю
    ui->tableWidget->setRowCount(0);

    // Додаємо учасників
    for (int i = 0; i < shm->count; ++i) {
        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);

        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(shm->participants[i].name));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(shm->participants[i].wishlist));
    }

    // Оновлюємо лічильник
    ui->labelCount->setText("Participants: " + QString::number(shm->count));
}
void ParticipantsWidget::on_btnShuffle_clicked() {
    if (!m_ipc) return;

    SharedMemoryState* shm = m_ipc->getSharedData();
    if (!shm || shm->count < 2) {
        QMessageBox::warning(this, "Error",
                             "Need at least 2 participants to start shuffling!");
        return;
    }

    emit shuffleRequested();
}
