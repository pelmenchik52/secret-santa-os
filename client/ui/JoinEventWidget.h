#ifndef JOINEVENTWIDGET_H
#define JOINEVENTWIDGET_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class JoinEventWidget; }
QT_END_NAMESPACE

class JoinEventWidget : public QWidget {
    Q_OBJECT

public:
    explicit JoinEventWidget(QWidget *parent = nullptr);
    ~JoinEventWidget();

signals:
    void joinRequested(QString name, QString wishlist);

private slots:
    void on_btnJoin_clicked();

private:
    Ui::JoinEventWidget *ui;
    void tryShowPrice();  // Показати ціну ДО введення
};

#endif // JOINEVENTWIDGET_H
