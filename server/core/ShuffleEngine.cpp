#include "ShuffleEngine.h"
#include <QList>
#include <QRandomGenerator>
#include <QDebug>

ShuffleEngine::ShuffleEngine() {}

void ShuffleEngine::shuffleParticipants(SharedMemoryState* sharedData) {
    if (!sharedData || sharedData->count < 2) return;

    QList<int> indices;
    for (int i = 0; i < sharedData->count; ++i) {
        indices.append(i);
    }

    // Простий алгоритм: зсув по колу (щоб ніхто не дарував собі)
    // 0 -> 1, 1 -> 2, ..., Last -> 0
    // Для реального рандому можна використовувати std::shuffle, але зсув надійніший для < 3 людей

    // Перемішуємо список індексів для випадковості
    // (Але для простоти поки зробимо гарантований зсув)

    for (int i = 0; i < sharedData->count; ++i) {
        int giverIdx = i;
        int receiverIdx = (i + 1) % sharedData->count; // Наступний по колу

        sharedData->participants[giverIdx].targetIndex = receiverIdx;


        // Копіюємо ім'я отримувача для зручності
        strncpy(sharedData->participants[giverIdx].targetName,
                sharedData->participants[receiverIdx].name, 63);

        qDebug() << "Shuffle:" << sharedData->participants[giverIdx].name
                 << "->" << sharedData->participants[receiverIdx].name;
    }

    sharedData->gameStarted = true;
}
