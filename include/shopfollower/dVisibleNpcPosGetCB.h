#pragma once

#include "decomp.h"
#include "ssys/ma/dVec3.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgr_NpcForeachFunction.h"

extern const nn::math::VEC3 VEC3_ZERO;

namespace shopfollower {
// collects the positions of the other NPCs (all but m_pSelf and those in the action state 27) for the road search of
// a shop NPC (names other than the class are ours)
// RTTI N12shopfollower18VisibleNpcPosGetCBE @ 0x008CD92C
// vtable 0x008FB1D0 (vptr 0x008FB1D8), offset_to_top 0, 1 entries
class VisibleNpcPosGetCB : public ::BsNpcMgr::NpcForeachFunction
{
public:
    static const s32 MAX_NUM = 10;

    // (inline)
    VisibleNpcPosGetCB(AcNpc* self) : m_pSelf(self), m_Num(0) {}

    void Invoke(AcNpc* npc); // 0x0020E734 slot 0x00

    // (inline) the position i (VEC3_ZERO: none)
    const ssys::ma::Vec3& GetPosition(s32 i) const
    {
        if (static_cast<u32>(i) < static_cast<u32>(m_Num)) {
            return m_Positions[i];
        }
        return VEC3_ZERO;
    }

    AcNpc* m_pSelf;                          // 0x04
    ssys::ma::Vec3 m_Positions[MAX_NUM];     // 0x08
    s32 m_Num;                               // 0x80
};
ASSERT_SIZE(VisibleNpcPosGetCB, 0x84);
} // namespace shopfollower
