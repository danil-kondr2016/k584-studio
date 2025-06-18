#include "fullmicrocodeworddecoder.h"

#include <QCborMap>
#include <QCborArray>

QCborValue FullMicrocodeWordDecoder::serialize() const
{
    QCborMap result;

    for (std::uint64_t id: m_commandDecoderIds) {
        QCborMap parameters;
        parameters.insert(0, QCborValue(qint64(m_packingDescriptors.at(id).mask)));
        parameters.insert(1, QCborValue(qint64(m_packingDescriptors.at(id).shift)));

        result.insert(QCborValue(qint64(id)), parameters);
    }

    return result;
}
