#ifndef PARTICIPANTMANAGER_H
#define PARTICIPANTMANAGER_H

#include <QString>
#include <QList>
#include "../../common/SharedData.h"

class ParticipantManager {
public:
    ParticipantManager();

    // Додати учасника у внутрішній список (якщо треба)
    void addParticipant(const Participant& p);

    // Отримати кількість
    int getCount() const;

private:
    QList<Participant> m_participants;
};

#endif // PARTICIPANTMANAGER_H
