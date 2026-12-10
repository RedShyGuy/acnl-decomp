#include "Npc/dNpcPermitBitMgr_SingletonDisposer_.h"

// 0x0029D6D8 slot 0x00
// 0x0029D694 (deleting dtor)
NpcPermitBitMgr::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pSingletonDisposer) {
        s_pSingletonDisposer = NULL;
        s_pInstance = NULL;
    }
}
