#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "Other/dDemoActor.h"
#include "script/dITalkRecept.h"

class SvFgName;

// The plates in the insect and fish exhibition rooms of the museum (names except the class are ours): talked to, the
// plate opens the explanation plates of its room (BsMenuExplainPlate) if a creature of the room is donated, else it
// thanks for the help (NPC_Obj_Common). The argument of the process holds the kind (bit 0: insects), the part of the
// museum (bits 1-3, the first plate of a stage sets it for all) and the room (bits 4-7); the plate that is talked to
// is shared through s_State for the menu.
// RTTI 17AcInsectFishPlate @ 0x008CC424
// vtable 0x008F3044 (vptr 0x008F304C), offset_to_top 0, 30 entries
// vtable 0x008F30C4 (vptr 0x008F30CC), offset_to_top -104, 63 entries
class AcInsectFishPlate : public ::DemoActor, public ::script::ITalkRecept
{
public:
    // the steps of the talk (m_Step)
    enum Step : u8
    {
        STEP_NONE = 0,
        STEP_OPEN_MENU = 1,    // the explanation plates are opened
        STEP_MENU = 2,         // until the menu is closed
        STEP_MESSAGE = 3,      // the message, until it waits for the page
        STEP_MESSAGE_END = 4,  // until the talk is finished
    };

    // the plate that is talked to (shared with BsMenuExplainPlate)
    struct State
    {
        bool isInsect;                // 0x0 (the argument of the last plate)
        AcInsectFishPlate* pCurrent;  // 0x4 the plate that is talked to
        s32 part;                     // 0x8 the part of the museum (-1: none yet)
    };

    AcInsectFishPlate() {}
    // 0x002C5034 (deleting dtor)
    virtual ~AcInsectFishPlate(); // 0x002C5050 slot 0x00
    oml::framework::Result Initialize() override; // 0x002C4C4C slot 0x0C
    oml::framework::Result Finalize() override; // 0x002C4DCC slot 0x18
    oml::framework::Result Calc() override; // 0x002C4CB8 slot 0x24
    oml::framework::Result Draw() override; // 0x002C4C44 slot 0x30
    bool vf_0x48(DemoActor* actor) override; // 0x0071F8F8 slot 0x48
    void vf_0x50(u8 message, netgame::PlayerNo player) override; // 0x002C4DE8 slot 0x50

    // the argument of a plate (only called by the museum modules ModuleMusIns / ModuleMusFish)
    static u32 MakeArg(bool isInsect, u32 part, u32 room); // 0x002C4A8C
    // the number of the creatures in the room of the current plate (-1: no plate is talked to)
    static s32 GetItemNum(); // 0x002C4AA4
    // the item of a creature in the room of the current plate (empty: not donated or no plate)
    static SvFgName GetItem(s32 index); // 0x002C4B10

    static State s_State;

    u8 m_Room;  // 0xE1 (in the tail padding of ITalkRecept) the room in the part of the museum
    u8 m_Step;  // 0xE2 Step
};
ASSERT_OFFSET(AcInsectFishPlate, m_Room, 0xE1);
ASSERT_OFFSET(AcInsectFishPlate, m_Step, 0xE2);
ASSERT_SIZE(AcInsectFishPlate, 0xE4);
