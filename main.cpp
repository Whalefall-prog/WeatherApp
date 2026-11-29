#include "weatherwidget.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    WeatherWidget w;
    w.show();
    return QApplication::exec();
}
