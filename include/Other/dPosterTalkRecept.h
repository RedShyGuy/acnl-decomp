#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"

// RTTI 16PosterTalkRecept @ 0x008CC38C
// vtable 0x008F2BAC (vptr 0x008F2BB4), offset_to_top 0, 72 entries
// vtable 0x008F2CD4 (vptr 0x008F2CDC), offset_to_top -124, 14 entries
// the poster in front of an exhibition room of the museum (flow OBJ_Exhibit_Plate; m_Index = the room)
class PosterTalkRecept : public ::ObjTalkRecept
{
public:
    // the flow nodes (names are ours)
    static const u16 EVENT_MENU = 16;            // IFlowRecept::EventMenu
    static const u32 EVENT_MENU_ROOM_NAME = 13;  // the name window (BsNameWindow kind 5): the title of the room
    static const u16 EVENT_MENU_3 = 20;          // IFlowRecept::EventMenu3
    static const u32 EVENT_MENU_3_POSTER = 11;   // the design menu 82: the poster of the room
    static const u16 BRANCH_POSTER = 96;
    enum BranchPoster
    {
        BRANCH_POSTER_HAS_OWNER = 0,  // case 0: the room has an owner
        BRANCH_POSTER_IS_OWN = 1,     // case 0: the room is the room of the player (not in a multiplayer session)
    };

    explicit PosterTalkRecept(DemoActor* actor); // 0x002BC680
    // (empty; the copy of the original falls through into ~ObjTalkRecept)
    virtual ~PosterTalkRecept(); // 0x0023C204 slot 0x00
    // 0x002BC6A8 slot 0x04 (deleting dtor)
    void SetupTalk() override; // 0x002BC634 slot 0x104
    s32 OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node) override; // 0x002BC2F0 slot 0x10C
    s32 OnBranch(u32* index, const libms::FlowNodeBranch& node) override; // 0x002BC440 slot 0x110
    void OnStartTalk() override; // 0x002BC53C slot 0x11C

    // (name is ours) the index (0..3; others are ignored)
    void SetIndex(u32 index); // 0x002BC674

    s32 m_Index; // 0x104 the exhibition room (SvMuseum::GetExhibit)
};
ASSERT_SIZE(PosterTalkRecept, 0x108);
