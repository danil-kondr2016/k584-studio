#include "readonlymemorymodel.h"

#include <QSize>
#include <QMimeData>
#include <memory>

ReadOnlyMemoryModel::ReadOnlyMemoryModel(QObject *parent)
    : QAbstractItemModel{parent}, m_breakPoints(N_INSTRUCTIONS)
    , m_comments(N_INSTRUCTIONS, QString())
{

}

void ReadOnlyMemoryModel::addDevice(std::shared_ptr<Device> device)
{
    std::vector<std::shared_ptr<CommandDecoder>> microcodeDecoder = device->microcodeDecoders();
    std::shared_ptr<CommandDecoder> cmdField = device->command();

    int fieldId = m_command.fieldCount();
    m_deviceFields.push_back(fieldId);
    for (std::shared_ptr<CommandDecoder> decoder : microcodeDecoder) {
        m_command.addField(decoder);
        for (int i = 0; i < decoder->fieldCount(); i++) {
            m_microcodeFields.append(MicrocodeField{fieldId, i});
        }
        fieldId++;
    }

    resetCode();
}

void ReadOnlyMemoryModel::resetCode()
{
    if (m_command.fieldCount() < 1) {
        for (int i = 0; i < N_INSTRUCTIONS; i++)
            m_microcode[i] = 0;
    }
    else {
        std::vector<std::uint64_t> defaultValues;
        for (int i = 0; i < m_command.fieldCount(); i++) {
            std::shared_ptr<CommandDecoder> dec = m_command.field(i).lock();
            defaultValues.push_back(dec->defaultValue());
        }

        for (int i = 0; i < N_INSTRUCTIONS; i++)
            m_microcode[i] = m_command.value(defaultValues);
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
    if (index.row() >= N_INSTRUCTIONS)
        return QVariant();

    if (role == Qt::TextAlignmentRole) {
        QVariant result;

        switch (index.column()) {
        case 0:
        case 1:
            return int(Qt::AlignCenter);
        }

        return int(Qt::AlignLeft | Qt::AlignVCenter);
    }

    if (role != Qt::DisplayRole && role != Qt::EditRole && role != Qt::CheckStateRole)
        return QVariant();

    if (role != Qt::CheckStateRole) {
        switch (index.column()) {
        case 0: return QVariant();
        case 1: return QString("%1").arg(index.row(), 3, 10, '0');
        }

        if (index.column() == columnCount(QModelIndex())-1)
            return m_comments[index.row()];
    }
    else {
        switch (index.column()) {
        case 0:
        case 1: return QVariant();
        }

        if (index.column() == columnCount(QModelIndex())-1)
            return QVariant();
    }

    std::vector<std::uint64_t> codeValues = m_command.decodeValues(m_microcode[index.row()]);
    int pos = index.column() - 2;

    int device = m_microcodeFields[pos].field;
    int subDevice = m_microcodeFields[pos].subField;

    std::shared_ptr<CommandDecoder> dec = m_command.field(device).lock();
    std::vector<std::uint64_t> fieldValues = dec->fieldValues(codeValues[device]);
    if (role == Qt::CheckStateRole) {
        if (dec->fieldType(subDevice) == CommandDecoder::FieldType::Boolean)
            return fieldValues[subDevice] ? Qt::Checked : Qt::Unchecked;
        else
            return QVariant();
    }

    if (dec->fieldType(subDevice) != CommandDecoder::FieldType::Boolean)
        return QString::fromStdString(dec->fieldRepresentation(subDevice, fieldValues[subDevice]));
    else
        return QVariant();
}

QVariant ReadOnlyMemoryModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole && role != Qt::EditRole)
        return QVariant();

    if (orientation != Qt::Orientation::Horizontal)
        return QVariant();

    switch (section) {
    case 0: return QVariant();
    case 1: return QString("Адрес");
    }

    if (section == columnCount(QModelIndex())-1)
        return QString("Комментарий");

    if (m_microcodeFields.size() > 0) {
        int pos = section - 2;
        if (pos >= m_microcodeFields.size())
            return QVariant();

        int device = m_microcodeFields[pos].field;
        int subDevice = m_microcodeFields[pos].subField;

        std::shared_ptr<CommandDecoder> dec = m_command.field(device).lock();
        return QString::fromStdString(dec->fieldName(subDevice));
    }

    return QVariant();
}

Qt::ItemFlags ReadOnlyMemoryModel::flags(const QModelIndex &index) const
{
    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    if (index.column() == columnCount(QModelIndex())-1)
        flags |= Qt::ItemIsEditable;

    int pos = index.column() - 2;
    if (pos < 0)
        return flags;
    if (pos == m_microcodeFields.size())
        return flags;

    int device = m_microcodeFields[pos].field;
    int subDevice = m_microcodeFields[pos].subField;

    std::shared_ptr<CommandDecoder> dec = m_command.field(device).lock();
    if (dec->fieldType(subDevice) == CommandDecoder::FieldType::Boolean)
        flags |= Qt::ItemIsUserCheckable;
    else if (dec->fieldType(subDevice) == CommandDecoder::FieldType::Numeric)
        flags |= Qt::ItemIsEditable;

    flags |= Qt::ItemIsDropEnabled;

    return flags;
}

bool ReadOnlyMemoryModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (role != Qt::EditRole && role != Qt::CheckStateRole)
        return false;

    if (index.column() == columnCount(QModelIndex())-1) {
        m_comments[index.row()] = value.toString();
        emit dataChanged(index, index);
        return true;
    }

    int pos = index.column() - 2;
    if (pos < 0)
        return false;

    int device = m_microcodeFields[pos].field;
    int subDevice = m_microcodeFields[pos].subField;

    std::vector<std::uint64_t> codeValues = m_command.decodeValues(m_microcode[index.row()]);
    std::shared_ptr<CommandDecoder> dec = m_command.field(device).lock();
    std::vector<std::uint64_t> fieldValues = dec->fieldValues(codeValues[device]);

    if (role == Qt::CheckStateRole && dec->fieldType(subDevice) == CommandDecoder::FieldType::Boolean) {
        fieldValues[subDevice] = (value == Qt::Checked) ? 1 : 0;
        codeValues[device] = dec->value(fieldValues);
        m_microcode[index.row()] = m_command.value(codeValues);
        emit dataChanged(index, index);
        return true;
    }
    else {
        fieldValues[subDevice] = value.toULongLong();
        codeValues[device] = dec->value(fieldValues);
        m_microcode[index.row()] = m_command.value(codeValues);
        emit dataChanged(index, index);
        return true;
    }

    return false;
}

bool ReadOnlyMemoryModel::canDropMimeData(const QMimeData *data, Qt::DropAction action, int row, int column, const QModelIndex &parent) const
{
    if (action == Qt::IgnoreAction)
        return false;

    if (!data)
        return false;

    if (data->hasFormat("application/x-k584-command"))
        return true;

    return false;
}

bool ReadOnlyMemoryModel::dropMimeData(const QMimeData *data, Qt::DropAction action, int row, int column, const QModelIndex &parent)
{
    if (action != Qt::CopyAction)
        return false;

    int address = (row == -1) ? parent.row() : row;

    QByteArray cmd = data->data("application/x-k584-command");
    QDataStream cmdStream(cmd);

    int device, microcodeColumn;
    quint64 opcode;

    cmdStream >> device;
    cmdStream >> opcode;

    microcodeColumn = -1;
    for (int i = 0; i < m_microcodeFields.size(); i++) {
        if (m_microcodeFields[i].field == device) {
            microcodeColumn = i;
            break;
        }
    }

    if (microcodeColumn == -1)
        return false;

    int field = m_deviceFields[device];
    std::shared_ptr<CommandDecoder> dec = m_command.field(field).lock();
    std::vector<std::uint64_t> codeValues = m_command.decodeValues(m_microcode[address]);

    std::vector<std::uint64_t> fieldValues = dec->fieldValues(codeValues[field]);
    fieldValues[dec->mainField()] = opcode;
    codeValues[field] = dec->value(fieldValues);
    std::uint64_t codeWord = m_command.value(codeValues);

    m_microcode[address] = codeWord;
    emit dataChanged(parent, parent);
    return true;
}
