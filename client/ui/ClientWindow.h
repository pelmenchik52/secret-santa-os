#ifndef CLIENTWINDOW_H
#define CLIENTWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QTimer>
#include "../core/ClientCore.h"

QT_BEGIN_NAMESPACE
namespace Ui { class ClientWindow; }
QT_END_NAMESPACE

class JoinEventWidget;
class WaitingWidget;
class ResultWidget;

class ClientWindow : public QMainWindow {
    Q_OBJECT

public:
    ClientWindow(QWidget *parent = nullptr);
    ~ClientWindow();

private slots:
    void onJoinRequested(QString name, QString wishlist);
    void onCheckResults();

private:
    Ui::ClientWindow *ui;

    ClientCore* m_clientCore;

    JoinEventWidget* m_joinWidget;
    WaitingWidget* m_waitingWidget;
    ResultWidget* m_resultWidget;

    QStackedWidget* m_stackedWidget;
    QTimer* m_pollTimer;
};

#endif // CLIENTWINDOW_H
