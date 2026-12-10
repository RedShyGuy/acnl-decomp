#pragma once

#include "decomp.h"
#include "Other/dListNodeId.h"
#include "ssys/st/dList.h"

// a list of nodes that are found by their id (DemoActor::s_List; names are ours)
// RTTI 6ListId @ 0x008CD2FC
// vtable 0x008F8C94 (vptr 0x008F8C9C), offset_to_top 0, 2 entries
class ListId : public ::ssys::st::List
{
public:
    ListId() {}
    virtual ~ListId(); // 0x005C025C slot 0x00 | slot vf_0x00 of ssys::st::List
    // 0x005C0258 slot 0x04 | slot vf_0x04 of ssys::st::List (deleting dtor)

    // the node goes to the end (always true)
    bool Add(ListNodeId* node); // 0x005C0218
    // the node with the id (0 and none: NULL)
    ListNodeId* Find(u32 id) const; // 0x005C0228
};
