#include "computercodemodel.h"

#include <QSize>
#include <QMimeData>
#include <memory>

ComputerCodeModel::ComputerCodeModel(ReadOnlyMemory *rom, FullMicrocodeWordDecoder *decoder, QObject *parent)
    : QAbstractItemModel{parent}
    , m_ROM(rom)
    , m_Decoder(decoder)
{
    for (int i = 0; i < m_Decoder->fieldCount(); i++) {
        std::shared_ptr<CommandDecoder> field = m_Decoder->field(i).lock();
        m_deviceFields[field->deviceId()] = i;
        for (int j = 0; j < field->fieldCount(); j++) {
            m_microcodeFields.append(MicrocodeField{i, j});
        }
    }

    quint64 defaultValue = m_Decoder->defaultValue();
    for (int i = 0; i < N_INSTRUCTIONS; i++) {
        m_ROM->setMicrocodeWord(i, defaultValue);
        m_ROM->setComment(i, QString());
        m_ROM->setBreakpoint(i, false);
    }
}

void ComputerCodeModel::resetCode()
{
    quint64 defaultValue = m_Decoder->defaultValue();
    for (int i = 0; i < N_INSTRUCTIONS; i++) {
        m_ROM->setMicrocodeWord(i, defaultValue);
        m_ROM->setComment(i, QString());
        m_ROM->setBreakpoint(i, false);
    }

    emit dataChanged(index(0, 0, QModelIndex()), index(N_INSTRUCTIONS - 1, columnCount(QModelIndex())-1, QModelIndex()));
}

QModelIndex ComputerCodeModel::index(int row, int column, const QModelIndex &parent) const
{
    return createIndex(row, column, nullptr);
}

QModelIndex ComputerCodeModel::parent(const QModelIndex &child) const
{
    return QModelIndex();
}

int ComputerCodeModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    return N_INSTRUCTIONS;
}

int ComputerCodeModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    return 3 + m_microcodeFields.size();
}

QVariant ComputerCodeModel::data(const QModelIndex &index, int role) const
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
            return m_ROM->comment(index.row());
    }
    else {
        switch (index.column()) {
        case 0:
        case 1: return QVariant();
        }

        if (index.column() == columnCount(QModelIndex())-1)
            return QVariant();
    }

    quint64 codeWord = m_ROM->microcodeWord(index.row());
    std::vector<std::uint64_t> codeValues = m_Decoder->decodeValues(codeWord);
    int pos = index.column() - 2;

    int device = m_microcodeFields[pos].field;
    int subDevice = m_microcodeFields[pos].subField;

    std::shared_ptr<CommandDecoder> dec = m_Decoder->field(device).lock();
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

QVariant ComputerCodeModel::headerData(int section, Qt::Orientation orientation, int role) const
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

        std::shared_ptr<CommandDecoder> dec = m_Decoder->field(device).lock();
        return QString::fromStdString(dec->fieldName(subDevice));
    }

    return QVariant();
}

Qt::ItemFlags ComputerCodeModel::flags(const QModelIndex &index) const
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

    std::shared_ptr<CommandDecoder> dec = m_Decoder->field(device).lock();
    if (dec->fieldType(subDevice) == CommandDecoder::FieldType::Boolean)
        flags |= Qt::ItemIsUserCheckable;
    else if (dec->fieldType(subDevice) == CommandDecoder::FieldType::Numeric)
        flags |= Qt::ItemIsEditable;

    flags |= Qt::ItemIsDropEnabled;

    return flags;
}

bool ComputerCodeModel::setData(const QModelIndex &index, const QVariant &value, int role)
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

    quint64 codeWord = m_ROM->microcodeWord(index.row());
    std::vector<std::uint64_t> codeValues = m_Decoder->decodeValues(codeWord);
    std::shared_ptr<CommandDecoder> dec = m_Decoder->field(device).lock();
    std::vector<std::uint64_t> fieldValues = dec->fieldValues(codeValues[device]);

    if (role == Qt::CheckStateRole && dec->fieldType(subDevice) == CommandDecoder::FieldType::Boolean) {
        fieldValues[subDevice] = (value == Qt::Checked) ? 1 : 0;
    }
    else {
        fieldValues[subDevice] = value.toULongLong();
    }

    codeValues[device] = dec->value(fieldValues);
    codeWord = m_Decoder->value(codeValues);
    m_ROM->setMicrocodeWord(index.row(), codeWord);

    emit dataChanged(index, index);
    return true;
}

bool ComputerCodeModel::canDropMimeData(const QMimeData *data, Qt::DropAction action, int row, int column, const QModelIndex &parent) const
{
    if (action == Qt::IgnoreAction)
        return false;

    if (!data)
        return false;

    if (data->hasFormat("application/x-k584-command"))
        return true;

    return false;
}

bool ComputerCodeModel::dropMimeData(const QMimeData *data, Qt::DropAction action, int row, int column, const QModelIndex &parent)
{
    if (action != Qt::CopyAction)
        return false;

    int address = (row == -1) ? parent.row() : row;

    QByteArray cmd = data->data("application/x-k584-command");
    QDataStream cmdStream(cmd);

    quint64 device;
    quint64 opcode;

    cmdStream >> device;
    cmdStream >> opcode;

    if (!device)
        return false;

    int field = m_deviceFields[device];
    quint64 codeWord = m_ROM->microcodeWord(address);
    std::shared_ptr<CommandDecoder> dec = m_Decoder->field(field).lock();
    std::vector<std::uint64_t> codeValues = m_Decoder->decodeValues(codeWord);

    std::vector<std::uint64_t> fieldValues = dec->fieldValues(codeValues[field]);
    fieldValues[dec->mainField()] = opcode;
    codeValues[field] = dec->value(fieldValues);
    codeWord = m_Decoder->value(codeValues);
    m_ROM->setMicrocodeWord(address, codeWord);

    emit dataChanged(parent, parent);
    return true;
}
