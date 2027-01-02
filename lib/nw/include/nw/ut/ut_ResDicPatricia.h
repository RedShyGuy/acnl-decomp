#pragma once

#include <string.h>

#include "decomp.h"
#include "nw/ut/ut_Offset.h"

namespace nw {
namespace ut {
// A dictionary of a resource file: a Patricia tree over the names. The object is a pointer to
// the dictionary data. Member and struct names are ours.
class ResDicPatricia
{
public:
    // a node of the tree; node 0 is the root, its left child the first real node
    struct Node
    {
        u32 ref;         // 0x0 the bit that decides (byte index << 3 | bit index)
        u16 idxLeft;     // 0x4
        u16 idxRight;    // 0x6
        Offset name;     // 0x8 char
        Offset data;     // 0xC
    };
    // the dictionary data
    struct Data
    {
        u32 signature;   // 0x0
        u32 size;        // 0x4
        s32 numData;     // 0x8
        Node nodes[1];   // 0xC (numData + 1 nodes)
    };

    // (inline; name is ours) a dictionary on its data
    ResDicPatricia(const Data* data) : m_pData(data) {} // 0x0048B8F8

    // the node of the name (NULL: not found)
    const Node* Get(const char* key, u32 length) const; // 0x007376D4 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
    // the data of the name (NULL: no dictionary, no name or not found; name is ours)
    void* GetData(const char* key) const // 0x0073777C (name is ours)
    {
        if (m_pData != NULL && key != NULL) {
            const Node* pNode = Get(key, std::strlen(key));
            if (pNode != NULL) {
                return const_cast<void*>(pNode->data.ToPtr());
            }
        }
        return NULL;
    }
    // the position of the name in the order of the data (-1: no dictionary, no name or not found;
    // inline, name is ours)
    int GetIndex(const char* key) const
    {
        if (m_pData != NULL && key != NULL) {
            const Node* pNode = Get(key, std::strlen(key));
            if (pNode != NULL) {
                return pNode - &m_pData->nodes[1];
            }
        }
        return -1;
    }
    // the data at a position (NULL: no dictionary; inline, name is ours)
    void* GetDataByIndex(int index) const
    {
        const Data* pData = m_pData;
        return pData == NULL ? NULL : const_cast<Data*>(pData)->nodes[index + 1].data.ToPtr();
    }

    const Data* m_pData; // 0x0
};
ASSERT_SIZE(ResDicPatricia, 0x4);

// The offset of a dictionary with the access to its data (name is ours).
class DicOffset : public Offset
{
public:
    // (inline)
    ResDicPatricia GetDic() const { return ResDicPatricia(To<ResDicPatricia::Data>()); }
    // the data at a position (the order of the dictionary)
    void* GetData(int index) const { return ResDicPatricia(To<ResDicPatricia::Data>()).GetDataByIndex(index); }
    // the data of the name (NULL: none)
    void* GetData(const char* name) const { return GetDic().GetData(name); }
    // the position of the name (-1: none)
    int GetIndex(const char* name) const { return GetDic().GetIndex(name); }
};
ASSERT_SIZE(DicOffset, 0x4);
} // namespace ut
} // namespace nw
