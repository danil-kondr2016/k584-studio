#include "fullmicrocodeworddecoder.h"

#include <QCborMap>
#include <QCborArray>

QCborValue FullMicrocodeWordDecoder::serialize() const
{
    QCborMap result;

    for (ObjectID::ObjectID id: m_commandDecoderIds) {
        QCborArray parameters;
        parameters.append(QCborValue(qint64(m_packingDescriptors.at(id).mask)));
        parameters.append(QCborValue(qint64(m_packingDescriptors.at(id).shift)));

        result.insert(QCborValue(qint64(id)), parameters);
    }

    return result;
}
