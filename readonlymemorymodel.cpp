#include "readonlymemorymodel.h"

ReadOnlyMemoryModel::ReadOnlyMemoryModel(QObject *parent)
    : QAbstractItemModel{parent}, m_breakPoints(N_INSTRUCTIONS)
{}

void ReadOnlyMemoryModel::addDevice(std::shared_ptr<Device> device)
{
    std::vector<std::shared_ptr<NamedValue>> microcodeInputs = device->microcodeInputs();

    int d = 0;
    for (std::shared_ptr<NamedValue> input : microcodeInputs) {
        m_command.addField(input);
        if (input->type() == NamedValue::Type::Command) {
            std::shared_ptr<Command> cmd = std::dynamic_pointer_cast<Command, NamedValue>(input);
            for (int i = 0; i < cmd->fieldCount(); i++) {
                std::pair<int, int> x(d, i);
                m_microcodeFields.append(x);
            }
        }
        else {
            std::pair<int, int> x(d, 0);
            m_microcodeFields.append(x);
        }
        d++;
    }
}

QModelIndex ReadOnlyMemoryModel::index(int row, int column, const QModelIndex &parent) const
{
    return createIndex(row, column, nullptr);
}

QModelIndex ReadOnlyMemoryModel::parent(const QModelIndex &child) const
{
    return QModelIndex();
}

int ReadOnlyMemoryModel::rowCount(const QModelIndex &parent) const
{
    return N_INSTRUCTIONS;
}

int ReadOnlyMemoryModel::columnCount(const QModelIndex &parent) const
{
    return 3 + m_microcodeFields.size();
}

QVariant ReadOnlyMemoryModel::data(const QModelIndex &index, int role) const
{
    if (role != Qt::DisplayRole && role != Qt::EditRole)
        return QVariant();

    if (index.row() >= N_INSTRUCTIONS)
        return QVariant();

    switch (index.column()) {
    case 0: return QVariant();
    case 1: return QString("%1").arg(index.row(), 3);
    }

    if (index.column() == columnCount(QModelIndex())-1)
        return QString("<comment>");

    int pos = index.column() - 2;
    std::uint64_t oldValue = m_command.value();
    m_command.setValue(m_microcode[index.row()]);

    QVariant result;
    std::weak_ptr<NamedValue> field = m_command.field(m_microcodeFields[pos].first);
    std::shared_ptr<NamedValue> spField = field.lock();
    if (spField->type() == NamedValue::Type::Command) {
        std::shared_ptr<Command> cmd = std::dynamic_pointer_cast<Command, NamedValue>(input);
        if (cmd->fieldType(m_microcodeFields[pos].second) == Command::FieldType::Mnemonic)
            result = QString::fromStdString(cmd->fieldRepresentation(m_microcodeFields[pos].second));
        else
            result = cmd->fieldValue(m_microcodeFields[pos].second);
    }
    else {
        return spField->value();
    }

    m_command.setValue(oldValue);
    return result;
}
