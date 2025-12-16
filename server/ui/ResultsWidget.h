#ifndef RESULTSWIDGET_H
#define RESULTSWIDGET_H

#include <QWidget>
#include "../../common/SharedData.h"

QT_BEGIN_NAMESPACE
namespace Ui { class ResultsWidget; }
QT_END_NAMESPACE

class ResultsWidget : public QWidget {
    Q_OBJECT

public:
    explicit ResultsWidget(QWidget *parent = nullptr);
    ~ResultsWidget();

    // Показати результати жеребкування
    void displayResults(SharedMemoryState* shm);

private slots:
    void on_btnSaveLog_clicked();

private:
    Ui::ResultsWidget *ui;
    SharedMemoryState* m_currentData;
};

#endif // RESULTSWIDGET_H
