#include "applet/dErrEulaMgr.h"

#include "applet/dErrEulaMgr_SingletonDisposer_.h"

namespace applet {
} // namespace applet

namespace applet {
// 0x0094F3D8
ErrEulaMgr* ErrEulaMgr::s_pInstance;
// 0x0094F3DC
ErrEulaMgr::SingletonDisposer_* ErrEulaMgr::s_pSingletonDisposer;

// 0x005CF004 slot 0x00 | slot vf_0x00 of sead::IDisposer
// 0x005CEFC0 (deleting dtor)
ErrEulaMgr::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == ErrEulaMgr::s_pSingletonDisposer) {
        ErrEulaMgr::s_pSingletonDisposer = NULL;
        ErrEulaMgr::s_pInstance = NULL;
    }
}

// 0x005CEE38 (name is ours)
bool ErrEulaMgr::IsUnknownFADSet()
{
    return s_pInstance->m_UnknownFAD;
}

// 0x005CF1AC (name is ours)
bool ErrEulaMgr::IsInputBlocked()
{
    if (s_pInstance->m_Unknown0x10 != 0) {
        return false;
    }
    return s_pInstance->m_UnknownFAC != 0;
}
} // namespace applet
