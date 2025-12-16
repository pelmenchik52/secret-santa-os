#include "ClientWindow.h"
#include "ui_ClientWindow.h"
#include "JoinEventWidget.h"
#include "WaitingWidget.h"
#include "ResultWidget.h"
#include "../core/IPCClient.h"
#include "../../common/SharedData.h"
#include <QMessageBox>
#include <QDebug>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>

ClientWindow::ClientWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ClientWindow)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

    m_clientCore = new ClientCore(this);

    // Створюємо віджети
    m_joinWidget = new JoinEventWidget(this);
    m_waitingWidget = new WaitingWidget(this);
    m_resultWidget = new ResultWidget(this);

    // Stacked widget
    m_stackedWidget = new QStackedWidget(this);
    m_stackedWidget->addWidget(m_joinWidget);     // 0
    m_stackedWidget->addWidget(m_waitingWidget);  // 1
    m_stackedWidget->addWidget(m_resultWidget);   // 2

    setCentralWidget(m_stackedWidget);

    // Підключаємо сигнали
    connect(m_joinWidget, &JoinEventWidget::joinRequested,
            this, &ClientWindow::onJoinRequested);

    // Таймер для перевірки результатів (кожні 2 секунди)
    m_pollTimer = new QTimer(this);
    connect(m_pollTimer, &QTimer::timeout, this, &ClientWindow::onCheckResults);

    // Починаємо з екрану підключення
    m_stackedWidget->setCurrentIndex(0);
}

ClientWindow::~ClientWindow() {
    m_pollTimer->stop();
    delete ui;
}

void ClientWindow::onJoinRequested(QString name, QString wishlist) {
    qDebug() << "ClientWindow: Join requested" << name;

    // Спробувати підключитись
    if (!m_clientCore->connectToEvent()) {
        QMessageBox::critical(this, "Error",
                              "Cannot connect to event!\n\nMake sure the server is running.");
        return;
    }

    // Отримуємо інфо про подію
    QString eventName = m_clientCore->getEventName();
    int price = m_clientCore->getPriceLimit();

    // Надсилаємо реєстрацію
    m_clientCore->registerParticipant(name, wishlist);

    // Показуємо екран очікування
    m_waitingWidget->setEventInfo(eventName, price);
    m_stackedWidget->setCurrentIndex(1);

    // Запускаємо таймер перевірки результатів
    m_pollTimer->start(2000);
}

void ClientWindow::onCheckResults() {
    // Читаємо shared memory щоб перевірити чи є результат
    int shmFd = shm_open(SHM_NAME, O_RDONLY, 0666);
    if (shmFd == -1) {
        return; // Пам'ять не доступна
    }

    void* ptr = mmap(0, sizeof(SharedMemoryState), PROT_READ, MAP_SHARED, shmFd, 0);
    if (ptr == MAP_FAILED) {
        //close(shmFd);
        return;
    }

    SharedMemoryState* shm = (SharedMemoryState*)ptr;

    // Перевіряємо чи жеребкування завершене
    if (shm->gameStarted) {
        qDebug() << "ClientWindow: Shuffle completed! Showing results...";

        // Знаходимо свого учасника по PID
        pid_t myPid = getpid();

        for (int i = 0; i < shm->count; ++i) {
            if (shm->participants[i].pid == myPid) {
                // Знайшли себе!
                QString receiverName = shm->participants[i].targetName;
                QString receiverWish = "";

                // Знаходимо побажання отримувача
                int targetIdx = shm->participants[i].targetIndex;
                if (targetIdx >= 0 && targetIdx < shm->count) {
                    receiverWish = QString::fromUtf8(shm->participants[targetIdx].wishlist);
                }

                // Показуємо результат
                m_resultWidget->showResult(receiverName, receiverWish);
                m_stackedWidget->setCurrentIndex(2);

                // Зупиняємо таймер
                m_pollTimer->stop();
                break;
            }
        }
    }

    munmap(ptr, sizeof(SharedMemoryState));
    //close(shmFd);
}
