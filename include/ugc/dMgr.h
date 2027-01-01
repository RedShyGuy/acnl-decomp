#pragma once

#include "decomp.h"
#include "nn/ngc/CTR/ngc_ProfanityFilter.h"
#include "script/dWordFix.h"

namespace ugc {
// the members of Mgr. They are a base of their own: only so the code of the destructor in the SingletonDisposer_ is that
// of the original (name is ours)
struct MgrMembers
{
    u8 _unk000[0x24];
    nn::ngc::CTR::ProfanityFilter m_ProfanityFilter; // 0x024
    u8 _unk058[8];
    script::WordFix<256> m_Word;                     // 0x060
};

class Mgr : public MgrMembers
{
public:
    class SingletonDisposer_;

    // what the ProfanityFilter destructor of the game calls (nn::ngc::CTR::ProfanityFilter::Finalize; not in the
    // headers of nn; name is ours)
    static void FinalizeProfanityFilter(nn::ngc::CTR::ProfanityFilter* filter); // 0x001310C0

    // (the SingletonDisposer_ clears them; names are ours)
    static Mgr* s_pInstance;                    // 0x0095D748
    static SingletonDisposer_* s_pDisposer;     // 0x0095D74C
};
} // namespace ugc
