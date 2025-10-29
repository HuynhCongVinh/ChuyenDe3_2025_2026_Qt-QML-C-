#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "ThemeManager.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;

    // Tạo đối tượng ThemeManager
    ThemeManager themeManager;
    engine.rootContext()->setContextProperty("themeManager", &themeManager);

    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));
    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
