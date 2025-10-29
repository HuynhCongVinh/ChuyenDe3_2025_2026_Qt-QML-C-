#include "ThemeManager.h"
#include <QDebug>

ThemeManager::ThemeManager(QObject *parent)
    : QObject(parent),
    m_isLight(true)
{
}

void ThemeManager::setIsLight(bool value)
{
    if (m_isLight == value)
        return;
    m_isLight = value;
    emit themeChanged(m_isLight);
}

void ThemeManager::toggleTheme()
{
    m_isLight = !m_isLight;
    qDebug() << "Theme switched to:" << (m_isLight ? "Light" : "Dark");
    emit themeChanged(m_isLight);
}
