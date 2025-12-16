#include "ServerCore.h"
#include "../../common/SharedData.h"
#include <QDebug>

ServerCore::ServerCore(QObject *parent) : QObject(parent) {
    m_ipcManager = new IPCManager();

    // Таймер для перевірки черги кожні 500мс
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &ServerCore::onCheckQueue);
}

ServerCore::~ServerCore() {
    m_timer->stop();
    delete m_ipcManager;
}

IPCManager* ServerCore::getIPCManager() const {
    return m_ipcManager;
}

void ServerCore::startEvent(QString name, int price) {
    qDebug() << "ServerCore: Starting event" << name << "with price" << price;

    // Створюємо Shared Memory
    if (!m_ipcManager->createSharedMemory(name, price)) {
        qDebug() << "Failed to create shared memory!";
        return;
    }

    // Створюємо Message Queue
    m_ipcManager->createMessageQueue();

    // Запускаємо таймер для читання повідомлень
    m_timer->start(500); // Кожні 500мс перевіряємо чергу

    qDebug() << "ServerCore: Event started, listening for participants...";
}

void ServerCore::onCheckQueue() {
    // Читаємо всі повідомлення з черги
    while (m_ipcManager->processNextMessage()) {
        // Кожен раз коли додається учасник - сигналимо UI
        emit participantAdded();
    }
}
