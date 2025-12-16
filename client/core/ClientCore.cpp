#include "ClientCore.h"

ClientCore::ClientCore(QObject *parent) : QObject(parent) {
    m_ipcClient = new IPCClient();
}

ClientCore::~ClientCore() {
    delete m_ipcClient;
}

bool ClientCore::connectToEvent() {
    return m_ipcClient->connectToSharedMemory();
}

void ClientCore::registerParticipant(QString name, QString wish) {
    m_ipcClient->sendRegistration(name, wish);
}

QString ClientCore::getEventName() {
    return m_ipcClient->getEventName();
}

int ClientCore::getPriceLimit() {
    return m_ipcClient->getPrice();
}
