#include "Other/dBossMgr.h"

#include "Other/dBossMgr_SingletonDisposer_.h"

// 0x0094FD54
BossMgr* BossMgr::s_pInstance;
// 0x0094FD58
BossMgr::SingletonDisposer_* BossMgr::s_pSingletonDisposer;

// 0x006062D8 slot 0x00 | slot vf_0x00 of sead::IDisposer
// 0x00606294 (deleting dtor)
BossMgr::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == BossMgr::s_pSingletonDisposer) {
        BossMgr::s_pSingletonDisposer = NULL;
        BossMgr::s_pInstance = NULL;
    }
}

