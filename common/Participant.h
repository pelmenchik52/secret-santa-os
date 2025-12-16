#ifndef PARTICIPANT_H
#define PARTICIPANT_H

#include <sys/types.h> // для pid_t
#include "Config.h"

struct Participant {
    pid_t pid;                      // ID процесу
    char name[MAX_NAME_LEN];        // Ім'я
    char wishlist[MAX_WISH_LEN];    // Побажання
    bool isReady;                   // Статус готовності

    // Результат (хто кому дарує)
    int targetIndex;                // Індекс отримувача (-1, якщо немає)
    char targetName[MAX_NAME_LEN];  // Ім'я отримувача (для зручності)

    // Конструктор за замовчуванням (для очищення)
    Participant() {
        pid = 0;
        isReady = false;
        targetIndex = -1;
        name[0] = '\0';
        wishlist[0] = '\0';
        targetName[0] = '\0';
    }
};

#endif // PARTICIPANT_H
