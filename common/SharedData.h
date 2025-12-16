#ifndef SHAREDDATA_H
#define SHAREDDATA_H

#include <sys/types.h>

// Константи імен (починаються зі слеша для macOS/Linux)
#define SHM_NAME "/santa_shm_v1"
#define MQ_NAME  "/santa_mq_v1"

// Обмеження
#define MAX_CLIENTS 50

// Структура одного учасника (лежить в Shared Memory)
struct Participant {
    pid_t pid;              // ID процесу
    char name[64];          // Ім'я
    char wishlist[128];     // Побажання
    bool isReady;           // Чи готовий до жеребкування

    // Результат (хто кому дарує)
    int targetIndex;        // Індекс отримувача (-1 якщо немає)
    char targetName[64];    // Ім'я отримувача
};

// Головна структура стану (Shared Memory)
struct SharedMemoryState {
    char eventName[64];     // Назва події
    int priceLimit;         // Бюджет
    int count;              // Поточна кількість учасників
    bool gameStarted;       // Чи проведено жеребкування

    // Масив учасників
    Participant participants[MAX_CLIENTS];
};

// Структура повідомлення для черги (Message Queue)
struct QueueMessage {
    char name[64];
    char wishlist[128];
    pid_t pid;
};

#endif // SHAREDDATA_H
