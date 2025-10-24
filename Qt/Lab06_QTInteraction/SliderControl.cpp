#include "controller.h"
#include <QDebug>

Controller::Controller(QObject *parent) : QObject(parent) {}

double Controller::angle() const
{
    return m_angle;
}

void Controller::setAngle(double angle)
{
    if (qFuzzyCompare(angle, m_angle))
        return;

    m_angle = angle;
    emit angleChanged();
}

void Controller::updateFromSlider(double value)
{
    // Giả sử slider từ 0 → 200, quy đổi sang -30 → 210
    double newAngle = -30 + (value / 200.0) * 240.0; // (210 - (-30)) = 240°
    setAngle(newAngle);
    qDebug() << "Slider value:" << value << " -> Angle:" << newAngle;
}
