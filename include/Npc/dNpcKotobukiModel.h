#pragma once

#include "decomp.h"
#include "Npc/dNpcTopsChangeModel.h"

// The model of Tortimer (Kotobuki): the right arm always holds his stick (class name after the RTTI).
// RTTI 16NpcKotobukiModel @ 0x008CC35C
// vtable 0x008F2AE0 (vptr 0x008F2AE8), offset_to_top 0, 20 entries
class NpcKotobukiModel : public ::NpcTopsChangeModel
{
public:
    // the animation slot of the right arm
    static const u32 ANIM_SLOT_STICK = 2;

    // a new animation starts TTL_STICK_1 again on the right arm
    bool PlayAnim(u16 id, u32 playMode, u32 flags, f32 frame, f32 speed, f32 duration, bool* changed, u8 morphType); // 0x002BB4CC slot 0x00
    // 0x002BB57C (deleting dtor)
    virtual ~NpcKotobukiModel() // 0x002BB58C slot 0x1C
    {
        // (only the base is destroyed)
    }
};
ASSERT_SIZE(NpcKotobukiModel, 0x4D4);
