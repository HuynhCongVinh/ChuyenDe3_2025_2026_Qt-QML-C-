#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include <QQmlContext>
#include "controller.h"
// int main(int argc, char *argv[])
// {
// #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
//     QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
// #endif
//     QGuiApplication app(argc, argv);

//     QQmlApplicationEngine engine;
//     const QUrl url(QStringLiteral("qrc:/main.qml"));
//     QObject::connect(
//         &engine,
//         &QQmlApplicationEngine::objectCreated,
//         &app,
//         [url](QObject *obj, const QUrl &objUrl) {
//             if (!obj && url == objUrl)
//                 QCoreApplication::exit(-1);
//         },
//         Qt::QueuedConnection);
//     engine.load(url);

//     return app.exec();
// }
int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;

    Controller needleSpeedCtrl;
    engine.rootContext()->setContextProperty("needleSpeedCtrl", &needleSpeedCtrl);

    Controller needleTacoCtrl;
    engine.rootContext()->setContextProperty("needleTacoCtrl", &needleTacoCtrl);

    Controller buttonCtrl;
    engine.rootContext()->setContextProperty("buttonCtrl", &buttonCtrl);

    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));
    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
