
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQmlComponent>

#include "InterfaceManager.hpp"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.rootContext()->setContextProperty("InterfaceManager", VideoMarkerDemo::InterfaceManager::getInstance());

    qmlRegisterUncreatableType<VideoMarkerDemo::InterfaceType>("InterfaceType", 1, 0, "InterfaceType", "Video Interface Types");

    engine.load("qrc:/qmls/Main.qml");

    return QGuiApplication::exec();
}
