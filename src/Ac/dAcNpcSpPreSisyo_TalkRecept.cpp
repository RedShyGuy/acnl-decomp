// The talk of Shrunk before Club LOL (AcNpcSpPreSisyo::TalkRecept): the flows and the Signature Sheet of the petition for
// Club LOL (SvClubLol).
#include "Ac/dAcNpcSpPreSisyo.h"
#include "Player/dPlayerWork.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvGardenPlus.h"

namespace {
// the flows: in the town / on Main Street
const char* const FILE_VISIT = "NPC_Shisho_Visit";
const char* const FILE_DOWNTOWN = "NPC_Shisho_Downtown";
// the parameter of the branches 96 and 97
const u32 BRANCH_PARAM = 0;
// the branch 97: the signatures of the petition
const u32 SIGNATURES_NONE = 0;
const u32 SIGNATURES_SOME = 1;
const u32 SIGNATURES_ALL = 2;
// the signatures of a full petition
const s32 SIGNATURE_NUM = 6;
} // namespace

// 0x0027EEE8 (a b into the destructor of NpcTalkRecept)
// 0x0027EED8 (deleting dtor)
// 0x00773838 (thunk)
// 0x00773824 (deleting thunk)
AcNpcSpPreSisyo::TalkRecept::~TalkRecept()
{
    // (only the bases are destroyed)
}

// 0x0027EC88
void AcNpcSpPreSisyo::TalkRecept::vf_0x104()
{
    UpdateName();
    switch (stage::GetCurrent()) {
    case stage::NAME_DOWNTOWN:
        SetStart(FILE_DOWNTOWN, FILE_DOWNTOWN);
        break;
    case stage::NAME_VILLAGE:
    default:
        SetStart(FILE_VISIT, FILE_VISIT);
        break;
    }
}

// 0x0027ECF8
s32 AcNpcSpPreSisyo::TalkRecept::vf_0x140(u16 /* param0 */, u16 /* param1 */)
{
    return 0;
}

// 0x0027ED00
s32 AcNpcSpPreSisyo::TalkRecept::vf_0x144(u32* index, u32 param)
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    *index = 1;
    if (param != BRANCH_PARAM) {
        return 0;
    }
    const SvFgName sheet(static_cast<SvFgName::ID>(SvFgName::NAME_SIGNATURE_SHEET));
    for (u32 i = 0; i < SvPlayerInventory::SIZE; i++) {
        if (Func2FE704(player->inventory.GetItem(i, NULL), &sheet)) {
            *index = 0;
            break;
        }
    }
    return 1;
}

// 0x0027ED94
s32 AcNpcSpPreSisyo::TalkRecept::vf_0x148(u32* index, u32 param)
{
    *index = SIGNATURES_SOME;
    if (param != BRANCH_PARAM) {
        return 0;
    }
    *index = SIGNATURES_NONE;
    const SvClubLol* club = &GetGardenData()->townData.shops.clubLol;
    if (club != NULL) {
        const s32 num = club->GetSignatureCount();
        if (num == SIGNATURE_NUM) {
            *index = SIGNATURES_ALL;
        } else if (num == 0) {
            *index = SIGNATURES_NONE;
        } else {
            *index = SIGNATURES_SOME;
        }
    }
    return 1;
}

// 0x0027EDF4
void AcNpcSpPreSisyo::TalkRecept::vf_0x108(const Event* event)
{
    switch (event->kind) {
    case Event::KIND_NPC_PASS: {
        // he hands out a new sheet: the signatures start again
        m_ItemCtrl.m_Item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_SIGNATURE_SHEET));
        m_ItemCtrl.m_Wrap = 0;
        SvClubLol* club = &GetGardenData()->townData.shops.clubLol;
        if (club != NULL) {
            club->Func24E3A8();
        }
        break;
    }
    case Event::KIND_PLAYER_PASS:
        m_ItemCtrl.m_Item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_SIGNATURE_SHEET));
        m_ItemCtrl.m_Wrap = 0;
        break;
    case Event::KIND_PLAYER_PUT_AWAY: {
        const SvFgName sheet(static_cast<SvFgName::ID>(SvFgName::NAME_SIGNATURE_SHEET));
        SetPocketItemAndNotify(&sheet, 2);
        break;
    }
    case Event::KIND_NPC_PUT_AWAY: {
        // he takes the sheet back
        ClearSelectedPocketItem();
        SvClubLol* club = &GetGardenData()->townData.shops.clubLol;
        if (club != NULL) {
            club->isPetitionHandedIn = true;
        }
        break;
    }
    }
}
