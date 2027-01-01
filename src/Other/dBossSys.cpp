#include "Other/dBossSys.h"
#include "sead/seadIDisposer.h"
#include "sead/seadThread.h"
#include "Other/dBossSys_SingletonDisposer_.h"

#include <stddef.h>

// 0x0094FD5C
BossSys* BossSys::s_pInstance = NULL;
// 0x0094FD60
BossSys::SingletonDisposer_* BossSys::s_pDisposer = NULL;

inline BossSys::~BossSys()
{
    if (m_pThread != NULL) {
        m_pThread->quitAndWaitDoneSingleThread(false);
        delete m_pThread;
        m_pThread = NULL;
    }
}

// ctor address unknown
BossSys::SingletonDisposer_::SingletonDisposer_()
{
}

// 0x00606D08 slot 0x00 | slot vf_0x00 of sead::IDisposer
// 0x00606C7C (deleting dtor)
BossSys::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pDisposer) {
        s_pDisposer = NULL;
        s_pInstance->~BossSys();
        s_pInstance = NULL;
    }
}
