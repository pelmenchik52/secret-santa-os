#ifndef PARTICIPANTSWIDGET_H
#define PARTICIPANTSWIDGET_H

#include <QWidget>
#include "../../common/SharedData.h"

QT_BEGIN_NAMESPACE
namespace Ui { class ParticipantsWidget; }
QT_END_NAMESPACE

// Forward declaration
class IPCManager;

class ParticipantsWidget : public QWidget {
    Q_OBJECT

public:
    explicit ParticipantsWidget(QWidget *parent = nullptr);
    ~ParticipantsWidget();

    // Встановити інфо про подію
    void setEventInfo(QString name, int price);

    // Оновити таблицю учасників
    void refreshTable();

    // Встановити вказівник на IPC (щоб читати дані)
    void setIPCManager(IPCManager* ipc) { m_ipc = ipc; }

signals:
    // Коли натиснута кнопка "Start Shuffling"
    void shuffleRequested();

private slots:
    void on_btnShuffle_clicked();

private:
    Ui::ParticipantsWidget *ui;
    IPCManager* m_ipc;
};

#endif // PARTICIPANTSWIDGET_H
