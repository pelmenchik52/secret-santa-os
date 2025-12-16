#ifndef LAUNCHERWINDOW_H
#define LAUNCHERWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class LauncherWindow; }
QT_END_NAMESPACE

class LauncherWindow : public QMainWindow
{
    Q_OBJECT

public:
    LauncherWindow(QWidget *parent = nullptr);
    ~LauncherWindow();

private slots:
    // Слоти для наших кнопок
    void on_btnAdmin_clicked();
    void on_btnGuest_clicked();

private:
    Ui::LauncherWindow *ui;
    
    // Допоміжна функція для запуску EXE
    void launchApp(QString appName);
};

#endif // LAUNCHERWINDOW_H