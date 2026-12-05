#include "Ac/dAcNpcHandle.h"
#include "Ac/dAcNpc.h"

// 0x00826C04 (name is ours)
AcNpcHandle::~AcNpcHandle()
{
    Clear();
}

// 0x00826BA4 (name is ours)
void AcNpcHandle::Clear()
{
    if (m_pNpc != NULL) {
        m_pNpc->RemoveHandle(this);
        m_pNpc = NULL;
    }
}

// 0x00826BCC (name is ours)
void AcNpcHandle::Set(AcNpc* npc)
{
    if (m_pNpc != NULL) {
        m_pNpc->RemoveHandle(this);
    }
    if (npc != NULL) {
        npc->AddHandle(this);
    }
}
