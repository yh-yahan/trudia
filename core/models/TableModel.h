#ifndef TABLEMODEL_H
#define TABLEMODEL_H

#include <QAbstractListModel>
#include <QVector>
#include "../domain/Table.h"
#include "../data/TableRepository.h"

class TableModel : public QAbstractListModel
{
    Q_OBJECT

    Q_PROPERTY(int totalSeats READ totalSeats NOTIFY totalSeatsChanged)
    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        CapacityRole,
        StatusRole
    };

    explicit TableModel(TableRepository &repo, QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    int totalSeats() const;
    int count() const;

    void reload();
    void clear();

signals:
    void totalSeatsChanged();
    void countChanged();

private:
    TableRepository &m_repo;
    QVector<Table> m_data;
};

#endif // TABLEMODEL_H
