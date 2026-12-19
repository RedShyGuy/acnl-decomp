#pragma once

#include "decomp.h"

struct SvNpc;

// (game code of the villager manager 0x0051CCF4.., not decompiled yet; names are ours)
// The feeling of a villager and how long it lasts. The kinds show their animations (HumanAnimName NPC_*_WAIT_1 /
// NPC_*_WALK_1, MR_ASERU_2) and the effects of AcNpcNml::FeelingCtrl. In the network every villager has no feeling.
struct NpcFeeling
{
    enum Kind : u8
    {
        KIND_NORMAL = 0,
        KIND_HAPPY = 1,     // PARTICLE_CG_MP_UKI_L/_R
        KIND_ANGRY = 2,     // PARTICLE_CG_MP_NPUN, SE_ACT_FEEL_MAD
        KIND_SAD = 3,       // PARTICLE_CG_MP_NSAD, SE_ACT_FEEL_SAD
        KIND_UNKNOWN_4 = 4, // (the animations of KIND_SAD without an effect)
        KIND_WORRY = 5,     // PARTICLE_CG_MP_MU, SE_ACT_FEEL_MU
        KIND_ASERU = 6,     // (in a hurry) PARTICLE_CG_MP_ASE, SE_MR_13_ASERU_LV
        KIND_NUM = 7,       // none
    };

    NpcFeeling(); // 0x0051E6A8
    // the kind for frames (frames / 30 seconds from now; the same kind keeps its end), keep: the kind stays after the
    // end (Update)
    void Set(u32 kind, u16 frames, s8 keep); // 0x0051E464
    // the feeling of other (the kind 0 in the network)
    void Set(const NpcFeeling& other); // 0x0051E530
    // the kind ends at m_EndTime unless m_Keep
    void Update(); // 0x0051E60C
    // the kind ends when the date of the game reached m_EndTime (also with m_Keep; name is ours)
    void UpdateEnd(); // 0x0051E408
    void Clear(); // 0x0051E674
    // KIND_NUM without an end
    void Reset(); // 0x0051E690
    // the kind (KIND_NORMAL in the network)
    u8 GetKind() const; // 0x00318A40

    s64 m_EndTime; // 0x0 time::ToTime
    u8 m_Kind;     // 0x8 Kind
    u16 m_Frames;  // 0xA
    s8 m_Keep;     // 0xC
    u8 _D[3];      // (explicit: ARMCC does not put members of derived classes into the tail padding)
};
ASSERT_SIZE(NpcFeeling, 0x10);

// (game code of the villager manager, not decompiled yet; names are ours) the record of a villager on the field
// (10 at 0x00A83C58, 80 bytes each)
struct NpcNmlRecord
{
    // a counter of 0..32 (meaning unknown; the talk changes it)
    struct Counter
    {
        void Clear(); // 0x0051FC08
        void Add(s32 delta); // 0x0051FC14
        void Halve(); // 0x0051FC38

        u8 value; // 0x0
    };

    u8 _0;
    u8 unk_0x1;          // 0x01 (bit 7: set by AcNpcNml::TalkRcpt::OnBranch, branch 79 (tarantula/scorpion))
    u8 _2;
    u8 unk_0x3;          // 0x03 (bit 2: the villager of a dream town has talked to the player; TalkRcpt::vf_0x104)
    u8 _4[0x1C - 4];
    u8 stage;            // 0x1C stage::Name of the villager (AcNpcNml::Draw)
    u8 prevStage;        // 0x1D the stage before (BsNpcMgr::Initialize moves stage here; stage::NAME_NONE: none)
    u8 bits1E;           // 0x1E (bits 0..3: a count up to 11 (AcNpcNml::Func6321E0); bits 4/5 tested)
    u8 bits1F;           // 0x1F (bits 3..5: a value below 5)
    u32 unk_0x20;        // 0x20 (bits 13..14 tested by BsNpcMgr)
    u8 unk_0x24;         // 0x24 (a topic 0..32 of the talk, 33: none; AcNpcNml::TalkRcpt::BranchApproach)
    u8 _25[0x28 - 0x25];
    NpcFeeling feeling;  // 0x28 the lasting feeling of the villager (AcNpcNml's destructor clears m_Keep)
    Counter counter;     // 0x38
    u8 _39[0x44 - 0x39];
    u32 unk_0x44;        // 0x44 (bit 5: BsSvDemo cannot save)
    u8 _48[0x4C - 0x48];
    s8 unk_0x4C;         // 0x4C (AcNpcNml::TalkRcpt::Func6466D4)
    u8 unk_0x4D;         // 0x4D (a kind 0..6: AcNpcNml::TalkRcpt::Func6466D4)
    u8 unk_0x4E;         // 0x4E (copied by NpcNetShareInfo)
    u8 unk_0x4F;         // 0x4F (copied by NpcNetShareInfo)

    // unk_0x24 becomes 33 (no topic; name is ours)
    void ClearTopic(); // 0x0051E9F8

    // (the bits at +0x1E: the count in bits 0..3, bit 7, bit 8 and bit 10; names after the address)
    static void Func1AF1BC(u8* bits, u32 count); // 0x001AF1BC
    static void Func1AF204(u8* bits, bool on); // 0x001AF204
    static void Func1AF1D4(u8* bits, bool on); // 0x001AF1D4
    static void Func1AF1EC(u8* bits, bool on); // 0x001AF1EC
    // (a bit of the bit set at +0; name after the address)
    static void Func309828(void* bits, u32 bit, bool on); // 0x00309828
    void ClearNpcNmlRecordFlag(u32 bit); // 0x0030E8F8
    // a bit (0..28) of the bit set at the start of the record (NpcNmlRecord::Func309828 sets it)
    bool IsNpcNmlRecordBit(u32 bit) const; // 0x0030E8C4
    // the bit of unk_0x44 of a record of a villager on the field
    bool IsNpcNmlRecordUnk44Bit(u32 bit) const; // 0x00309A00
    // a bit of unk_0x44 of the record is set / cleared
    void SetNpcNmlRecordFlag(u32 bit); // 0x0030E8E4

};
ASSERT_SIZE(NpcNmlRecord, 0x50);

