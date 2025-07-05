#ifndef K584DATAADAPTER_H
#define K584DATAADAPTER_H

#include "readonlymemory.h"
#include "fullmicrocodeworddecoder.h"

#include <QCborArray>
#include <QCborMap>
#include <QCborValue>
#include <QCborStreamReader>
#include <QCborStreamWriter>

#include <map>

class K584DataAdapter
{
private:
    using ObjID = ObjectID::ObjectID;
    struct PackingDescriptor {
        CodeWord mask;
        int shift;
    };

    ReadOnlyMemory *m_ROM;
    FullMicrocodeWordDecoder *m_Decoder;
    quint64 m_version;
    std::map<ObjID, PackingDescriptor> m_packingDescriptors;

    void loadHeader(QCborStreamReader &reader);
    void loadPackingDescriptors(QCborStreamReader &reader);
    void loadCodeSection(QCborStreamReader &reader);

    void loadMicrocode(QCborStreamReader &reader);
    void loadComments(QCborStreamReader &reader);
    void loadBreakpoints(QCborStreamReader &reader);

    void saveHeader(QCborStreamWriter &writer);
    void savePackingDescriptors(QCborStreamWriter &writer);
    void saveCodeSection(QCborStreamWriter &writer);

public:
    K584DataAdapter(ReadOnlyMemory *rom, FullMicrocodeWordDecoder *decoder);

    void loadData(QCborStreamReader &reader);
    void saveData(QCborStreamWriter &writer);
};

#endif // K584DATAADAPTER_H
