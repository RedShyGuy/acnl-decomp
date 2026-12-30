#pragma once

#include "decomp.h"
#include "Npc/dNpcTalkRecept.h"
#include "script/dStrSpNpcNameLabel.h"

// The talk of the special NPCs: a name from STR_SPNpc_name and a voice of their own, the item the player picks in the
// menu of the event 17, the events 7 and the branches 96 to 105 for the derived classes, and the branches about a
// structure that is built in front of the player (86 and 91; names are ours).
// RTTI 15NpcSpTalkRecept @ 0x008CC0F8
// vtable 0x008F1C28 (vptr 0x008F1C30), offset_to_top 0, 91 entries
// vtable 0x008F1D9C (vptr 0x008F1DA4), offset_to_top -124, 14 entries
class NpcSpTalkRecept : public ::NpcTalkRecept
{
public:
    // the events and branches of the flows (ids of the flow nodes)
    static const u16 EVENT_SP = 7;             // vf_0x140 with the two parameters
    static const u16 EVENT_SELECT_ITEM = 17;   // the item menu (NpcTalkRecept); the item that was picked
    static const u16 BRANCH_CAN_BUILD = 86;    // 1: a structure stands in the way (one of the reasons of 91)
    static const u16 BRANCH_NPC_B4 = 89;       // the slot 0xB4 of the NPC
    static const u16 BRANCH_BUILD_REASON = 91; // the reason why the structure cannot be built (0: none)
    static const u16 BRANCH_SP_FIRST = 96;     // 96..105: the slots 0x144..0x168

    NpcSpTalkRecept(AcNpc* npc, s32 name); // 0x0029E710
    NpcSpTalkRecept(); // (placeholder for the derived classes that are not decompiled yet)
    // 0x00773964 (thunk)
    // 0x00773950 (deleting thunk)
    // 0x0029E740 slot 0x04 (deleting dtor)
    virtual ~NpcSpTalkRecept() {} // 0x0029E750 slot 0x00
    u32 GetVoice(); // 0x0071C8E0 slot 0x118
    s32 OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x0029DF1C slot 0x11C
    s32 OnBranch(u32* index, const libms::FlowNodeBranch& node); // 0x0029DFEC slot 0x120
    bool GetName(script::WordFix<9>* name, u8* mode); // 0x0071C78C slot 0x138
    // the event 7 with its two parameters; script::IFlowRecept::Result
    virtual s32 vf_0x140(u16 param0, u16 param1); // 0x0029E6B8 slot 0x140
    // the branches 96 to 105 with the parameter of the node; script::IFlowRecept::Result
    virtual s32 vf_0x144(u32* index, u32 param); // 0x0029E6C0 slot 0x144
    virtual s32 vf_0x148(u32* index, u32 param); // 0x0029E6C8 slot 0x148
    virtual s32 vf_0x14C(u32* index, u32 param); // 0x0029E6D0 slot 0x14C
    virtual s32 vf_0x150(u32* index, u32 param); // 0x0029E6D8 slot 0x150
    virtual s32 vf_0x154(u32* index, u32 param); // 0x0029E6E0 slot 0x154
    virtual s32 vf_0x158(u32* index, u32 param); // 0x0029E6E8 slot 0x158
    virtual s32 vf_0x15C(u32* index, u32 param); // 0x0029E6F0 slot 0x15C
    virtual s32 vf_0x160(u32* index, u32 param); // 0x0029E6F8 slot 0x160
    virtual s32 vf_0x164(u32* index, u32 param); // 0x0029E700 slot 0x164
    virtual s32 vf_0x168(u32* index, u32 param); // 0x0029E708 slot 0x168

    s32 m_Name;                // 0x260 the number of the name in STR_SPNpc_name (StrSpNpcNameLabel) (-1: none; AcNpcSp sets it)
    u8 m_Structure;            // 0x264 the structure of the branches 86 and 91 (StructureId)
    u8 m_BuildStructure;       // 0x265 a structure of the reason of 91 (STRUCTURE_EMPTY_SPACE: none)
    u8 _266[2];
    s32 m_BuildX;              // 0x268 the unit of the branch 91
    s32 m_BuildZ;              // 0x26C
    u32 m_Voice;               // 0x270 GetVoice (AcNpcSp sets it)
    bool m_IsBuildFlag;        // 0x274 (a value of the reason of 91; meaning unknown)
};
ASSERT_OFFSET(NpcSpTalkRecept, m_Name, 0x260);
ASSERT_OFFSET(NpcSpTalkRecept, m_Voice, 0x270);
ASSERT_OFFSET(NpcSpTalkRecept, m_IsBuildFlag, 0x274);
