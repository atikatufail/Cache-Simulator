#include <QApplication>
#include "mainwindow.h"

// Application entry point. Creates the Qt application and shows the main window.
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MainWindow window;
    window.setWindowTitle("Interactive Parameterized Cache Simulator");
    window.resize(1000, 800);
    window.show();
    return app.exec();
}
