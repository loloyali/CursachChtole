#include "mycursach.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    mycursach window;
    window.show();
    return app.exec();
}
