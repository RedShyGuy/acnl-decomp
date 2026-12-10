#include "Npc/dNpcNetPacketMgr_SingletonDisposer_.h"

// 0x0029D204 slot 0x00
// 0x0029D1C0 (deleting dtor)
NpcNetPacketMgr::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pSingletonDisposer) {
        s_pSingletonDisposer = NULL;
        s_pInstance = NULL;
    }
}
