#ifndef SERVERWINDOW_H
#define SERVERWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include "../core/ServerCore.h"
#include "../core/ShuffleEngine.h"

QT_BEGIN_NAMESPACE
namespace Ui { class ServerWindow; }
QT_END_NAMESPACE

// Forward declarations для віджетів
class CreateEventWidget;
class ParticipantsWidget;
class ResultsWidget;

class ServerWindow : public QMainWindow {
    Q_OBJECT

public:
    ServerWindow(QWidget *parent = nullptr);
    ~ServerWindow();

private slots:
    // Слот від CreateEventWidget
    void onEventCreated(QString name, int price);

    // Слот від ParticipantsWidget
    void onShuffleRequested();

    // Слот від ServerCore
    void onParticipantAdded();

private:
    Ui::ServerWindow *ui;

    // Логіка
    ServerCore* m_serverCore;
    ShuffleEngine* m_shuffleEngine;

    // Віджети (екрани)
    CreateEventWidget* m_createWidget;
    ParticipantsWidget* m_participantsWidget;
    ResultsWidget* m_resultsWidget;

    // Stacked widget для перемикання екранів
    QStackedWidget* m_stackedWidget;
};

#endif // SERVERWINDOW_H
