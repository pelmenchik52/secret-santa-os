#include "SignalHandler.h"
#include <signal.h>
#include <unistd.h>
#include <sys/socket.h>

// Глобальна пара сокетів для безпечного виходу з обробника сигналу
static int sigFd[2];

// Статична функція-обробник (C-style)
static void unixSignalHandler(int unused) {
    Q_UNUSED(unused);
    char a = 1;
    // Пишемо байт у сокет, щоб розбудити Qt Event Loop
    ::write(sigFd[0], &a, sizeof(a));
}

SignalHandler::SignalHandler(QObject *parent) : QObject(parent) {}

void SignalHandler::setupUnixSignals() {
    // Створюємо пару сокетів
    if (::socketpair(AF_UNIX, SOCK_STREAM, 0, sigFd)) return;

    // Реєструємо обробник на Ctrl+C (SIGINT) та завершення (SIGTERM)
    struct sigaction sig;
    sig.sa_handler = unixSignalHandler;
    sigemptyset(&sig.sa_mask);
    sig.sa_flags = 0; // Або SA_RESTART

    sigaction(SIGINT, &sig, nullptr);
    sigaction(SIGTERM, &sig, nullptr);
}
