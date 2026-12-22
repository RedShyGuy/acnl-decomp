// A reference to a villager (SvNpcRef, Sv/dSvNpcRef.h; names are ours).

#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvNpcMove.h"
#include <string.h>

// (a villager reference is set: a valid villager id and personality and a valid town)
// 0x00302050
bool SvNpcRef::Func302050() const
{
    return villagerId < 0x18F && villagerPersonality < 8 && townData2.IsValid();
}

// 0x003081A8 (name is ours)
void SvNpcRef::SetNpcRef(const u16* villagerId, const u8* personality, const SvTownId* town)
{
    townData1.AssignTownId(town);
    townData2.AssignTownId(town);
    this->villagerId = *villagerId;
    villagerPersonality = *personality;
}

// 0x0030836C (name is ours)
void SvNpcRef::Func30836C()
{
    ClearTownId(&townData1);
    ClearTownId(&townData2);
    villagerId = 0xFFFF;
    villagerPersonality = 8;
}

// 0x0030E3B4 (name is ours)
u32 SvNpcRef::GetNpcGender() const
{
    u8 personality = villagerPersonality;
    if (personality >= 8 || personality <= 3) {
        return 0;
    }
    return personality <= 7 ? 1 : 2;
}

namespace {
// (IsSameTownId 0x002FF684, which ARMCC inlines here)
inline bool IsSameTownIdInline(const SvTownId* town, const SvTownId* other)
{
    return town->tid == other->tid && town->region == other->region &&
           std::memcmp(town->dataTownName, other->dataTownName, sizeof(town->dataTownName)) == 0;
}
} // namespace

// 0x00318B64 (the same villager id and the same two towns)
bool Func318B64(const SvNpcRef* a, const SvNpcRef* b)
{
    return a->villagerId == b->villagerId && IsSameTownIdInline(&a->townData1, &b->townData1) &&
           IsSameTownIdInline(&a->townData2, &b->townData2);
}

// (a person of a letter is copied)
// 0x006148BC
void Func6148BC(SvNpcRef* dst, const SvNpcRef* src)
{
    std::memcpy(dst, src, 48);
}
