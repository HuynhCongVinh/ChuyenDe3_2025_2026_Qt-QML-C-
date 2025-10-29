#include "DeviceModel.h"
#include <QDebug>

DeviceModel::DeviceModel(QObject *parent)
    : QAbstractListModel(parent)
{

}

int DeviceModel::rowCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    return m_devices.count();
}

QVariant DeviceModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() >= m_devices.size())
        return QVariant();

    const Device &device = m_devices.at(index.row());
    switch (role) {
    case MacRole: return device.mac;
    case NameRole: return device.name;
    default: return QVariant();
    }
}

QHash<int, QByteArray> DeviceModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[MacRole] = "mac";
    roles[NameRole] = "name";
    return roles;
}

void DeviceModel::addDevice(const QString &mac, const QString &name) {
    if (mac.trimmed().isEmpty() || name.trimmed().isEmpty()) {
        qWarning() << "⚠️ MAC or Name is empty!";
        return;
    }

    beginInsertRows(QModelIndex(), m_devices.size(), m_devices.size());
    m_devices.append({ mac, name });
    endInsertRows();

    qDebug() << "✅ Added device:" << mac << name;
}
