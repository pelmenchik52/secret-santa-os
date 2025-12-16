#include "JoinEventWidget.h"
#include "ui_JoinEventWidget.h"
#include "../core/IPCClient.h"
#include "../../common/SharedData.h"
#include <QMessageBox>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>

JoinEventWidget::JoinEventWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::JoinEventWidget)
{
    ui->setupUi(this);


    setAttribute(Qt::WA_StyledBackground, true);


    // Спробувати підключитись і показати ціну
    tryShowPrice();
}

JoinEventWidget::~JoinEventWidget() {
    delete ui;
}

void JoinEventWidget::tryShowPrice() {
    // Підключаємось до shared memory щоб показати ціну
    int shmFd = shm_open(SHM_NAME, O_RDONLY, 0666);
    if (shmFd == -1) {
        ui->labelPrice->setText("⚠️ Server not started yet");
        ui->labelPrice->setStyleSheet("color: orange;");
        return;
    }

    void* ptr = mmap(0, sizeof(SharedMemoryState), PROT_READ, MAP_SHARED, shmFd, 0);
    if (ptr != MAP_FAILED) {
        SharedMemoryState* shm = (SharedMemoryState*)ptr;

        QString eventName = QString::fromUtf8(shm->eventName);
        int price = shm->priceLimit;

        ui->labelPrice->setText(QString("Event: %1\nPrice Limit: $%2")
                                    .arg(eventName).arg(price));
        ui->labelPrice->setStyleSheet("color: green; font-weight: bold;");

        munmap(ptr, sizeof(SharedMemoryState));
    }

    //close(shmFd);
}

void JoinEventWidget::on_btnJoin_clicked() {
    QString name = ui->lineEditName->text().trimmed();
    QString wishlist = ui->textEditWishlist->toPlainText().trimmed();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please enter your name!");
        return;
    }

    if (wishlist.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please enter your wishlist!");
        return;
    }

    emit joinRequested(name, wishlist);
}
