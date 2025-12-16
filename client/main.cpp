#include <QApplication>
#include "ui/ClientWindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    ClientWindow w;
    w.show();
    return a.exec();
}
