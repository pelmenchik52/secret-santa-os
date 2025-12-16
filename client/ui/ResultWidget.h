#ifndef RESULTWIDGET_H
#define RESULTWIDGET_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class ResultWidget; }
QT_END_NAMESPACE

class ResultWidget : public QWidget {
    Q_OBJECT

public:
    explicit ResultWidget(QWidget *parent = nullptr);
    ~ResultWidget();

    void showResult(QString receiverName, QString receiverWish);

private:
    Ui::ResultWidget *ui;
};

#endif // RESULTWIDGET_H
