#ifndef IPCCLIENT_H
#define IPCCLIENT_H

#include <QString>

struct SharedMemoryState; // Forward declaration

class IPCClient {
public:
    IPCClient();
    ~IPCClient();

    // Підключитися до існуючої пам'яті
    bool connectToSharedMemory();

    // Відправити заявку в чергу
    void sendRegistration(QString name, QString wish);

    // Гетери
    QString getEventName();
    int getPrice();

private:
    SharedMemoryState* m_clientData;
    int m_shmFd;
};

#endif // IPCCLIENT_H
