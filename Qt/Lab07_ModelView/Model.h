#ifndef MODEL_H
#define MODEL_H

#include <QAbstractListModel>
#include <QStringList>

struct Device {
    QString mac;
    QString name;
};

class Model : public QAbstractListModel {
    Q_OBJECT
public:
    enum Roles {
        MacRole = Qt::UserRole + 1,
        NameRole
    };

    explicit Model(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void addDevice(const QString &mac, const QString &name);

private:
    QList<Device> m_devices;
};

#endif // MODEL_H
