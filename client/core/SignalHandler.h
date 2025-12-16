#ifndef SIGNALHANDLER_H
#define SIGNALHANDLER_H

#include <QObject>

class SignalHandler : public QObject {
    Q_OBJECT
public:
    explicit SignalHandler(QObject *parent = nullptr);

    // Тут можна налаштувати обробку системних сигналів (SIGINT і т.д.)
    void setupUnixSignals();

signals:
    void appQuitRequest(); // Сигнал "Програма закривається"
};

#endif // SIGNALHANDLER_H
