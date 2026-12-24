// The talk of Mr. Resetti (AcNpcSpResetsan::TalkRecept); its tables and the hook are in dAcNpcSpResetsan.cpp.
#include <string.h>
#include "Player/dPlayerWork.h"
#include "Ac/dAcNpcSpResetsan.h"
#include "Ac/dAcNpcSpResetsanExtern.h"
#include "Ac/dAcNpcSpResetsanInline.h"
#include "Audio/bgm/dBgmMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Camera/camera_Api.h"
#include "libms/FlowNode.h"
#include "libms/FlowNodeEvent.h"
#include "Other/dController.h"
#include "script/dTalkSystem.h"
#include "ssys/ma/ma_Math.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"

namespace {
// the flows of Resetti
const char* const FILE_RESET = "NPC_Reset";
const char* const FILE_RESET_GREET = "NPC_Reset_Greet";
// the camera setting while he comes up and leaves on PlayerSelect
const u8 CAMERA_SETTING_PL_SELECT = 8;
} // namespace

// 0x00280F28 (a b into the destructor of NpcTalkRecept)
// 0x00280F18 (deleting dtor)
// 0x00773854 (thunk)
// 0x00773840 (deleting thunk)
AcNpcSpResetsan::TalkRecept::~TalkRecept()
{
    // (only the bases are destroyed)
}

// 0x00280118
void AcNpcSpResetsan::TalkRecept::vf_0x104()
{
    UpdateName();
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    // (the model "mob" plays the other music)
    const bool isMob = IsEqualString(m_pNpc->m_Info.model, "mob");
    audio::bgm::GetFieldMusic()->RequestFieldBgm(isMob);
    if (player->playerFlags.unk_0x17_6 || player->playerFlags.unk_0xF_2) {
        SetStart(FILE_RESET, FILE_RESET);
    } else {
        SetStart(FILE_RESET_GREET, FILE_RESET_GREET);
        player->playerFlags.unk_0xF_2 = 1;
    }
}

// 0x002801D4
s32 AcNpcSpResetsan::TalkRecept::vf_0x140(u16 param0, u16 param1)
{
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name == NULL) {
        return RESULT_NONE;
    }
    const char* flow = name->getCString();
    const FlowTable<EventFunc>& table = s_EventTable;
    EventFunc func;
    for (const FlowEntry<EventFunc>* entry = table.entries; entry != table.entries + table.num; entry++) {
        if (std::strncmp(entry->name, flow, entry->length) == 0) {
            func = entry->func;
            goto found;
        }
    }
    func = table.defaultFunc;
found:
    if (func != NULL) {
        return (this->*func)(param0, param1);
    }
    return RESULT_NONE;
}

// 0x002802AC
s32 AcNpcSpResetsan::TalkRecept::vf_0x144(u32* index, u32 param)
{
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name == NULL) {
        return RESULT_NONE;
    }
    const char* flow = name->getCString();
    const FlowTable<BranchFunc>& table = s_BranchTable;
    BranchFunc func;
    for (const FlowEntry<BranchFunc>* entry = table.entries; entry != table.entries + table.num; entry++) {
        if (std::strncmp(entry->name, flow, entry->length) == 0) {
            func = entry->func;
            goto found;
        }
    }
    func = table.defaultFunc;
found:
    if (func != NULL) {
        return (this->*func)(index, param);
    }
    return RESULT_NONE;
}

// 0x00280384
s32 AcNpcSpResetsan::TalkRecept::vf_0x148(u32* index, u32 param)
{
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name == NULL || !name->isEqual(sead::SafeStringBase<char>(FILE_RESET)) || param != BRANCH_PARAM) {
        return RESULT_NONE;
    }
    m_IsCountDone = true;
    if (m_PressCount >= PRESSES_MANY) {
        *index = 2;
    } else if (m_PressCount > PRESSES_FEW) {
        *index = 1;
    } else {
        *index = 0;
    }
    s32 count = m_PressCount;
    if (count < 0) {
        count = 0;
    } else if (count > PRESSES_MAX) {
        count = PRESSES_MAX;
    }
    SetNumberWord(count, 0, 10, 10);
    return RESULT_DONE;
}

// 0x002804DC
s32 AcNpcSpResetsan::TalkRecept::vf_0x154(u32* index, u32 param)
{
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name == NULL || !name->isEqual(sead::SafeStringBase<char>(FILE_RESET)) || param != BRANCH_PARAM) {
        return RESULT_NONE;
    }
    if (PlayerGetOwnSvPlayer() == NULL) {
        *index = 0;
    } else {
        const u32 count = PlayerGetOwnSvPlayer()->playerFlags.unk_0x0_0;
        *index = count > VISIT_INDEX_MAX ? VISIT_INDEX_MAX : count;
    }
    return RESULT_DONE;
}

void AcNpcSpResetsan::TalkRecept::QuitTalk(bool isNext)
{
    script::TalkSystem* talk = ITalkRecept::m_pOwner;
    if (talk != NULL && talk->CanQuit(false)) {
        talk->RequestQuit(0, false, isNext);
    }
}

// 0x0027FE84 (name is ours)
s32 AcNpcSpResetsan::TalkRecept::EventAppear()
{
    AcNpcSpResetsan* npc = static_cast<AcNpcSpResetsan*>(m_pNpc);
    script::TalkSystem* talk = ITalkRecept::m_pOwner;
    switch (GetEventState()) {
    case 0:
        QuitTalk(false);
        if (npc->m_IsPlayerSelect) {
            npc->m_IsPlSelectFadeIn = true;
        } else {
            npc->Appear();
        }
        NextEventState();
        break;
    case 1:
        npc->UpdateAppear();
        if (npc->m_IsAppeared) {
            if (talk != NULL && talk->IsClosed()) {
                talk->Continue();
            }
            return RESULT_DONE;
        }
        break;
    }
    return RESULT_WAIT;
}

// 0x0027FF94 (name is ours)
s32 AcNpcSpResetsan::TalkRecept::EventDive()
{
    AcNpcSpResetsan* npc = static_cast<AcNpcSpResetsan*>(m_pNpc);
    script::TalkSystem* talk = ITalkRecept::m_pOwner;
    switch (GetEventState()) {
    case 0:
        QuitTalk(false);
        npc->BeginExit();
        npc->m_Model.PlayObjAnim("obj_mol_1");
        npc->m_ExitTimer = 0;
        npc->m_Fade = FADE_FRAMES;
        npc->m_MusicTimer = 0;
        npc->m_DiveStep = DIVE_STEP_EXIT;
        NextEventState();
        break;
    case 1:
        npc->UpdateDive();
        if (npc->m_IsDiveDone) {
            if (talk != NULL && talk->IsClosed()) {
                talk->Continue();
            }
            return RESULT_DONE;
        }
        break;
    }
    return RESULT_WAIT;
}

// 0x002805FC (name is ours)
s32 AcNpcSpResetsan::TalkRecept::EventExit()
{
    AcNpcSpResetsan* npc = static_cast<AcNpcSpResetsan*>(m_pNpc);
    switch (GetEventState()) {
    case 0:
        npc->BeginExit();
        if (npc->m_IsPlayerSelect && g_pModulePlSelectObject != NULL) {
            Func150040(g_pModulePlSelectObject);
        }
        npc->m_Model.PlayObjAnim("obj_mol_1");
        npc->m_ExitTimer = 0;
        npc->m_Fade = FADE_FRAMES;
        npc->m_MusicTimer = 0;
        NextEventState();
        break;
    case 1:
        npc->UpdateExit();
        if (npc->m_IsGone) {
            return RESULT_DONE;
        }
        break;
    }
    return RESULT_WAIT;
}

// 0x0028074C (name is ours)
s32 AcNpcSpResetsan::TalkRecept::EventPlSelectAppear()
{
    AcNpcSpResetsan* npc = static_cast<AcNpcSpResetsan*>(m_pNpc);
    ResetsanPlSelectNpc* other = npc->m_pPlSelectNpc;
    script::TalkSystem* talk = ITalkRecept::m_pOwner;
    switch (GetEventState()) {
    case 0:
        QuitTalk(false);
        other->m_Unknown2884 = 0;
        camera::SetSettingAt(reinterpret_cast<const nn::math::VEC3*>(&npc->m_Position), CAMERA_SETTING_PL_SELECT, 0, 0);
        NextEventState();
        break;
    case 1:
        if (Func150048(other)) {
            if (npc->m_IsPlayerSelect) {
                npc->m_IsPlSelectFadeIn = true;
            } else {
                npc->Appear();
            }
            NextEventState();
        }
        break;
    case 2:
        npc->UpdateAppear();
        if (npc->m_IsAppeared) {
            if (talk != NULL && talk->IsClosed()) {
                talk->Continue();
            }
            return RESULT_DONE;
        }
        break;
    }
    return RESULT_WAIT;
}

// 0x00280B24 (name is ours)
s32 AcNpcSpResetsan::TalkRecept::EventPlSelectExit()
{
    AcNpcSpResetsan* npc = static_cast<AcNpcSpResetsan*>(m_pNpc);
    ResetsanPlSelectNpc* other = npc->m_pPlSelectNpc;
    switch (GetEventState()) {
    case 0:
        npc->BeginExit();
        if (npc->m_IsPlayerSelect && g_pModulePlSelectObject != NULL) {
            Func150040(g_pModulePlSelectObject);
        }
        npc->m_Model.PlayObjAnim("obj_mol_1");
        npc->m_ExitTimer = 0;
        npc->m_Fade = FADE_FRAMES;
        npc->m_MusicTimer = 0;
        NextEventState();
        break;
    case 1:
        npc->UpdateExit();
        if (npc->m_IsGone) {
            NextEventState();
        }
        break;
    case 2:
        // (after the fade of Calc)
        if (npc->m_PlSelectFade == 0 && !npc->m_IsPlSelectFadeIn) {
            other->m_Unknown2884 = 1;
            camera::SetSettingAt(reinterpret_cast<const nn::math::VEC3*>(&other->m_Position), CAMERA_SETTING_PL_SELECT,
                                 0, 0);
            NextEventState();
        }
        break;
    case 3:
        if (Func150050(other)) {
            return RESULT_DONE;
        }
        break;
    }
    return RESULT_WAIT;
}

// 0x002808D0 (name is ours)
s32 AcNpcSpResetsan::TalkRecept::EventReset(u16 param0, u16)
{
    switch (param0) {
    case EVENT_RESET_APPEAR:
        return EventAppear();
    case EVENT_RESET_EXIT:
        if (IsFirstCall()) {
            QuitTalk(true);
        }
        return EventExit();
    case EVENT_RESET_APPEAR_TURNED:
        if (IsFirstCall()) {
            static_cast<AcNpcSpResetsan*>(m_pNpc)->m_IsTurnedAway = true;
        }
        return EventAppear();
    case EVENT_RESET_TURN: {
        AcNpc* npc = m_pNpc;
        if (IsFirstCall()) {
            npc->m_HeadCtrl.LookAtPlayer(1);
        }
        const s16 target = npc->GetAngleToPlayer(4).value;
        ssys::ma::ChaseDivide(reinterpret_cast<s16*>(&npc->m_Rotation.y.value), target, 4, 0x1000, 64);
        return static_cast<s16>(npc->m_Rotation.y.value) == target ? RESULT_DONE : RESULT_WAIT;
    }
    case EVENT_RESET_COUNT_PRESSES:
        if (SetHook(&s_PressHook)) {
            m_PressCount = 0;
            m_IsCountDone = false;
        }
        return RESULT_DONE;
    case EVENT_RESET_DIVE:
        return EventDive();
    case EVENT_RESET_COUNT_VISIT: {
        SvPlayer* player = SvGetCurrentPlayer();
        const u32 count = player->playerFlags.unk_0x0_0 + 1;
        player->playerFlags.unk_0x0_0 = count > VISIT_COUNT_MAX ? VISIT_COUNT_MAX : count;
        return RESULT_DONE;
    }
    case EVENT_RESET_NAME:
        SetName();
        return RESULT_DONE;
    }
    return RESULT_NONE;
}

// 0x00280AC4 (name is ours)
bool AcNpcSpResetsan::TalkRecept::UpdatePressCount()
{
    if (Controller::IsTrig(Controller::A) || Controller::IsTrig(Controller::B) || Controller::IsTrig(Controller::X) ||
        Controller::IsTrig(Controller::Y)) {
        m_PressCount++;
    }
    return m_IsCountDone;
}

// 0x00280D1C (name is ours)
s32 AcNpcSpResetsan::TalkRecept::BranchGreet(u32* index, u32 param)
{
    if (param != BRANCH_PARAM) {
        return RESULT_NONE;
    }
    *index = m_Unknown27D != 0 ? 1 : 0;
    return RESULT_DONE;
}

// 0x00280D44 (name is ours)
s32 AcNpcSpResetsan::TalkRecept::OnPlayerSelectEvent(libms::Flow*, const libms::FlowNodeEvent& node)
{
    if (node.GetKind() != EVENT_KIND_PL_SELECT) {
        return RESULT_NONE;
    }
    u16 param0;
    u16 param1;
    node.GetParams(&param0, &param1);
    switch (param0) {
    case EVENT_PL_SELECT_APPEAR:
        return EventPlSelectAppear();
    case EVENT_PL_SELECT_NAME:
        SetName();
        return RESULT_DONE;
    case EVENT_PL_SELECT_EXIT:
        return EventPlSelectExit();
    }
    return RESULT_NONE;
}

// 0x00280E2C (name is ours)
s32 AcNpcSpResetsan::TalkRecept::EventGreet(u16 param0, u16)
{
    switch (param0) {
    case EVENT_GREET_APPEAR:
        return EventAppear();
    case EVENT_GREET_EXIT:
        if (IsFirstCall()) {
            QuitTalk(true);
        }
        return EventExit();
    case EVENT_GREET_NAME:
        SetName();
        return RESULT_DONE;
    }
    return RESULT_NONE;
}
