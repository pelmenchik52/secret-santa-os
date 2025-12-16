#ifndef MESSAGES_H
#define MESSAGES_H

#include <sys/types.h>
#include "Config.h"

// Структура, яка літає через Message Queue
struct QueueMessage {
    long type;                  // Тип повідомлення (потрібен для mqueue, завжди > 0)
    pid_t pid;                  // Хто відправив
    char name[MAX_NAME_LEN];    // Ім'я
    char wishlist[MAX_WISH_LEN];// Побажання

    QueueMessage() {
        type = 1;
        pid = 0;
        name[0] = '\0';
        wishlist[0] = '\0';
    }
};

#endif // MESSAGES_H
