#include "nn/nex/nex_StreamTable.h"
#include "nn/nex/nex_ConnectionOrientedStream.h"

#include <wchar.h>

namespace nn {
namespace nex {
// 0x0035BA80 | mk7dlp:bytes-fuzzy [tier A]
nn::nex::ConnectionOrientedStream* nn::nex::StreamTable::FindStream(wchar_t* pType)
{
    for (qList<ConnectionOrientedStream*>::iterator it = m_Streams.begin(); it != m_Streams.end(); ++it) {
        if (wcscmp((*it)->GetURLType(), pType) == 0) {
            return *it;
        }
    }
    return NULL;
}

// 0x0035BAE0 | mk7dlp:bytes [tier A]
nn::nex::StreamTable::StreamTable()
{
    // nothing to do
}

// 0x0035BB98 slot 0x00 | fefates:bytes
// 0x0035BB68 (deleting dtor)
nn::nex::StreamTable::~StreamTable()
{
    // (an unused iterator like this gives the original registers; the list is destroyed by the
    // compiler)
    m_Streams.rbegin();
}

} // namespace nex
} // namespace nn
