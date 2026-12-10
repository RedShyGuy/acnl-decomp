#include "Other/dListId.h"

// 0x005C0218 (name is ours)
bool ListId::Add(ListNodeId* node)
{
    PushBack(node);
    return true;
}

// 0x005C0228 (name is ours)
ListNodeId* ListId::Find(u32 id) const
{
    if (id == 0) {
        return NULL;
    }
    for (ListNodeId* node = static_cast<ListNodeId*>(GetFirst()); node != NULL;
         node = static_cast<ListNodeId*>(node->m_pNext)) {
        if (node->m_Id == id) {
            return node;
        }
    }
    return NULL;
}

// 0x005C025C slot 0x00 | slot vf_0x00 of ssys::st::List
// 0x005C0258 (deleting dtor)
ListId::~ListId()
{
    // empty (in the original too)
}
