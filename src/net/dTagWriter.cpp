#include "net/dTagWriter.h"

namespace net {
// 0x0050CFA8 (name is ours)
void net::TagWriter::AddIf(bool (*filter)(const wchar_t* text))
{
    if (m_pSourceTags != NULL) {
        const nn::nex::String* it = m_pSourceTags->begin();
        const nn::nex::String* end = m_pSourceTags->end();
        if (it != end) {
            do {
                if (filter(it->m_pString)) {
                    AddTag(m_pTags, it->m_pString);
                }
                it++;
            } while (it != end);
        }
    }
}

// 0x0050E574
void net::TagWriter::Add(const char* tag)
{
    AddTag(m_pTags, tag);
}

// 0x0050E5AC
void net::TagWriter::Add(const char* prefix, const wchar_t* text)
{
    AddTag(m_pTags, prefix, text);
}
} // namespace net
