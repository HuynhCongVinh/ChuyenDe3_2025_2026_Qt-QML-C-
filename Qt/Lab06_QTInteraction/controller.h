#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>

class Controller : public QObject
{
    Q_OBJECT
    Q_PROPERTY(double angle READ angle WRITE setAngle NOTIFY angleChanged)

public:
    explicit Controller(QObject *parent = nullptr);

    double angle() const;
    Q_INVOKABLE void updateFromSlider(double value);  // Hàm nhận giá trị từ slider
    void setAngle(double angle);

signals:
    void angleChanged();

private:
    double m_angle = -30;  // góc mặc định
};

#endif // CONTROLLER_H
