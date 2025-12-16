#include "IPCClient.h"
#include "../../common/SharedData.h"

#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

#define FIFO_PATH "/tmp/santa_fifo"

IPCClient::IPCClient() : m_clientData(nullptr), m_shmFd(-1) {}

IPCClient::~IPCClient() {
    if (m_shmFd != -1) close(m_shmFd);
}

bool IPCClient::connectToSharedMemory() {
    // Відкриваємо існуючу пам'ять
    m_shmFd = shm_open(SHM_NAME, O_RDWR, 0666);
    if (m_shmFd == -1) {
        printf("Client: Memory not found\n");
        return false;
    }

    void* ptr = mmap(0, sizeof(SharedMemoryState), PROT_READ | PROT_WRITE, MAP_SHARED, m_shmFd, 0);
    if (ptr == MAP_FAILED) {
        perror("Client: mmap failed");
        return false;
    }

    m_clientData = (SharedMemoryState*)ptr;
    printf("Client: Connected to '%s'\n", m_clientData->eventName);
    return true;
}

void IPCClient::sendRegistration(QString name, QString wish) {
    // Відкриваємо FIFO для запису
    int fifo_fd = open(FIFO_PATH, O_WRONLY);

    if (fifo_fd == -1) {
        perror("Client: Cannot open FIFO");
        return;
    }

    QueueMessage msg;
    msg.pid = getpid();
    strncpy(msg.name, name.toStdString().c_str(), 63);
    msg.name[63] = '\0';

    strncpy(msg.wishlist, wish.toStdString().c_str(), 127);
    msg.wishlist[127] = '\0';

    // Відправка через FIFO
    if (write(fifo_fd, &msg, sizeof(msg)) == -1) {
        perror("Client: write to FIFO failed");
    } else {
        printf("Client: Registration sent for %s\n", msg.name);
    }

    close(fifo_fd);
}

QString IPCClient::getEventName() {
    if (m_clientData) return QString::fromUtf8(m_clientData->eventName);
    return "";
}

int IPCClient::getPrice() {
    if (m_clientData) return m_clientData->priceLimit;
    return 0;
}
