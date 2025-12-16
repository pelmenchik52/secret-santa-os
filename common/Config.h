#ifndef CONFIG_H
#define CONFIG_H

// Назви каналів для macOS/Linux (обов'язково починаються зі слеша)
#define SHM_NAME "/santa_shm_v1"
#define MQ_NAME  "/santa_mq_v1"

// Жорсткі ліміти пам'яті
#define MAX_CLIENTS 50
#define MAX_NAME_LEN 64
#define MAX_WISH_LEN 128

#endif // CONFIG_H
