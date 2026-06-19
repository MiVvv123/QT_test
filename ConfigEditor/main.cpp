#include "ConfigEditor.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    ConfigEditor window;
    window.show();
    return app.exec();
}
