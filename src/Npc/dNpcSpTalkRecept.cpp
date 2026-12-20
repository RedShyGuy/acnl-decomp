#include "Npc/dNpcSpTalkRecept.h"
#include "Player/dPlayerApi.h"
#include "libms/FlowNodeBranch.h"
#include "libms/FlowNodeEvent.h"
#include "Ac/dAcNpc.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "event/event_Extern.h"
#include "Other/dStrcPlaceCheck.h"
#include "script/dStrMgr.h"
#include "Sound/sound_Extern.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvNpc.h"
#include "netgame/netgame_Api.h"

// 0x0029E710
NpcSpTalkRecept::NpcSpTalkRecept(AcNpc* npc, s32 name) : NpcTalkRecept(npc), m_Name(name), m_Voice(0)
{
}

// (placeholder for the derived classes that are not decompiled yet)
NpcSpTalkRecept::NpcSpTalkRecept() : NpcTalkRecept(NULL), m_Name(-1), m_Voice(0)
{
}

// 0x0029E750 slot 0x00
// 0x0029E740 (deleting dtor)
// 0x00773964 (thunk)
// 0x00773950 (deleting thunk)
NpcSpTalkRecept::~NpcSpTalkRecept()
{
    // (only the members are destroyed)
}

// 0x0071C8E0 slot 0x118
u8 NpcSpTalkRecept::GetVoice()
{
    return m_Voice;
}

// 0x0029DF1C slot 0x11C
// 0x00773878 (thunk)
s32 NpcSpTalkRecept::OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = NpcTalkRecept::OnEvent(flow, node);
    if (node.GetId() == EVENT_SELECT_ITEM && result == RESULT_DONE) {
        if (BsMenuMgr::s_Result != 0 && !IsSeveralSelected()) {
            m_ItemCtrl.m_Item = *GetSelectedItem();
            m_ItemCtrl.m_Wrap = 0;
        }
    } else if (result == RESULT_NONE && node.GetId() == EVENT_SP) {
        u16 param0;
        u16 param1;
        node.GetParams(&param0, &param1);
        result = vf_0x140(param0, param1);
    }
    return result;
}

// 0x0029DFEC slot 0x120
// 0x00773948 (thunk)
s32 NpcSpTalkRecept::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = NpcTalkRecept::OnBranch(index, node);
    if (result != RESULT_NONE) {
        return result;
    }
    switch (node.GetId()) {
    case BRANCH_SP_FIRST + 0:
        result = vf_0x144(index, node.GetParam());
        break;
    case BRANCH_SP_FIRST + 1:
        result = vf_0x148(index, node.GetParam());
        break;
    case BRANCH_SP_FIRST + 2:
        result = vf_0x14C(index, node.GetParam());
        break;
    case BRANCH_SP_FIRST + 3:
        result = vf_0x150(index, node.GetParam());
        break;
    case BRANCH_SP_FIRST + 4:
        result = vf_0x154(index, node.GetParam());
        break;
    case BRANCH_SP_FIRST + 5:
        result = vf_0x158(index, node.GetParam());
        break;
    case BRANCH_SP_FIRST + 6:
        result = vf_0x15C(index, node.GetParam());
        break;
    case BRANCH_SP_FIRST + 7:
        result = vf_0x160(index, node.GetParam());
        break;
    case BRANCH_SP_FIRST + 8:
        result = vf_0x164(index, node.GetParam());
        break;
    case BRANCH_SP_FIRST + 9:
        result = vf_0x168(index, node.GetParam());
        break;
    case BRANCH_CAN_BUILD: {
        PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
        const u8 structure = m_Structure;
        s32 x;
        s32 z;
        const nn::math::VEC3* position = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
        if (position == NULL) {
            break;
        }
        StrcPlaceCheck::GetPlaceUnit(&x, &z, position, structure);
        result = RESULT_DONE;
        StrcPlaceCheck check(x, z, m_Structure, 0);
        if (check.IsOnAttributeGroup2() || check.Func24938C() || check.IsOnAttributeGroup1() || check.IsOnAttributeGroup3() ||
            check.Func24956C() || check.IsOnAttribute0F16F9() || check.Func24A4A8() || check.Func24A688() ||
            check.Func249CE4() || check.IsOnRock() || check.IsInAcreKind1() || check.Func249758() ||
            check.IsOnOtherGround()) {
            *index = 1;
        } else {
            *index = 0;
        }
        break;
    }
    case BRANCH_BUILD_REASON: {
        PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
        const u8 structure = m_Structure;
        const nn::math::VEC3* position = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
        if (position == NULL) {
            break;
        }
        StrcPlaceCheck::GetPlaceUnit(&m_BuildX, &m_BuildZ, position, structure);
        StrcPlaceCheck check(m_BuildX, m_BuildZ, m_Structure, 0);
        if (check.IsOnAttributeGroup2()) {
            m_BuildStructure = STRUCTURE_EMPTY_SPACE;
            m_IsBuildFlag = false;
            *index = 1;
        } else if (check.Func24938C()) {
            m_BuildStructure = check.m_Unknown12;
            m_IsBuildFlag = !check.Func2496C8();
            *index = 7;
        } else if (check.IsOnAttributeGroup1()) {
            m_BuildStructure = STRUCTURE_EMPTY_SPACE;
            m_IsBuildFlag = false;
            *index = 2;
        } else if (check.IsOnAttributeGroup3()) {
            m_BuildStructure = STRUCTURE_EMPTY_SPACE;
            m_IsBuildFlag = false;
            *index = 3;
        } else if (check.Func24956C()) {
            m_BuildStructure = STRUCTURE_EMPTY_SPACE;
            m_IsBuildFlag = false;
            *index = 8;
        } else if (check.IsOnAttribute0F16F9()) {
            m_BuildStructure = STRUCTURE_EMPTY_SPACE;
            m_IsBuildFlag = false;
            *index = 4;
        } else if (check.Func24A4A8()) {
            m_BuildStructure = check.m_Unknown12;
            m_IsBuildFlag = true;
            *index = 5;
        } else if (check.Func24A688()) {
            const u8 other = check.m_Unknown12;
            m_BuildStructure = other;
            bool flag = true;
            if (IsVillagerHouseStructure(other)) {
                const SvNpc* npc =
                    static_cast<const SvNpc*>(event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, other - 8));
                if (npc == NULL || Func11B244(npc)) {
                    flag = false;
                }
            }
            m_IsBuildFlag = flag;
            *index = 6;
        } else if (check.Func249CE4()) {
            m_BuildStructure = check.m_Unknown12;
            m_IsBuildFlag = !check.Func2496C8();
            *index = 7;
        } else if (check.IsOnRock()) {
            m_BuildStructure = STRUCTURE_EMPTY_SPACE;
            m_IsBuildFlag = false;
            *index = 9;
        } else if (check.IsInAcreKind1()) {
            m_BuildStructure = STRUCTURE_EMPTY_SPACE;
            m_IsBuildFlag = false;
            *index = 10;
        } else if (check.Func249758()) {
            m_BuildStructure = check.m_Unknown12;
            m_IsBuildFlag = !check.Func2496C8();
            *index = 11;
        } else if (check.IsOnOtherGround()) {
            m_BuildStructure = STRUCTURE_EMPTY_SPACE;
            m_IsBuildFlag = false;
            *index = 11;
        } else {
            m_BuildStructure = STRUCTURE_EMPTY_SPACE;
            m_IsBuildFlag = false;
            *index = 0;
        }
        result = RESULT_DONE;
        break;
    }
    case BRANCH_NPC_B4:
        *index = (m_pNpc != NULL && m_pNpc->vf_0xB4()) ? 1 : 0;
        result = RESULT_DONE;
        break;
    default:
        break;
    }
    return result;
}

// 0x0071C78C slot 0x138
bool NpcSpTalkRecept::GetName(script::WordFix<9>* name, u8* mode)
{
    *mode = 2;
    if (m_Name != -1) {
        return script::StrMgr::s_pInstance->GetStringNumbered(name, "STR_SPNpc_name", m_Name);
    }
    static_cast<script::IWord*>(name)->Clear();
    return true;
}

// 0x0029E6B8 slot 0x140
s32 NpcSpTalkRecept::vf_0x140(u16, u16)
{
    return RESULT_NONE;
}

// 0x0029E6C0 slot 0x144
s32 NpcSpTalkRecept::vf_0x144(u32*, u32)
{
    return RESULT_NONE;
}

// 0x0029E6C8 slot 0x148
s32 NpcSpTalkRecept::vf_0x148(u32*, u32)
{
    return RESULT_NONE;
}

// 0x0029E6D0 slot 0x14C
s32 NpcSpTalkRecept::vf_0x14C(u32*, u32)
{
    return RESULT_NONE;
}

// 0x0029E6D8 slot 0x150
s32 NpcSpTalkRecept::vf_0x150(u32*, u32)
{
    return RESULT_NONE;
}

// 0x0029E6E0 slot 0x154
s32 NpcSpTalkRecept::vf_0x154(u32*, u32)
{
    return RESULT_NONE;
}

// 0x0029E6E8 slot 0x158
s32 NpcSpTalkRecept::vf_0x158(u32*, u32)
{
    return RESULT_NONE;
}

// 0x0029E6F0 slot 0x15C
s32 NpcSpTalkRecept::vf_0x15C(u32*, u32)
{
    return RESULT_NONE;
}

// 0x0029E6F8 slot 0x160
s32 NpcSpTalkRecept::vf_0x160(u32*, u32)
{
    return RESULT_NONE;
}

// 0x0029E700 slot 0x164
s32 NpcSpTalkRecept::vf_0x164(u32*, u32)
{
    return RESULT_NONE;
}

// 0x0029E708 slot 0x168
s32 NpcSpTalkRecept::vf_0x168(u32*, u32)
{
    return RESULT_NONE;
}
