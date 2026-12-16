#pragma once

#include "decomp.h"
#include "Other/dBitFlag4.h"
#include "script/dIFlowRecept.h"
#include "script/dITalkRecept.h"

class DemoActor;
class SearchCandCore;
class SvFgName;
struct SvNpcRef;
struct SvPersonalId;
namespace script {
struct TalkAttribute;
class TalkPhrase;
} // namespace script

// The talk of an object the player reads or talks to (furniture, signs, posters, the donation box ...): it starts the
// message or the flow of the object, picks a random message and puts the words into the messages (names are ours,
// the class name after the RTTI). The words work like those of NpcTalkRecept.
// RTTI 13ObjTalkRecept @ 0x008CBA4C
// vtable 0x008EF550 (vptr 0x008EF558), offset_to_top 0, 72 entries
// vtable 0x008EF678 (vptr 0x008EF680), offset_to_top -124, 14 entries
class ObjTalkRecept : public ::script::ITalkRecept, public ::script::IFlowRecept
{
public:
    // the filter of the random messages (true: the text may be picked) and a call on the candidates before the pick
    typedef bool (*TextFilter)(const script::TalkAttribute* attribute, s32 index);
    typedef void (*TextCallback)(SearchCandCore* cand);

    // m_Flags
    enum FlagBit
    {
        FLAG_TALKING = 0,      // the talk has been started (until the message and the flow are done)
        FLAG_MESSAGE_WAIT = 1, // the talk lasts until the next message starts (set by the derived classes)
        FLAG_MONEY = 2,        // the talk has shown the money window
        FLAG_START = 3,        // the talk starts as soon as the menus wait (Update)
    };

    explicit ObjTalkRecept(DemoActor* actor); // 0x0023C1A0
    ObjTalkRecept(); // (placeholder for the derived classes that are not decompiled yet)
    virtual ~ObjTalkRecept(); // 0x0023C208 slot 0x00 | slot vf_0x00 of script::ITalkRecept
    // 0x0023C1E8 slot 0x04 | slot vf_0x04 of script::ITalkRecept (deleting dtor)
    void Slot94() override; // 0x0023C19C slot 0x94
    void OnMessage(script::TalkLabel* message) override; // 0x0023BAC4 slot 0x98
    // a random message of the file (attribute random, hour, day, month and m_pTextFilter) when the message has no label
    void OnMessageStart(script::TalkLabel* message) override; // 0x0023B874 slot 0x9C
    void OnBegin(u8 value) override; // 0x0023B76C slot 0xA0
    void OnPageEnd(u8 value) override; // 0x0023B86C slot 0xA4
    void OnEnd() override; // 0x0023BAC0 slot 0xAC
    // the voice of the speech sounds: m_Voice
    void GetVoices(sead::CheckedArray<u8, 4>* voices) override; // 0x0071465C slot 0xF8
    virtual void vf_0xFC(); // 0x0023B374 slot 0xFC | virtual slot, introduced by ObjTalkRecept
    // the talk begins (before SetupTalk; DonationBoxTalkRecept tells the others)
    virtual void BeginTalk(); // 0x0023B870 slot 0x100 (name is ours)
    // the file of the message or of the flow is set (the derived classes)
    virtual void SetupTalk(); // 0x0023B7D4 slot 0x104 (name is ours)
    // the talk ends: by default the money window it has shown is hidden
    virtual void EndTalk(); // 0x0023B7D8 slot 0x108 (name is ours)
    // the event 19 shows (parameter 0) or hides the money window
    s32 OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node) override; // 0x0023B378 slot 0x10C | slot 0x10 of script::IFlowRecept
    s32 OnBranch(u32* index, const libms::FlowNodeBranch& node) override; // 0x005DA270 slot 0x110 | slot 0x0C of script::IFlowRecept
    void OnFlowEnd() override; // 0x0023B768 slot 0x114 | slot 0x24 of script::IFlowRecept
    // the talk or the flow lets the recept go
    virtual void ReleaseTalk(); // 0x0023B4D8 slot 0x118 (name is ours)
    // the talk has been started (the derived classes set the words of the message)
    virtual void OnStartTalk(); // 0x0023B7D0 slot 0x11C (name is ours)

    // the message (no flow file) or the flow starts (names are ours)
    void StartTalk(); // 0x0023B420
    // BeginTalk, SetupTalk and StartTalk (a state of AcAutoCampEntrySignboard, whose state table 0x0083EEBC points to the
    // this-adjusting entry 0x0023B51C before it, ObjTalkRecept +0x68)
    void BeginAndStartTalk(); // 0x0023B524
    // the talk or the flow still runs (or FLAG_MESSAGE_WAIT)
    bool IsTalking(); // 0x0023B770
    // the talk of the frame: a requested talk starts once the menus wait; when the talk is done, it is released and
    // the demo of the actor ends (false: no talk or it has just started)
    bool Update(); // 0x0023BF98

    // the words of the messages (false: no talk, or no string manager)
    bool SetNumberWord(s32 value, u32 index, u32 a, u32 b); // 0x0023B5FC
    bool SetStringWord(const char* name, s32 number, u32 index, u32 subIndex); // 0x0023B690
    bool SetWord(const script::IWord& word, u32 index, u32 subIndex); // 0x0023B720
    // the name of the speaker from the strings
    void SetNameString(const char* name, s32 number, u8 mode); // 0x0023B804
    bool SetNumberWord(s32 value, u32 index, u32 digits); // 0x0023BA3C
    bool SetPublicWorkName(u8 publicWork, u32 index); // 0x0023BAC8
    bool SetItemWord(const SvFgName* item, u32 index); // 0x0023BBA8
    bool SetTownVillagerWord(s32 villager, u32 index); // 0x0023BC24
    bool SetVillagerIdWord(u16 villagerId, u32 index); // 0x0023BD10
    bool SetSpecialNpcWord(u32 number, u32 index); // 0x0023BDBC
    bool SetPlayerWord(const SvPersonalId* person, u32 index); // 0x0023BE38
    // the item with the designs of the order list in the model house
    bool SetItemWordForStage(const SvFgName* item, u32 index); // 0x0023BEBC
    // the name of the current flow (NULL: none)
    const sead::FixedSafeString<32>* GetFlowName() const; // 0x00714668

    TextFilter m_pTextFilter;     // 0xF0 (NULL: none; reset after a pick)
    TextCallback m_pTextCallback; // 0xF4 (NULL: none; reset after a pick)
    DemoActor* m_pActor;          // 0xF8 the actor of the talk (its demo ends with the talk)
    u32 m_Voice;                  // 0xFC the voice of the speech sounds
    BitFlag4 m_Flags;             // 0x100 FlagBit

private:
    script::TalkPhrase* GetPhrase() const;
    bool SetVillagerIdWordInline(u16 villagerId, u32 index);
};
ASSERT_SIZE(ObjTalkRecept, 0x104);
