#pragma once

#include "decomp.h"
#include "sead/seadFixedSafeString.h"
#include "script/dITalkRecept.h"
#include "Sv/dSvFgName.h"

// The simple messages of the player (a part of AcPlayer at +0x68): the message number of the file runs in the talk
// system; after each page and after the choice the talk jumps to the next number of the tables (names are ours, except
// the class).
// RTTI 19PlayerSimpleMessage @ 0x008CCA38
// vtable 0x008F5110 (vptr 0x008F5118), offset_to_top 0, 63 entries
class PlayerSimpleMessage : public ::script::ITalkRecept
{
public:
    // the fanfare that starts with the message (m_Fanfare)
    enum Fanfare
    {
        FANFARE_NONE = 0,
        FANFARE_GET_1 = 1,     // FieldMusic::StartFanfareGet
        FANFARE_GET_2 = 2,     // FieldMusic::StartFanfareGet
        FANFARE_COMPLETE = 3,  // FieldMusic::SetCompleteDelay
        FANFARE_SHOBON = 4,    // FieldMusic::SetShobonLoopDelay
    };

    static const s32 PAGE_NUM = 5;
    static const s32 CHOICE_NUM = 4;

    // the delay of FANFARE_SHOBON (2; read from memory, in dPlayerSimpleMessageConstants.cpp)
    static const s32 s_ShobonLoopDelay;

    PlayerSimpleMessage(); // 0x002FC1DC
    virtual ~PlayerSimpleMessage(); // 0x002FCD28 slot 0x00
    // 0x002FCD04 slot 0x04 (deleting dtor)
    virtual void GetNumber(script::WordNumDigit* number, s32 digits, u32 index); // 0x002FADE4 slot 0x08
    virtual void GetTag4_19(s32* value, u32 index); // 0x002FBE34 slot 0x1C
    virtual void GetTag4_20(s32* value, u32 index); // 0x002FBF6C slot 0x20
    virtual void GetTag5_32(script::IWord* word, u32 index); // 0x002FB2A0 slot 0x48
    virtual void GetWord2C0(script::IWord* word, u32 index); // 0x002FC04C slot 0x5C
    virtual void OnMessage(script::TalkLabel* message); // 0x002FBFB0 slot 0x98
    virtual void OnBegin(u8 value); // 0x002FADD8 slot 0xA0
    virtual void OnPageEnd(u8 value); // 0x002FAE00 slot 0xA4
    virtual void OnChoice(const script::ChoiceItem* item, s32 cursor); // 0x002FBE60 slot 0xA8
    virtual void OnEnd(); // 0x002FBF00 slot 0xAC

    // clears the message (the player constructor calls it once more)
    void Reset(); // 0x002FABC0
    // starts the requested message and ends a finished one (each frame, by AcPlayer)
    void Update(); // 0x002FB438
    // the mix 36 of the music ends (when it was added)
    void ReleaseMix(); // 0x002FC154
    // requests message number pageNumbers[pageIndex] of file (false while a message runs or is requested, or when the
    // number is negative); the other numbers are the jumps after the pages and choices
    bool Request(bool addMix, const char* file, s32 pageNumber0, s32 pageNumber1, s32 pageNumber2, s32 pageNumber3,
                 s32 pageNumber4, u32 pageIndex, SvFgName item, s32 value, s32 choiceNumber0, s32 choiceNumber1,
                 s32 choiceNumber2, s32 choiceNumber3); // 0x002FBCB4
    // no message runs or is requested (inline copy in the shared code)
    inline bool CanRequest() const; // 0x0072478C
    // the number at the begin of the running talk (-1: none runs) (inline copy in the shared code; name is ours)
    inline s32 GetBeginNumber() const; // 0x007247BC
    inline bool IsActive() const; // 0x007247B0 (name is ours)

    union
    {
        struct
        {
            u8 m_IsActive : 1;           // 0x79 bit 0: the message runs
            u8 m_IsMixRequested : 1;     // 0x79 bit 1: the start adds the mix 36 of the music (TrackMixer::MIX_UNKNOWN_36)
            u8 m_IsMixAdded : 1;         // 0x79 bit 2: the mix 36 was added
            u8 m_Unknown79_3 : 1;        // 0x79 bit 3 (set at the start)
            u8 m_IsEndCallRequested : 1; // 0x79 bit 4: the end calls Func150150 (ModuleOutdoor)
            u8 m_IsTimerRequested : 1;   // 0x79 bit 5: the talk gets the timer of 180 frames
            u8 m_IsTimerSet : 1;         // 0x79 bit 6
            u8 m_Unknown79_7 : 1;        // 0x79 bit 7
        };
        u8 m_Flags; // 0x79 (Reset clears the byte as a whole)
    };
    sead::FixedSafeString<64> m_File;      // 0x7C the message file
    s32 m_BeginNumber;                     // 0xC8 the number at the begin of the talk
    s32 m_LastNumber;                      // 0xCC the number of the last jump
    s32 m_Number;                          // 0xD0 the requested number (negative: none)
    s32 m_PageNumbers[PAGE_NUM];           // 0xD4 the jump after each page (below 1: none)
    u32 m_PageIndex;                       // 0xE8 the pages so far
    s32 m_Choice;                          // 0xEC the cursor of the last choice
    s32 m_ChoiceNumbers[CHOICE_NUM];       // 0xF0 the jump after each choice (below 1: none)
    SvFgName m_Item;                       // 0x100 the item of the message (tags 4/19, 4/20 and the word 2C0)
    s32 m_Value;                           // 0x104 the number of the message (GetNumber, index 0)
    u8 m_Fanfare;                          // 0x108 Fanfare
};
ASSERT_SIZE(PlayerSimpleMessage, 0x10C);
ASSERT_OFFSET(PlayerSimpleMessage, m_File, 0x7C);
ASSERT_OFFSET(PlayerSimpleMessage, m_BeginNumber, 0xC8);
ASSERT_OFFSET(PlayerSimpleMessage, m_PageIndex, 0xE8);
ASSERT_OFFSET(PlayerSimpleMessage, m_Item, 0x100);
ASSERT_OFFSET(PlayerSimpleMessage, m_Fanfare, 0x108);

inline s32 PlayerSimpleMessage::GetBeginNumber() const
{
    return m_IsActive ? m_BeginNumber : -1;
}

inline bool PlayerSimpleMessage::IsActive() const
{
    return m_IsActive;
}

inline bool PlayerSimpleMessage::CanRequest() const
{
    return !m_IsActive && m_Number < 0;
}

// (ModuleOutdoor +0x0331E4, through the import thunk of static.crs; meaning unknown)
void Func150150(); // 0x00150150
