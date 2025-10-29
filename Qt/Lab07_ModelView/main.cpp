#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "ThemeManager.h"
#include "DeviceModel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;

    // Tạo đối tượng ThemeManager
    ThemeManager themeManager;
    engine.rootContext()->setContextProperty("themeManager", &themeManager);

    DeviceModel deviceModel;
    engine.rootContext()->setContextProperty("deviceModel", &deviceModel);

    qmlRegisterUncreatableType<DeviceModel>("com.example.devicemodel", 1, 0, "DeviceModel", "Used as context only");

    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));
    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
