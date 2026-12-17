#include "collision/dWorld_Body.h"
#include "collision/dWorld.h"
#include "bsobjchkmgr/dActorBody.h"

namespace bsobjchkmgr {
// 0x001E5E88 (name is ours)
bsobjchkmgr::ActorBody::ActorBody() : m_Unknown10(0)
{
}

// 0x006F89D8 slot 0x00
// 0x001E5EA8 (deleting dtor)
bsobjchkmgr::ActorBody::~ActorBody()
{
    // (only the bases are destroyed; the original falls with a nop into ~Body)
}

} // namespace bsobjchkmgr
