#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>

class Controller : public QObject
{
    Q_OBJECT
    Q_PROPERTY(double angle READ angle WRITE setAngle NOTIFY angleChanged)

    Q_PROPERTY(bool turnLeft READ turnLeft WRITE setTurnLeft NOTIFY turnLeftChanged)
    Q_PROPERTY(bool turnRight READ turnRight WRITE setTurnRight NOTIFY turnRightChanged)
    Q_PROPERTY(bool headLight READ headLight WRITE setHeadLight NOTIFY headLightChanged)

public:
    explicit Controller(QObject *parent = nullptr);

    double angle() const;
    Q_INVOKABLE void updateFromSlider(double value);  // Hàm nhận giá trị từ slider
    void setAngle(double angle);

    bool turnLeft() const;
    bool turnRight() const;
    bool headLight() const;

    Q_INVOKABLE void toggleTurnLeft();
    Q_INVOKABLE void toggleTurnRight();
    Q_INVOKABLE void toggleHeadLight();

public slots:
    void setTurnLeft(bool value);
    void setTurnRight(bool value);
    void setHeadLight(bool value);

signals:
    void angleChanged();

    void turnLeftChanged();
    void turnRightChanged();
    void headLightChanged();
private:
    double m_angle = -30;  // góc mặc định
    bool m_turnLeft = false;
    bool m_turnRight = false;
    bool m_headLight = false;
};

#endif // CONTROLLER_H
