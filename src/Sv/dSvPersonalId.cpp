#include "Sv/dSvPersonalId.h"

#include <cstring>

#include "netgame/dGameFunctions.h"
#include "nn/cfg/CTR/CTR_Api.h"
#include "script/dWordCPtr.h"
#include "script/dWordPtrSv.h"

// 0x0076D6F0 (name is ours)
DECOMP_NOINLINE bool SvTownId::IsValid() const
{
    return tid != 0;
}

// 0x002FBE08 (name is ours)
bool SvPersonalId::IsValid() const
{
    if (playerData.pid != 0 && townData.IsValid()) {
        return true;
    }
    return false;
}

namespace {
// (inline) the town id is cleared and gets the name (the name is copied and then cut with the word functions)
DECOMP_ALWAYS_INLINE void SetTownName(SvTownId* town, const char16* name)
{
    std::memset(town->dataTownName, 0, sizeof(town->dataTownName));
    town->tid = 0;
    town->region = 10;
    town->unk_0x15 = 0;
    std::memcpy(town->dataTownName, name, sizeof(town->dataTownName));
    const script::WordCPtr source(name, 9);
    script::WordPtrSv word(town->dataTownName, 9);
    static_cast<script::IWord&>(word).Copy(source);
}
} // namespace

// 0x006BC944 (name is ours)
void MakeTownId(SvTownId* town, const char16* name, u32 region)
{
    SetTownName(town, name);
    town->tid = 0xFFFF;
    town->region = region;
}

// 0x006BCA08 (name is ours)
void MakeNewTownId(SvTownId* town, const char16* name, u32 region)
{
    const u16 tid = netgame::Func2FF63C(0x7FFF) | 0x8000;
    SetTownName(town, name);
    town->tid = tid;
    town->region = region;
}

// 0x006BCADC (name is ours)
void MakeTownId(SvTownId* town, const char16* name, u16 tid, u32 region)
{
    SetTownName(town, name);
    town->tid = tid;
    town->region = region;
}

// 0x001B5048 (name is ours)
void netgame::AssignPersonalId(SvPersonalId* id, const SvPersonalId* other)
{
    std::memcpy(id, other, sizeof(SvPersonalId));
}

// 0x001B5050 (name is ours)
void netgame::MakePersonalId(SvPersonalId* id, const char16* name, u16 playerId, u32 gender, const SvTownId* town)
{
    id->playerData.pid = playerId;
    {
        const script::WordCPtr source(name, 9);
        script::WordPtrSv word(id->playerData.playerName, 9);
        static_cast<script::IWord&>(word).Copy(source);
    }
    id->playerData.gender = gender;
    id->playerData.pad_0x15 = 0;
    if (town != NULL) {
        AssignTownId(&id->townData, town);
    }
}

// 0x001B50DC (name is ours)
void AssignPersonalIdTown(SvPersonalId* id, const SvTownId* town)
{
    id->townData = *town;
    nn::cfg::CTR::SimpleAddressId address;
    nn::cfg::CTR::GetSimpleAddressId(&address);
    id->tpcCountry = address.id >> 24;
    id->tpcCounty = address.id >> 16;
}
