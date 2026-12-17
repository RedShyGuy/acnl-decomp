#pragma once

#include "decomp.h"
#include "collision/dWorld.h"
#include "collision/dWorld_Body.h"

namespace bsobjchkmgr {
// a body of the collision world with one more word (names are ours; an array of 20 of them at 0x0099609C is built by
// the static initializer 0x007986F8, which builds globals of several files)
// RTTI N11bsobjchkmgr9ActorBodyE @ 0x008CD8F4
// vtable 0x008FAE4C (vptr 0x008FAE54), offset_to_top 0, 2 entries
class ActorBody : public ::collision::World::Body
{
public:
    ActorBody(); // 0x001E5E88
    virtual ~ActorBody(); // 0x006F89D8 slot 0x00
    // 0x001E5EA8 (deleting dtor)

    u32 m_Unknown10; // 0x10 (0 after the constructor; meaning unknown)
};
ASSERT_SIZE(ActorBody, 0x14);
} // namespace bsobjchkmgr
