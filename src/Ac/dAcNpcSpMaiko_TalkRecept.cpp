#include "Ac/dAcNpcSpMaiko.h"
#include "Bs/dBsNpcMgr.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"

// the parameters of the branch 96 (vf_0x144; meanings of the values unknown)
enum MaikoBranch
{
    BRANCH_LETTER_BIT_2 = 0,      // 1: SvPlayerSpecialMail::katieLetter has bit 2, else it gets the bits 1 and 2
    BRANCH_TOWN_PERSON = 1,       // 1: the bit 2 of townData.unk_0x1DAC7; the town and the player of unk_0x1DACA
    BRANCH_NO_LETTER_BIT_0 = 2,   // 1: katieLetter has no bit 0
    BRANCH_LETTER_BIT_1 = 3,      // 1: katieLetter has bit 1, else it gets it
    BRANCH_NO_UNKNOWN_2520 = 4,   // 1: AcNpcSpMaiko::m_Unknown2520 is not set
    BRANCH_FOLLOWING = 5,         // 1: AcNpcSpMaiko::m_IsFollowing, else m_Unknown2520 is cleared
    BRANCH_COUNT = 7,             // 1: SvPlayerSpecialMail::unk_0x68 + 1 is below 255 (the number word 0: that value)
    BRANCH_OTHER_GUARD_OWNER = 8, // 1: another NPC is the guard owner of BsNpcMgr
    BRANCH_NO_UNKNOWN_275 = 9,    // 1: m_Unknown275 is 0
    BRANCH_NOT_STATION = 10,      // 1: the stage is not the train station
};

// 0x0023B2D4 (a nop that falls into the destructor of NpcTalkRecept)
// 0x001F24F4 (deleting dtor)
// 0x00773608 (thunk)
// 0x007735F4 (deleting thunk)
AcNpcSpMaiko::TalkRecept::~TalkRecept()
{
    // (only the bases are destroyed)
}

// 0x001F21C0
void AcNpcSpMaiko::TalkRecept::vf_0x104()
{
    UpdateName();
    const char* const file = "NPC_Maiko";
    SetStart(file, file);
}

// 0x001F21EC
s32 AcNpcSpMaiko::TalkRecept::vf_0x140(u16 param0, u16 /* param1 */)
{
    if (param0 == 0) {
        GetMaiko()->m_Unknown2520 = true;
        return RESULT_DONE;
    }
    if (param0 != 1) {
        return RESULT_NONE;
    }
    AcNpcSpMaiko* npc = GetMaiko();
    if (npc != NULL) {
        npc->m_Unknown2520 = false;
        if (BsNpcMgr::s_pInstance->m_GuardOwner == npc) {
            BsNpcMgr::s_pInstance->ReleaseGuardOwner(npc);
            g_Byte0x951155 = 0;
        }
    }
    return RESULT_DONE;
}

// 0x001F2274
s32 AcNpcSpMaiko::TalkRecept::vf_0x144(u32* index, u32 param)
{
    switch (param) {
    case BRANCH_LETTER_BIT_2: {
        SvPlayer* player = SvGetCurrentPlayer();
        const u8 flags = player->specialMail.katieLetter;
        if (flags & 4) {
            *index = 1;
        } else {
            player->specialMail.katieLetter = flags | 6;
            *index = 0;
        }
        return RESULT_DONE;
    }
    case BRANCH_TOWN_PERSON: {
        SvTownData& town = GetGardenPlus()->data.townData;
        if (town.unk_0x1DAC7 & 4) {
            *index = 1;
            const SvPersonalId* person = &town.unk_0x1DACA;
            if (person->IsValid()) {
                SetTownWord(&person->townData, 0);
                SetPlayerWord(person, 0);
            }
        } else {
            *index = 0;
        }
        return RESULT_DONE;
    }
    case BRANCH_NO_LETTER_BIT_0:
        *index = (SvGetCurrentPlayer()->specialMail.katieLetter & 1) ? 0 : 1;
        return RESULT_DONE;
    case BRANCH_LETTER_BIT_1: {
        SvPlayer* player = SvGetCurrentPlayer();
        const u8 flags = player->specialMail.katieLetter;
        if (flags & 2) {
            *index = 1;
        } else {
            player->specialMail.katieLetter = flags | 2;
            *index = 0;
        }
        return RESULT_DONE;
    }
    case BRANCH_NO_UNKNOWN_2520:
        *index = GetMaiko()->m_Unknown2520 ? 0 : 1;
        return RESULT_DONE;
    case BRANCH_FOLLOWING: {
        AcNpcSpMaiko* npc = GetMaiko();
        if (npc->m_IsFollowing) {
            *index = 1;
        } else {
            *index = 0;
            npc->m_Unknown2520 = false;
        }
        return RESULT_DONE;
    }
    case BRANCH_COUNT: {
        SvPlayer* player = SvGetCurrentPlayer();
        s32 count = 0;
        u32 result = 1;
        if (player != NULL) {
            count = player->specialMail.unk_0x68 + 1;
            if (count >= 255) {
                result = 0;
            }
        }
        *index = result;
        SetNumberWord(count, 0, 10, 10);
        return RESULT_DONE;
    }
    case BRANCH_OTHER_GUARD_OWNER: {
        const AcNpc* owner = BsNpcMgr::s_pInstance->m_GuardOwner;
        *index = (owner == m_pNpc || owner == NULL) ? 0 : 1;
        return RESULT_DONE;
    }
    case BRANCH_NO_UNKNOWN_275:
        *index = m_Unknown275 != 0 ? 0 : 1;
        return RESULT_DONE;
    case BRANCH_NOT_STATION:
        *index = stage::GetCurrent() == stage::NAME_STATION ? 0 : 1;
        return RESULT_DONE;
    default:
        return RESULT_NONE;
    }
}

// 0x001F24CC
s32 AcNpcSpMaiko::TalkRecept::vf_0x14C(u32* index, u32 param)
{
    if (param != 0) {
        return RESULT_NONE;
    }
    *index = m_Unknown275 == 1 ? 0 : 3;
    return RESULT_DONE;
}
