#pragma once

#include "decomp.h"
#include "ssys/st/dListNode.h"

// a list node with an id (ListId; names are ours)
// RTTI 10ListNodeId @ 0x008CB108
class ListNodeId : public ::ssys::st::ListNode
{
public:
    ListNodeId() : m_Id(0) {}

    u32 m_Id; // 0x0C (name is ours)
};
