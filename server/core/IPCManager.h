#ifndef IPCMANAGER_H
#define IPCMANAGER_H

#include <QString>

struct SharedMemoryState; // Forward declaration
struct QueueMessage;

class IPCManager {
public:
    IPCManager();
    ~IPCManager();

    // 1. Створити Shared Memory
    bool createSharedMemory(QString name, int price);

    // 2. Створити FIFO (замість Message Queue)
    void createMessageQueue();

    // 3. Перевірити наявність нових листів
    bool processNextMessage();

    // Отримати доступ до даних
    SharedMemoryState* getSharedData() const { return m_sharedData; }

private:
    void addParticipantToShm(const QueueMessage& msg);

    SharedMemoryState* m_sharedData;
    int m_shmFd;
    int m_mqFd;  // Тепер це file descriptor для FIFO
};

#endif // IPCMAN#ifndef IPCMANAGER_H
