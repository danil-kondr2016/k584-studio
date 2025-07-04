/*
 * Copyright (c) 2025 Danila A. Kondratenko
 *
 * This file is part of K584 Studio.
 *
 * K584 Studio is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * K584 Studio is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with K584 Studio. If not, see <https://www.gnu.org/licenses/>.
 */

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
