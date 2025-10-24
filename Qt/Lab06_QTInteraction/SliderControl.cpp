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

//==============================
bool Controller::turnLeft() const { return m_turnLeft; }
bool Controller::turnRight() const { return m_turnRight; }
bool Controller::headLight() const { return m_headLight; }


// --- Toggle ---
void Controller::toggleTurnLeft() {
    m_turnLeft = !m_turnLeft;
    emit turnLeftChanged();
}

void Controller::toggleTurnRight() {
    m_turnRight = !m_turnRight;
    emit turnRightChanged();
}

void Controller::toggleHeadLight() {
    m_headLight = !m_headLight;
    emit headLightChanged();
}

// --- Setter ---
void Controller::setTurnLeft(bool value) {
    if (m_turnLeft == value)
        return;
    m_turnLeft = value;
    emit turnLeftChanged();
}

void Controller::setTurnRight(bool value) {
    if (m_turnRight == value)
        return;
    m_turnRight = value;
    emit turnRightChanged();
}

void Controller::setHeadLight(bool value) {
    if (m_headLight == value)
        return;
    m_headLight = value;
    emit headLightChanged();
}
