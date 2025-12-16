#include <QApplication>
#include "ui/ServerWindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Створюємо і показуємо вікно сервера
    ServerWindow w;
    w.show();

    return a.exec();
}
