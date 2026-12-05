#pragma once

#include "decomp.h"

class AcNpc;

// A reference to an NPC that the NPC knows: AcNpc keeps its handles in a list (AddHandle/RemoveHandle) and clears them
// when it goes away. The functions are copies in the area of the inline functions (the game camera, menus and
// demos use it). The class, function and member names are ours.
class AcNpcHandle
{
public:
    AcNpcHandle() : m_pNpc(NULL), m_pNext(NULL) {}
    ~AcNpcHandle(); // 0x00826C04

    // the handle no longer points at its NPC
    void Clear(); // 0x00826BA4
    // the handle points at npc (NULL: at nothing; AcNpc::AddHandle sets m_pNpc)
    void Set(AcNpc* npc); // 0x00826BCC

    AcNpc* GetNpc() const { return m_pNpc; }

    AcNpc* m_pNpc;          // 0x0
    AcNpcHandle* m_pNext;   // 0x4 the next handle of the NPC
};
ASSERT_SIZE(AcNpcHandle, 0x8);
