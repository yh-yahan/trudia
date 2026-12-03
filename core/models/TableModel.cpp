#include "TableModel.h"

TableModel::TableModel(TableRepository &repo, QObject *parent)
    : QAbstractListModel(parent),
    m_repo(repo)
{
}

int TableModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    return m_data.size();
}

QVariant TableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_data.size())
        return QVariant();

    const Table &table = m_data.at(index.row());

    switch (role) {
    case IdRole:
        return table.id;
    case NameRole:
        return table.table_name;
    case CapacityRole:
        return table.capacity;
    case StatusRole:
        return toString(table.status);
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> TableModel::roleNames() const
{
    return {
        { IdRole, "id" },
        { NameRole, "name" },
        { CapacityRole, "capacity" },
        { StatusRole, "status" }
    };
}

int TableModel::totalSeats() const
{
    int total = 0;

    for (const Table &table : m_data) total += table.capacity;

    return total;
}

int TableModel::count() const
{
    return m_data.size();
}

void TableModel::reload()
{
    beginResetModel();

    m_data.clear();

    const auto tables = m_repo.getAllTables();
    m_data.reserve(static_cast<int>(tables.size()));

    for (const auto &table : tables) {
        m_data.append(table);
    }

    endResetModel();
    
    emit totalSeatsChanged();
    emit countChanged();
}

void TableModel::clear()
{
    beginResetModel();
    m_data.clear();
    endResetModel();

    emit totalSeatsChanged();
    emit countChanged();
}
