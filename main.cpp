#include "mainwindow.h"
#include "api.h"
#include <iostream>

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    std::string clientID = Api::getClientID();
    return QApplication::exec();
}
