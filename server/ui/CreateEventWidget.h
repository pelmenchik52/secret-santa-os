#ifndef CREATEEVENTWIDGET_H
#define CREATEEVENTWIDGET_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class CreateEventWidget; }
QT_END_NAMESPACE

class CreateEventWidget : public QWidget {
    Q_OBJECT

public:
    explicit CreateEventWidget(QWidget *parent = nullptr);
    ~CreateEventWidget();

signals:
    // Сигнал коли користувач натиснув OK
    void eventCreated(QString name, int price);

private slots:
    void on_btnOK_clicked();

private:
    Ui::CreateEventWidget *ui;
};

#endif // CREATEEVENTWIDGET_H
