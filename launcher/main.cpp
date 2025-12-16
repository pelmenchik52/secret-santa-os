#include <QApplication>
#include "LauncherWindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Створюємо і показуємо лаунчер
    LauncherWindow w;
    w.show();

    return a.exec();
}
