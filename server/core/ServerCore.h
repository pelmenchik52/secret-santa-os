#ifndef SERVERCORE_H
#define SERVERCORE_H

#include <QObject>
#include <QTimer>
#include "IPCManager.h"

class ServerCore : public QObject {
    Q_OBJECT
public:
    explicit ServerCore(QObject *parent = nullptr);
    ~ServerCore();

    // Викликається кнопкою "OK"
    Q_INVOKABLE void startEvent(QString name, int price);

    // Getter для доступу до IPC
    IPCManager* getIPCManager() const;

signals:
    // Сигнал для UI (оновити таблицю)
    void participantAdded();

private slots:
    // Таймер викликає це
    void onCheckQueue();

private:
    IPCManager* m_ipcManager;
    QTimer* m_timer;
};

#endif // SERVERCORE_H
