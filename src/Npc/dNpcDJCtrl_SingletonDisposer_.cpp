#include "sead/seadIDisposer.h"
#include "Npc/dNpcDJCtrl_SingletonDisposer_.h"

// (the original addresses the two pointers from 0x0094EDD0, so 16 bytes of other statics of its unit stand in front of
// them: until those are here, the destructors differ in these offsets only)
// 0x0094EDE0
NpcDJCtrl* NpcDJCtrl::SingletonDisposer_::s_pInstance;
// 0x0094EDE4
NpcDJCtrl::SingletonDisposer_* NpcDJCtrl::SingletonDisposer_::s_pSingletonDisposer;

// ctor candidate(s) 0x006EF048 (unverified)
NpcDJCtrl::SingletonDisposer_::SingletonDisposer_()
{
}

// 0x006EF144 slot 0x00 | slot vf_0x00 of sead::IDisposer
// 0x006EF100 (deleting dtor)
NpcDJCtrl::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pSingletonDisposer) {
        s_pSingletonDisposer = NULL;
        s_pInstance = NULL;
    }
}

