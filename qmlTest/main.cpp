#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "mainviewmodel.h"
#include "services/weatherservice.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // 手工装配：WeatherService 先于 MainViewModel 构造，保证注入的指针在 ViewModel 生命周期内有效
    WeatherService weatherService;
    MainViewModel viewModel(&weatherService);

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("viewModel"), &viewModel);

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("qmlTest", "Main");

    return QGuiApplication::exec();
}
