#include "Npc/dNpcCalcMtxRequestFunction.h"
#include "Ac/dAcNpc.h"

// 0x0033F9EC slot 0x00 (name is ours)
void NpcCalcMtxRequestFunction::Invoke(AcNpc* npc)
{
    if (npc != NULL) {
        npc->m_Flags.m_Bits[0].m_Value |= 0x80;
    }
}
