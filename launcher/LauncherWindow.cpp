#include "LauncherWindow.h"
#include "ui_LauncherWindow.h" // Згенерований Qt файл
#include <QProcess>
#include <QCoreApplication>
#include <QDir>
#include <QMessageBox>
#include <fcntl.h>
#define FIFO_PATH "/tmp/santa_fifo"

LauncherWindow::LauncherWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LauncherWindow)
{
    ui->setupUi(this);
}

LauncherWindow::~LauncherWindow()
{
    delete ui;
}

void LauncherWindow::launchApp(QString appName)
{
    // 1. Дізнаємося, де лежить наш Launcher.exe
    QString programDir = QCoreApplication::applicationDirPath();

    // 2. Формуємо шлях до Server або Client
    // На Windows треба додати ".exe"
#ifdef Q_OS_WIN
    QString programPath = programDir + "/" + appName + ".exe";
#else
    QString programPath = programDir + "/" + appName;
#endif

    // 3. Запускаємо!
    // startDetached означає, що нова програма житиме своїм життям,
    // навіть якщо Лаунчер закриється.
    bool success = QProcess::startDetached(programPath, QStringList());

    if (!success) {
        QMessageBox::critical(this, "Error",
                              "Не вдалося знайти файл:\n" + programPath +
                                  "\nПереконайтеся, що ви скомпілювали весь проект!");
    } else {


    }
}

void LauncherWindow::on_btnAdmin_clicked()
{
    launchApp("Server"); // Має співпадати з назвою в add_executable(Server ...)
}

void LauncherWindow::on_btnGuest_clicked()
{
    int test = open(FIFO_PATH, O_WRONLY);

    if (test == -1) {
        QMessageBox::warning(this, "Error", "Server isn't created yet!))");
        return;
    }
    launchApp("Client"); // Має співпадати з назвою в add_executable(Client ...)
}
