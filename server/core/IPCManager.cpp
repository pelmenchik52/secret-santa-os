#include "IPCManager.h"
#include "../../common/SharedData.h"

#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#include <QDebug>

#define FIFO_PATH "/tmp/santa_fifo"

IPCManager::IPCManager()
    : m_sharedData(nullptr), m_shmFd(-1), m_mqFd(-1)
{
}

IPCManager::~IPCManager() {
    if (m_mqFd != -1) {
        close(m_mqFd);
    }

    if (m_shmFd != -1) {
        close(m_shmFd);
    }

    unlink(FIFO_PATH);
}

bool IPCManager::createSharedMemory(QString name, int price) {
    shm_unlink(SHM_NAME);

    m_shmFd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (m_shmFd == -1) {
        qDebug() << "Server: shm_open failed:" << strerror(errno);
        return false;
    }

    if (ftruncate(m_shmFd, sizeof(SharedMemoryState)) == -1) {
        qDebug() << "Server: ftruncate failed:" << strerror(errno);
        return false;
    }

    void* ptr = mmap(0, sizeof(SharedMemoryState), PROT_READ | PROT_WRITE, MAP_SHARED, m_shmFd, 0);
    if (ptr == MAP_FAILED) {
        qDebug() << "Server: mmap failed:" << strerror(errno);
        return false;
    }

    m_sharedData = (SharedMemoryState*)ptr;

    memset(m_sharedData, 0, sizeof(SharedMemoryState));
    strncpy(m_sharedData->eventName, name.toStdString().c_str(), 63);
    m_sharedData->priceLimit = price;
    m_sharedData->count = 0;
    m_sharedData->gameStarted = false;

    qDebug() << "Server: Shared Memory initialized for" << m_sharedData->eventName;
    return true;
}

void IPCManager::createMessageQueue() {
    unlink(FIFO_PATH);

    if (mkfifo(FIFO_PATH, 0666) == -1) {
        qDebug() << "Server: mkfifo failed:" << strerror(errno);
        return;
    }

    m_mqFd = open(FIFO_PATH, O_RDONLY | O_NONBLOCK);

    if (m_mqFd == -1) {
        qDebug() << "Server: open FIFO failed:" << strerror(errno);
    } else {
        qDebug() << "Server: FIFO queue ready at" << FIFO_PATH;
    }
}

bool IPCManager::processNextMessage() {
    if (m_mqFd == -1) return false;

    QueueMessage msg;
    ssize_t bytes_read = read(m_mqFd, &msg, sizeof(msg));

    if (bytes_read == sizeof(msg)) {
        qDebug() << "IPC: Received registration from" << msg.name;
        addParticipantToShm(msg);
        return true;
    }

    return false;
}

void IPCManager::addParticipantToShm(const QueueMessage& msg) {
    if (!m_sharedData) return;

    int idx = m_sharedData->count;
    if (idx < MAX_CLIENTS) {
        m_sharedData->participants[idx].pid = msg.pid;
        strncpy(m_sharedData->participants[idx].name, msg.name, 63);
        strncpy(m_sharedData->participants[idx].wishlist, msg.wishlist, 127);
        m_sharedData->participants[idx].isReady = true;
        m_sharedData->participants[idx].targetIndex = -1;

        m_sharedData->count++;

        qDebug() << "IPC: Added participant. Total:" << m_sharedData->count;
    } else {
        qDebug() << "IPC: Memory full!";
    }
}

