#pragma once

#include "decomp.h"
#include "Ac/dAcNpc.h"

// (a part of AcNpcNml, until that class is written)
struct AcNpcNmlView : public AcNpc
{
    u32 _B0C[(0x1030 - 0xB0C) / 4];
    u32 m_Unknown1030; // 0x1030 (BsNpcMgr::FindNpcByName)
};
