#ifndef CLIENTCORE_H
#define CLIENTCORE_H

#include <QObject>
#include "IPCClient.h"

class ClientCore : public QObject {
    Q_OBJECT
public:
    explicit ClientCore(QObject *parent = nullptr);
    ~ClientCore();

    bool connectToEvent();
    void registerParticipant(QString name, QString wish);
    QString getEventName();
    int getPriceLimit();

private:
    IPCClient* m_ipcClient;
};

#endif // CLIENTCORE_H
