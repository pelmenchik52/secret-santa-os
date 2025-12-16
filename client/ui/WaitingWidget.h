#ifndef WAITINGWIDGET_H
#define WAITINGWIDGET_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class WaitingWidget; }
QT_END_NAMESPACE

class WaitingWidget : public QWidget {
    Q_OBJECT

public:
    explicit WaitingWidget(QWidget *parent = nullptr);
    ~WaitingWidget();

    void setEventInfo(QString eventName, int price);

private:
    Ui::WaitingWidget *ui;
};

#endif // WAITINGWIDGET_H
