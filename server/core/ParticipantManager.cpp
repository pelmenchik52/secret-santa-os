#include "ParticipantManager.h"

ParticipantManager::ParticipantManager() {}

void ParticipantManager::addParticipant(const Participant& p) {
    m_participants.append(p);
}

int ParticipantManager::getCount() const {
    return m_participants.size();
}
