#ifndef THEMEMANAGER_H
#define THEMEMANAGER_H

#include <QObject>

class ThemeManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool isLight READ isLight WRITE setIsLight NOTIFY themeChanged)

public:
    explicit ThemeManager(QObject *parent = nullptr);

    bool isLight() const { return m_isLight; }
    void setIsLight(bool value);

    Q_INVOKABLE void toggleTheme(); // gọi từ QML

signals:
    void themeChanged(bool isLight);

private:
    bool m_isLight;
};

#endif // THEMEMANAGER_H
