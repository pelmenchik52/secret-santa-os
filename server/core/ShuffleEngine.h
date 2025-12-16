#ifndef SHUFFLEENGINE_H
#define SHUFFLEENGINE_H

#include "../../common/SharedData.h"

class ShuffleEngine {
public:
    ShuffleEngine();

    // Головна функція: перемішати учасників
    // Приймає вказівник на дані в пам'яті
    void shuffleParticipants(SharedMemoryState* sharedData);
};

#endif // SHUFFLEENGINE_H
