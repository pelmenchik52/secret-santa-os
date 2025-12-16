#include "ServerWindow.h"
#include "ui_ServerWindow.h"
#include "CreateEventWidget.h"
#include "ParticipantsWidget.h"
#include "ResultsWidget.h"
#include <QDebug>

ServerWindow::ServerWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ServerWindow)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

    // Створюємо логіку
    m_serverCore = new ServerCore(this);
    m_shuffleEngine = new ShuffleEngine();

    // Створюємо віджети
    m_createWidget = new CreateEventWidget(this);
    m_participantsWidget = new ParticipantsWidget(this);
    m_resultsWidget = new ResultsWidget(this);

    // Stacked widget для перемикання екранів
    m_stackedWidget = new QStackedWidget(this);
    m_stackedWidget->addWidget(m_createWidget);      // index 0
    m_stackedWidget->addWidget(m_participantsWidget); // index 1
    m_stackedWidget->addWidget(m_resultsWidget);      // index 2

    // Встановлюємо як центральний віджет
    setCentralWidget(m_stackedWidget);

    // Підключаємо сигнали
    connect(m_createWidget, &CreateEventWidget::eventCreated,
            this, &ServerWindow::onEventCreated);

    connect(m_participantsWidget, &ParticipantsWidget::shuffleRequested,
            this, &ServerWindow::onShuffleRequested);

    connect(m_serverCore, &ServerCore::participantAdded,
            this, &ServerWindow::onParticipantAdded);

    // Починаємо з екрану створення події
    m_stackedWidget->setCurrentIndex(0);
}

ServerWindow::~ServerWindow() {
    delete m_shuffleEngine;
    delete ui;
}

void ServerWindow::onEventCreated(QString name, int price) {
    qDebug() << "ServerWindow: Event created!" << name << price;

    // Запускаємо серверну логіку
    m_serverCore->startEvent(name, price);

    // Передаємо дані в ParticipantsWidget
    m_participantsWidget->setEventInfo(name, price);

    m_participantsWidget->setIPCManager(m_serverCore->getIPCManager());


    // Переходимо на екран учасників
    m_stackedWidget->setCurrentIndex(1);
}

void ServerWindow::onParticipantAdded() {
    qDebug() << "ServerWindow: Participant added!";

    // Оновлюємо таблицю учасників
    m_participantsWidget->refreshTable();
}

void ServerWindow::onShuffleRequested() {
    qDebug() << "ServerWindow: Shuffle requested!";

    // Отримуємо доступ до IPC через public getter
    IPCManager* ipc = m_serverCore->getIPCManager();
    if (!ipc) return;

    SharedMemoryState* shm = ipc->getSharedData();
    if (shm) {
        m_shuffleEngine->shuffleParticipants(shm);

        // Передаємо результати в ResultsWidget
        m_resultsWidget->displayResults(shm);

        // Переходимо на екран результатів
        m_stackedWidget->setCurrentIndex(2);
    }
}
