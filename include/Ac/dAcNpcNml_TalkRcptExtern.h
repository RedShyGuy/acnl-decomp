#pragma once

#include "decomp.h"
#include "Sv/dSvFgName.h"
#include "script/dItemFilters.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadTickTime.h"

class AcNpc;
class SearchCandCore;
struct SvFgNameSet;
struct SvNpc;
struct SvNpcHomeHistory;
struct SvNpcHomeHistoryFlags;
struct SvNpcDataUnk1744C;
struct SvNpcDataUnk1744CUnk0;
struct SvPersonalId;
struct SvPlayer;
struct SvPlayerUnk8D4C;
struct SvPlayerUnk8D5C;
struct SvPlayerUnk8E08;
namespace nn {
namespace fnd {
struct DateTimeParameters;
} // namespace fnd
} // namespace nn
namespace libms {
class FlowNodeBranch;
} // namespace libms
namespace sead {
template <typename T>
class SafeStringBase;
} // namespace sead
namespace script {
struct TalkAttribute;
} // namespace script
struct SvPlayerUnk8DFA;
struct Bits64;
struct SvNpcDataUnk173A4;
struct VillagerEntry;
struct SvNpcRef;
struct SvPlayerUnk8D6C;
struct SvPlayerUnk8D84;
struct SvNpcDataUnk173F0;
struct SvDate;
struct SvNpcDataUnk172F8;
class NpcModel;
struct SvPlayerInventory;
struct SvMail;
struct SvPlayerData;
struct SvNpcDataUnk1764E;
struct SvTime;
class AcNpcNml;

// (game code, not decompiled yet) the functions and globals the talk of the villagers (AcNpcNml::TalkRcpt)
// uses; names are ours (FuncXXXXXX: the purpose is not known yet)

// (the inventory filters of the event 17 by the name of the flow: script/dItemFilters.h)

// the pocket slots the menu of the event 16 (menu 36) disables (BsMenuMgr::s_DisabledPocketSlots)
u16 Func757270(SvNpcDataUnk1744C* data, SvPlayer* player, SvNpc* npc); // 0x00757270
// (the bit fields of the record of the player at the villager by their index)
void Func1E0224(SvNpcHomeHistoryFlags* flags, u32 index, bool on); // 0x001E0224
void Func1DFF60(SvNpcHomeHistoryFlags* flags, u32 index, u32 value); // 0x001DFF60
s32 Func70FBA8(SvNpcHomeHistoryFlags* flags, u32* index, const libms::FlowNodeBranch& node); // 0x0070FBA8
// (the bits of NpcNmlRecord at +0x1E by their index)
void Func1AF21C(u8* bits, u32 index, bool on); // 0x001AF21C
// (Thumb) tests of the villager
bool Func119FE4(const SvNpc* npc); // 0x00119FE4
bool Func11B260(SvNpc* npc, s32 value); // 0x0011B260
// (Thumb) the index of the villager in npcs (-1: none)
s32 Func11954C(SvNpc* npcs, const SvNpc* npc, SvPlayer* player); // 0x0011954C
// (Thumb) the number of something of the villagers (shown in "_FreeD_Moving")
s32 Func119320(void* npcs); // 0x00119320

// the state of a reaction of the villager (the result is the case of the branch 99 of NNPC_Re)
s32 Func760CCC(AcNpc* npc, s32* value); // 0x00760CCC
void Func5BAB68(SvNpcDataUnk1744CUnk0* data); // 0x005BAB68
void Func5BB450(SvNpcDataUnk1744CUnk0* data); // 0x005BB450
// the requests Q01/Q02 of the villager are kept for the player
void Func5BDB70(SvPlayerUnk8D4C* data, u8 kind, u32 value, s32 villager); // 0x005BDB70
void Func5BDDB8(SvPlayerUnk8D5C* data, u8 kind, const SvFgName& item, s32 villager); // 0x005BDDB8

// (the file of the message of the villager is noted for the personality)
void Func51D420(u32 personality, const sead::SafeStringBase<char>* file, s32 message); // 0x0051D420


// (the Christmas event)
bool Func76EFB0(const SvPlayer* player); // 0x0076EFB0

// (name is ours) a time the talk of the villagers keeps (in .bss; the static initializer 0x00787A90 builds it)
struct NpcNmlTalkTime
{
    // the minutes since the time
    s64 Func76778C() const; // 0x0076778C

    u8 unk_0x0; // 0x0 (7)
    u8 unk_0x1; // 0x1
    u8 unk_0x2; // 0x2
    u8 _3[5];
    sead::TickTime tick; // 0x8
};

// (name is ours) the file of the last message of the approach of a villager and its personality (read by the text
// callback SelectTextNotLastTopic)
struct NpcNmlMessage
{
    NpcNmlMessage() : personality(8) {}

    sead::FixedSafeString<32> file; // 0x00
    u8 personality;                 // 0x2C (Func2FE510 of the villager; 8: none)
};
extern NpcNmlMessage g_NpcNmlMessage;
extern NpcNmlTalkTime g_NpcNmlTalkTime;
// (name is ours) the string lists of the signatures of the petition (Q12) by the personality
extern const char* g_NpcNmlSignatureFiles[8];

// the index of the player a villager knows (-1: none; meaning unknown)
s32 Func5201B0(s32 villager); // 0x005201B0
s32 Func51E268(s32 villager); // 0x0051E268
// (a value of the system 0x0051Dxxx)
s32 Func51DE28(); // 0x0051DE28
// the personality of the petition (SvPlayer::unk_0x8E08; also BsMenuSignList)
u32 Func75817C(const SvPlayerUnk8E08* data); // 0x0075817C
// bit 3 of byte 0x1F of the entry of a villager (NULL: false)
// a value of the villager other for the villager npc (0 if one is NULL; Func520078)
u32 Func51D96C(const SvNpc* npc, const SvNpc* other); // 0x0051D96C
// (writes up to +0xB4 of data: SvPlayerUnk8E08 is longer than 0xC bytes)
void Func5BD9F4(SvPlayerUnk8E08* data, SvPlayer* player, AcNpcNml* npc); // 0x005BD9F4
// the value of a topic of the table 0x0089036C (both read the table)
void Func5BA114(s32* value, u32 topic); // 0x005BA114
// the index of a villager in the town for a topic of the table 0x0089036C
s32 Func5BE704(u32 topic, AcNpcNml* npc); // 0x005BE704
// SvNpcData::unk_0x173A4 (Func30B848 14/15) or unk_0x173CA (16/17) for the villager (host only; else NULL)
SvNpcDataUnk173A4* Func119010(SvNpc* npcs, AcNpcNml* npc); // 0x00119010 (Thumb)
// the bits of the fruits (bit i: s_Q02Fruits[i] of part B) found by a walk with the callback 0x00106178
void Func114AF8(u8* fruits); // 0x00114AF8 (Thumb)
// the request has expired at the date (NULL: the current date)
bool Func7578D8(const SvPlayerUnk8D5C* request, const nn::fnd::DateTimeParameters* date); // 0x007578D8
// the time capsule of the villager from the player (index for Func5BBD70: player * 2 + slot; -1: none)
u32 Func7577F4(SvNpcDataUnk1744C* capsules, const SvNpc* npc, SvPlayer* player); // 0x007577F4
// (a test of the date of unk_0x8DFA of the player against the current date; meaning unknown)
bool Func7579F0(const SvPlayerUnk8DFA* data); // 0x007579F0
// (meaning unknown) a value 0..2 of an item (BranchQ05Give: the kinds of the request of unk_0x8D6C)
u32 Func3054B8(const SvFgName* item); // 0x003054B8
// (Thumb) the item can go into the room of the villager (NNPC_Q05_Give; the value is kept in m_Work.q05.state)
u8 Func11B008(SvNpc* npc, const SvFgName* item); // 0x0011B008
// (Thumb) the item of the room layout of the villager at the index / another item of it at the index
SvFgName Func30B5A8(SvNpc* npc, s32 index); // 0x0030B5A8
SvFgName Func31082C(SvNpc* npc, s32 index); // 0x0031082C
// (meaning unknown) a test of an item
bool Func31B2A0(const SvFgName* item); // 0x0031B2A0
// (netgame, not decompiled yet) the sub-packet 21 of PACKET_UNKNOWN_65 with a value to target (in a multiplayer game;
// NNPC_Ev_Xmas: the index of the villager that got a present)
void Func7D245C(s32 target, const u8* value); // 0x007D245C
// (the item models in the room; the object 0x009C8AD4 of fgobj_Extern.h, layer = 1 for the item indices from 12; names
// after the addresses)
// (EventQ05Give at its end: calls 0x0051F47C with the villager manager 0x00A83B90 (records at +200); name after the address)
void Func51DFAC(); // 0x0051DFAC

// (TalkRcpt::vf_0x104; names after the addresses)
// the villager of the town with the id (Thumb; NULL: none)
SvNpc* Func119114(SvNpc* npcs, u16 villagerId); // 0x00119114 (Thumb)
// the villager id is in the list 0x0095D250 (Thumb)
bool Func10E35C(u16 villagerId); // 0x0010E35C (Thumb)
// the bit of the villager id (< 399) in the bits at +0x8D3C of the player
bool Func76EA14(const SvPlayer* player, u16 villagerId); // 0x0076EA14
// a bit in [first, end) of the bits is set (Thumb)
bool Func11B5BC(const Bits64* bits, s32 first, s32 end); // 0x0011B5BC (Thumb)
// a float of the object 0x00976408 (the time capsule flow: compared with 0.5)
f32 Func5666E4(); // 0x005666E4

// (NNPC_Q08/Q09_Req, BranchQ08Q09Req: the appointment with the villager at hour:minute; topic = NpcNmlRecord::unk_0x24,
// data = SvNpcData::unk_0x173A4 for the topic 14, otherwise unk_0x173CA; name after the address)
void Func5BDF5C(SvNpcDataUnk173A4* data, u8 topic, const SvPersonalId* player, s32 villagerIndex, u8 hour, u8 minute,
                const nn::fnd::DateTimeParameters* now); // 0x005BDF5C

// (Thumb) bits of the villager entry (meaning unknown)
bool Func1127A6(const VillagerEntry* entry); // 0x001127A6
bool Func112798(const VillagerEntry* entry); // 0x00112798
bool Func1127B2(const VillagerEntry* entry); // 0x001127B2 (Thumb)

// &SvGetCurrentPlayer()->unk_0x8D84
SvPlayerUnk8D84* Func51D0E8(); // 0x0051D0E8
// (unk_0x8 of the data against the table 0x0089036C; the value in out, true if found)
bool Func757984(const SvPlayerUnk8D84* data, s32* out); // 0x00757984
// a random item of a kind (0..14; kind 0 uses the record and the villager)
SvFgName Func5BB4D0(u32 kind, const SvNpcHomeHistory* history, u32 villagerId); // 0x005BB4D0
// a random interior item (furniture, wallpaper, carpet, the wall furniture and the groups 9/28) that the player of the
// record has not unlocked (none left: one of the current player, at least 2000 bells), without the items of the record
// (history NULL: of all of them)
SvFgName PickInteriorItemForHistory(const SvNpcHomeHistory* history); // 0x0017676C
bool Func7583DC(SvPlayerUnk8E08* data, AcNpc* npc); // 0x007583DC
bool Func758230(SvPlayerUnk8E08* data, AcNpc* npc); // 0x00758230
void Func5BDA70(SvPlayerUnk8E08* data, AcNpc* npc); // 0x005BDA70
// 6 for unk_0x8 20, 21 and 22, else 4
s32 Func758020(const SvPlayerUnk8E08* data); // 0x00758020
// the gender of the villager by its personality: 0 male (0..3, or 8 and more), 1 female (4..7)
u32 GetNpcGender(const SvNpcRef* npc); // 0x0030E3B4
// (Thumb) a test of the villager and the player
bool Func11A60C(const SvNpc* npc, const SvPlayer* player); // 0x0011A60C
// the index of a public works project in the table 0x0088EA4D (0: none)
u8 Func5CAEE0(u8 pwp); // 0x005CAEE0
bool Func6CB870(); // 0x006CB870
// unk_0x8D4C / unk_0x8D6C of the player if it is about the villager, else NULL
SvPlayerUnk8D4C* Func76EC30(SvPlayer* player, SvNpc* npc); // 0x0076EC30
SvPlayerUnk8D6C* Func76ED18(SvPlayer* player, SvNpc* npc); // 0x0076ED18
// (Thumb) the item is one of the 8 items
bool Func11B480(const SvFgName* items, const SvFgName* item); // 0x0011B480
// (Thumb) clears a bit of the records of the villagers
void Func110DD4(SvNpc* npcs); // 0x00110DD4
// the number of the entries of unk_0x56 below 10
u32 Func757BEC(const SvNpcDataUnk173F0* data); // 0x00757BEC
// (Thumb) the step (0..) of unk_0xB9_1 of the record by the table 0x0088FC68
u32 Func11B3EC(const SvNpcHomeHistory* history); // 0x0011B3EC
// (Thumb) the place (x, z, orientation) of the item index (12..15) of the room of the villager
bool Func11AC64(const SvNpc* npc, s32* x, s32* z, s32* kind, u32 index, bool flag); // 0x0011AC64
// sets the bit (0..5) of the flags at +0x75
void Func5BEC50(SvPlayerUnk8D84* data, u32 bit); // 0x005BEC50
// the days (unit 1) between the date and today
s32 Func758C90(const SvDate* date, const nn::fnd::DateTimeParameters* today, u32 unit); // 0x00758C90
// (Thumb) a test of the villager and the person (BranchApproach, NNPC_Approach 1)
bool Func11AFA0(const SvNpc* npc, const SvPersonalId* person); // 0x0011AFA0
// (Thumb) a person the villager knows that is not the given one (NULL: none; BranchApproach, NNPC_Approach 5)
const SvPersonalId* Func11ABE0(const SvNpc* npc, const SvPersonalId* person); // 0x0011ABE0
// a topic (0..32) of the villager of the index (33: none)
u32 Func5BE63C(u32 villagerIndex); // 0x005BE63C
// the index (0..11; 12: none) of the first entry of the table 0x0089036C greater than the value
u32 Func5BE604(u32 value); // 0x005BE604
bool Func5BD720(SvPlayer* player); // 0x005BD720
// the person is set into the time capsule (BranchQ03GiveC when the pockets are full)
void Func5BA178(SvNpcDataUnk1744CUnk0* capsule, const SvPersonalId* person); // 0x005BA178
// 0, 1 or 2 by the two villagers (BranchQ06BCloth)
s32 Func51D814(SvNpcRef* a, SvNpcRef* b); // 0x0051D814
// sets the bit (0..4) of the flags at +0x74
void Func5BEC34(SvPlayerUnk8D84* data, u32 bit); // 0x005BEC34
// a value of the item (compared with VillagerEntry::fashionLooks)
u32 Func769284(const SvFgName* item); // 0x00769284
// (BranchQ11After) tests and values of unk_0x172F8 of the villagers for the person
bool Func757D4C(const SvNpcDataUnk172F8* data, const SvPersonalId* person); // 0x00757D4C
bool Func757EB8(const SvNpcDataUnk172F8* data, const SvPersonalId* person); // 0x00757EB8
bool Func757E54(const SvNpcDataUnk172F8* data, const SvPersonalId* person); // 0x00757E54
const SvPersonalId* Func757DD0(const SvNpcDataUnk172F8* data, const SvPersonalId* person); // 0x00757DD0
SvFgName Func757F08(const SvNpcDataUnk172F8* data, const SvPersonalId* person); // 0x00757F08
// (Thumb) the villager is moving out (EventReMoveout)
void Func113480(SvNpc* npc); // 0x00113480
// sends a packet of the talk to the target (EventReMoveout: the villager index)
void Func7D2150(s32 target, u8* packet); // 0x007D2150
// the index (-1: none) of the letter of the time capsule in the letters of the player (FlowEndQ03Give)
s32 Func75713C(SvNpcDataUnk1744CUnk0* capsule, SvPlayer* player); // 0x0075713C
// (FlowEndQ11Sick) the person in unk_0x172F8 of the villagers
void Func27A930(SvNpcDataUnk172F8* data, const SvPersonalId* person); // 0x0027A930
// (BranchQ06AReport) a value by the flags at +0x75: 0 with bit 2, else 2 with bit 0, else 1
u32 Func758964(const SvPlayerUnk8D84* data); // 0x00758964
// (BranchQ06AReport) a value by the flags at +0x75: 0 with bit 2, else 1 with bit 5, else 2 with bit 3, else 0
u32 Func758984(const SvPlayerUnk8D84* data); // 0x00758984
// (Thumb) the first record of the villager (SvNpc::home) with a valid person and bit 5 of unk_0xBC_0 (set by
// EventReMoveout; NULL: none)
SvNpcHomeHistory* Func11A7AC(SvNpc* npc); // 0x0011A7AC
// (meaning unknown) the s8 at 0x009545F0
s8 Func1ADB70(); // 0x001ADB70
// the entry of the villager id exists and its low four bits of VillagerEntry::kinds are 0 or 1
bool Func62D6EC(u16 villagerId); // 0x0062D6EC
// a value (0..12) of the parameters of the item (byte 23, the high four bits; EventEvXmasHint)
u32 Func76C268(const SvFgName* item); // 0x0076C268
// (Thumb) the number of the items unk_0x8D6..unk_0x8E2 of the villager that are not empty / the item of an index (0..3; else
// NULL)
s32 Func11A1B8(const SvNpc* npc); // 0x0011A1B8
SvFgName* Func119910(SvNpc* npc, s32 index); // 0x00119910
// the time capsule of the index (capsules[index / 2].unk_0x0[index % 2]; index >= 8: capsules)
SvNpcDataUnk1744CUnk0* Func31954C(SvNpcDataUnk1744C* capsules, u32 index); // 0x0031954C
// (name is ours; layout from Func641CF8) the data of the tool slot of an NPC model in its ToolBank
struct NpcToolSlotData
{
    u8 unk_0x0[0x24];
    u8 unk_0x24; // bit 0 selects the entry
    u8 unk_0x25[0x17];
    struct Entry
    {
        SvFgName item;
        u8 unk_0x4[0xC];
    } entries[2]; // 0x3C
};
// the data of the tool slot of the model (NULL: none; meaning unknown)
NpcToolSlotData* Func767B38(NpcModel* model); // 0x00767B38
// (BranchEvCarnival) the feather a villager gives for the given one: a feather after a value of the town (0x0095488C +0x9B)
// unless it is the given one, else a random other one (name is ours)
u16 PickCarnivalFeather(const SvFgName* given); // 0x0024FBDC
// (Func642BBC) a list of up to 48 items (0x00A83B90 +0x7F4: the number, 0x00A84288: the items): the number / the item of
// the index (the first one for an index out of range; meaning unknown)
s32 Func51DA80(); // 0x0051DA80
const SvFgName* Func51DF94(s32 index); // 0x0051DF94
// (Func642BBC) a value for the item by the personality and the kind (0: none; meaning unknown)
s32 Func5363CC(const SvFgName* item, u32 personality, u8 kind); // 0x005363CC
// (BranchEvCountdown; the host only) a flag of the villager of the index in the town (0x00A83C58 + index * 0x50 +0x4F;
// meaning unknown)
bool Func51D9D8(s32 villager); // 0x0051D9D8
// (Thumb; Func643F08) a test of the entry of a villager for an item index of its room (meaning unknown)
bool Func310588(const VillagerEntry* entry, s32 index); // 0x00310588

// (game code, not decompiled yet; names after the addresses; all read by Func63E9A8 for the choices of a talk)
// the inventory holds the item (the third argument is 2 there; meaning unknown)
bool Func72513C(const SvPlayerInventory* inventory, const SvFgName* item, u32 value); // 0x0072513C
// tests of the request records of the player (meaning unknown)
bool Func758478(const SvPlayerUnk8D4C* data); // 0x00758478
bool Func7589AC(const SvPlayerUnk8D84* data); // 0x007589AC
bool Func758044(const SvPlayerUnk8E08* data, AcNpc* npc); // 0x00758044
bool Func758108(const SvPlayerUnk8E08* data, AcNpc* npc); // 0x00758108
bool Func758700(const SvNpcDataUnk173A4* data); // 0x00758700
// tests of the time capsule records (meaning unknown)
bool Func7571C8(const SvNpcDataUnk1744CUnk0* capsule); // 0x007571C8
bool Func318FB4(const SvNpcDataUnk1744CUnk0* capsule); // 0x00318FB4
SvNpcDataUnk1744CUnk0* Func318ED4(SvNpcDataUnk1744C* capsules, const SvNpc* npc, SvPlayer* player); // 0x00318ED4

// (name is ours) values of the talk of the villagers that the text callbacks of the game (0x00169xxx..0x00180xxx) read;
// the meanings are unknown (in .data)
struct NpcNmlTalkValues
{
    u8 unk_0x0;   // 0x00 (1)
    u8 race;      // 0x01 the race of the villager for SelectTextFreeFNewyear (VillagerRace; RACE_NUM)
    u8 unk_0x2;   // 0x02
    u8 unk_0x3;   // 0x03 (1: the villager is at a stage of kind 22, see MessageAiSpot)
    u8 unk_0x4;   // 0x04 (4)
    u8 unk_0x5;   // 0x05
    u16 villagerId; // 0x06 the villager of MessageDreamField for SelectTextDreamField (0xFFFF: none)
    s32 unk_0x8;  // 0x08 (-1)
    s32 unk_0xC;  // 0x0C (-1)
    s32 unk_0x10; // 0x10 (-1)
    s32 unk_0x14; // 0x14
    s32 unk_0x18; // 0x18
    s32 unk_0x1C; // 0x1C (not 0: MessageReQ03 sets the text callback SelectTextReQ03)
    s32 unk_0x20; // 0x20 (-1; 1: MessageReQ08/ReQ09 call Func30B944)
    s32 unk_0x24; // 0x24
    s32 unk_0x28; // 0x28
    s32 unk_0x2C; // 0x2C
};
ASSERT_SIZE(NpcNmlTalkValues, 0x30);
extern NpcNmlTalkValues g_NpcNmlTalkValues;
// the flows of the requests the approach ends with (by AcNpcNml::TalkRcpt::m_Unknown2D0; name is ours)
extern const char* g_NpcNmlRequestFlows[11];

// (name is ours) values of the talk about a room (Func647124) that the text callback SelectTextRoom reads (in .bss; the
// meanings are unknown)
struct NpcNmlRoomValues
{
    s32 unk_0x0; // 0x00 (0: a room of the own house of the player, 1: the house of the villager, 2: another one, 3: none)
    s32 unk_0x4; // 0x04 (PlayerGetActorNum)
    u8 unk_0x8;  // 0x08 (1: a villager visits the villager in its house)
};
extern NpcNmlRoomValues g_NpcNmlRoomValues;
// (name is ours) an item that the talk of the villagers compares (MessageFlowQ06BGive; read by the text callbacks)
extern SvFgName g_NpcNmlTalkItem;

// text callbacks of the game (NpcTalkRecept::TextCallback)
void Func275FF8(SearchCandCore* cand); // 0x00275FF8

void Func30B944(SvNpcDataUnk173A4* data, s32 value); // 0x0030B944
void Func5BE0E4(SvNpcDataUnk173A4* data); // 0x005BE0E4
// a byte-identical copy of GetMailboxLetter 0x002C05F8 (the letter at index, the first one for an index >= 10)
SvMail* Func71E994(SvMail* letters, u32 index); // 0x0071E994
bool Func758858(SvPlayerUnk8D84* data, const SvTime* time); // 0x00758858
bool Func758A84(SvPlayerUnk8D84* data, s32 value); // 0x00758A84
void Func5BE840(SvPlayerUnk8D84* data, AcNpc* npc, u32 value); // 0x005BE840
// (Thumb)
void Func112FB0(SvNpc* npc, s32 value, SvPlayer* player, s32 c); // 0x00112FB0
// (Thumb) the index of the villager of a reference in npcs (-1: none)
s32 Func118CB4(SvNpc* npcs, const SvNpcRef* npc); // 0x00118CB4
// (Thumb; names are ours) the villager of a reference in npcs (NULL: none or not valid) / a villager gets a letter (it
// is kept at SvNpc+0x2210)
SvNpc* FindNpc(SvNpc* npcs, const SvNpcRef* npc); // 0x0010CAD8
void ReceiveLetter(SvNpc* npc, const SvMail* letter); // 0x001127C0
void Func5BE390(SvPlayerUnk8D6C* data, s32 index); // 0x005BE390
// (Thumb) an item of the villager by an index
SvFgName Func310880(SvNpc* npc, s32 index); // 0x00310880
// (Thumb) 0, 1 or 2 for the index
s32 Func11B350(SvNpc* npc, s32 index); // 0x0011B350
// (Thumb)
s32 Func319CC8(SvNpc* npc, s32 index); // 0x00319CC8
// (Thumb) adds the item to a list of 8 items (SvNpcHomeHistory::unk_0x62 / unk_0x82)
void Func11438C(SvFgName* items, const SvFgName* item); // 0x0011438C
// (Thumb)
s32 Func113A28(SvNpc* npc, SvFgName item, s32 value); // 0x00113A28
void Func112728(SvNpc* npc, const SvFgName* item); // 0x00112728
// (meaning unknown) a value of the system 0x0051Dxxx (s8 at 0x00A8439C)
s8 Func51D33C(); // 0x0051D33C
// (Thumb) an index of SvNpc::home for Func1198E8
s32 Func11AF60(SvNpc* npc); // 0x0011AF60
// (Thumb) a record of the villager about a former home or player (SvNpc::home)
SvNpcHomeHistory* Func1198E8(SvNpc* npc, s32 index); // 0x001198E8 (&npc->home[index], NULL for index >= 16)
// the player lives in the town
bool Func2FF70C(SvPlayerData* players, const SvPersonalId* player); // 0x002FF70C
void Func5BC320(SvPlayerUnk8DFA* data); // 0x005BC320
// a slot of the pockets
u32 Func757CD0(SvNpcDataUnk1764E* data); // 0x00757CD0
void Func30C5E4(SvNpcDataUnk1764E* data); // 0x0030C5E4
s32 Func7580A0(SvPlayerUnk8E08* data); // 0x007580A0
// the time capsule of the player (NULL: none; one of the two entries of the player with unk_0x8 >= 33)
SvNpcDataUnk1744CUnk0* Func5BBD14(SvNpcDataUnk1744C* capsules, SvPlayer* player); // 0x005BBD14
// the time capsule index (player * 2 + slot; >= 8: the array itself)
SvNpcDataUnk1744CUnk0* Func5BBD70(SvNpcDataUnk1744C* capsules, u32 index); // 0x005BBD70
// (sets the date of the time capsule and unk_0x8 = 3)
void Func5BAD04(SvNpcDataUnk1744CUnk0* capsule, AcNpc* npc); // 0x005BAD04
void Func5BA488(SvNpcDataUnk1744CUnk0* capsule, SvPlayer* player); // 0x005BA488
// clears letters[index]
void Func2C0608(SvMail* letters, u32 index); // 0x002C0608
// (Thumb) bytes 6 and 7 of the entry of a villager (0: no entry)
u8 Func112FF6(const VillagerEntry* entry); // 0x00112FF6
u8 Func112FFE(const VillagerEntry* entry); // 0x00112FFE
// (values of an item, compared with Func112FF6 / Func112FFE of the villager)
u32 Func7699C0(const SvFgName* item); // 0x007699C0
bool Func769EA8(const SvFgName* item, u32 value); // 0x00769EA8
bool Func76BFD8(const SvFgName* item); // 0x0076BFD8
// sends packet 4 {the id of unk_0xC, value} and sets unk_0x9 (1: value != 0, else 2)
void Func5BE220(SvPlayerUnk8D6C* data, u32 value); // 0x005BE220
// (Thumb) items of the room of the villager
void Func11262C(SvNpc* npc, const SvFgName* item); // 0x0011262C
void Func112D48(SvNpc* npc, s32 index, const SvFgName* item, s32 value); // 0x00112D48
void Func1138BC(SvNpc* npc, s32 index); // 0x001138BC
// the entry of a personality (0..7) in the table 0x00A84108 (48 bytes each; starts with a string of its talk files)
// the file of the last talk of a personality (8 entries at 0x00A84108; names are ours)
struct NpcNmlTalkFile
{
    sead::FixedSafeString<32> name; // 0x00
    s32 index;                      // 0x2C the topic of the file (FreeB_Obj: the structure topic + 1)
};
NpcNmlTalkFile* Func51D36C(u32 personality); // 0x0051D36C
// (a date of a record and a value; meaning unknown)
bool Func300174(const SvDate* date, s32 value); // 0x00300174
// (Thumb) a letter of the player to the villager (NULL: none)
SvMail* Func113840(SvNpc* npc, SvPlayer* player); // 0x00113840
// (Thumb) the villager of SvNpcData::unk_0x19766 (npcs: SvNpcData::npcs; NULL: none)
SvNpc* Func10EEE8(SvNpc* npcs); // 0x0010EEE8
// (Thumb; meaning unknown, 0 or not)
s32 Func30AA74(SvNpc* npc); // 0x0030AA74
void Func5BD414(SvNpcDataUnk172F8* data, const SvPersonalId* player); // 0x005BD414
// the number of items of a villager / the item at index (Thumb; names are ours)
s32 Func119928(SvNpc* npc); // 0x00119928
SvFgName* Func113D14(SvNpc* npc, s32 index); // 0x00113D14
// the topic of a structure for a personality (-1: none; table 0x0088EBB2 [structure][personality])
s32 Func5CAEBC(u32 personality, u32 structure); // 0x005CAEBC
// the public works project that is being built (BsMenuMapBase)
bool Func314A50(void* project); // 0x00314A50
// (meaning unknown; removes the topic 22 of NNPC_FreeB when false)
bool Func6CC55C(); // 0x006CC55C
// (Thumb; name is ours) the race of the entry (VillagerEntry::race; 0 without an entry)
u8 GetRaceOfEntry(const VillagerEntry* entry); // 0x00113A00 (Thumb)
// (Thumb) fashionLooks[0] of the entry (0 without an entry)
u8 Func112E0C(const VillagerEntry* entry); // 0x00112E0C (Thumb)

// how two villagers of the town get along: 0 (Func520078 200 or more), 1 (61..199), 2 (less, or one is missing)
u32 Func51D838(s32 villagerA, s32 villagerB); // 0x0051D838

// (Thumb) the letter of a villager to the player of an index (letter[index], NULL for index >= 4)
SvMail* Func11A068(SvNpc* npc, u32 playerIndex); // 0x0011A068
// the sender of a letter when it is a player (sender.kind 1, 3 or 6), else NULL
const SvPersonalId* Func311C40(const SvMail* mail); // 0x00311C40
// (Thumb) the band 0..5 of a value by the six limits of the table 0x0088FC68
u8 Func1141BC(u32 value); // 0x001141BC

// (Thumb) the first request of the bits of Func30E90C (the index of the lowest set bit of the request bits; Func644AA0)
u32 Func11B58E(const Bits64* bits); // 0x0011B58E (Thumb)
// the index of a time capsule in the capsules of a player (Func644AA0 passes it to Func6410CC)
u32 Func757774(SvNpcDataUnk1744C* capsules, const SvNpcDataUnk1744CUnk0* capsule); // 0x00757774

// (BranchApproach and its tests Func761758..Func762ACC; names after the addresses, meanings unknown)
// the number of something (Func761758: at most 9)
u32 Func5BC218(); // 0x005BC218
// a test of the appointment data (Func761A88)
bool Func3097CC(const SvNpcDataUnk173A4* data); // 0x003097CC
// (Thumb) a test of a villager of the town (Func761A88 counts them)
bool Func11A6F0(const void* npc); // 0x0011A6F0 (Thumb)
// a test of two villagers of the town and a third one (Func761D7C)
bool Func51D530(s32 villager, s32 other, s32 self); // 0x0051D530
// the time capsule of the villager for the player exists (Func318ED4 is not NULL)
bool Func757254(SvNpcDataUnk1744C* capsules, AcNpcNml* npc, SvPlayer* player); // 0x00757254
// a test of the time capsules for the player (Func762990)
bool Func75739C(SvNpcDataUnk1744C* capsules, SvPlayer* player); // 0x0075739C

// The text callbacks / text filters of the villager talk and the helpers of the approach C (dAcNpcNml_TextCallbacks.cpp;
// all names are ours). The callbacks pick the candidates among the texts of the message file (indices of its texts).
// MessageReQ03: the text g_NpcNmlTalkValues.unk_0x1C
void SelectTextReQ03(SearchCandCore* cand); // 0x00169B5C
// MessageAiSpot: text 0 and one of the stage (Main Street, Club LOL, the four galleries of the museum, the stores, the
// Emporium with g_NpcNmlTalkValues.unk_0x3 or not, the Able Sisters)
void SelectTextAiSpot(SearchCandCore* cand); // 0x0016C52C
// NNPC_Re7days: texts 0..2 when g_NpcNmlTalkValues.unk_0x18 is more than 7, else 3..5
void SelectTextRe7days(SearchCandCore* cand); // 0x0016E198
// NNPC_Re_Sitting: the text g_NpcNmlTalkValues.unk_0x24 (0 for 3 and more)
void SelectTextReSitting(SearchCandCore* cand); // 0x0016E208
// the last talk topic of the personality of the last approach (g_NpcNmlMessage) is no candidate unless it is the last one
void SelectTextNotLastTopic(SearchCandCore* cand); // 0x001702F0
// NNPC_Re30days: text 0 after more than 365 (g_NpcNmlTalkValues.unk_0x18), else the remaining ones of 1..3 after more
// than 30, else of 4..6
void SelectTextRe30days(SearchCandCore* cand); // 0x00170548
// NNPC_Sp_Museum: the text g_NpcNmlTalkValues.unk_0x2
void SelectTextSpMuseum(SearchCandCore* cand); // 0x00170650
// the talk about a room (Func647124; g_NpcNmlRoomValues): the remaining texts 0..4 (own house of the player), 8..10 (a
// villager visits), 14..16 (2..4 players), 5..7 (the house of the villager) or 11..13 (another house); then like
// SelectTextNotLastTopic
void SelectTextRoom(SearchCandCore* cand); // 0x00171D78
// NNPC_DreamField: text 0, 1..3 by the villager g_NpcNmlTalkValues.villagerId, 11 and 4..10 by the house (Func717120) of
// the player Func71AD8C, 19 and 12..18 by the house of the player g_NpcNmlTalkValues.unk_0x4
void SelectTextDreamField(SearchCandCore* cand); // 0x0017485C
// NNPC_Free_F_Newyear: one of the texts 0..8 when the race of the villager (g_NpcNmlTalkValues.race) is the animal of
// the year (time::GetZodiac; "this new year is gonna be my year"), else none
void SelectTextFreeFNewyear(SearchCandCore* cand); // 0x00178AF8
// the texts g_NpcNmlTalkValues.unk_0xC..unk_0x10 (the first talks after the villager moved in, ApDMoving, ApDFortune,
// EvFireworks)
bool IsTextInRange(const script::TalkAttribute* attribute, s32 index); // 0x0016C860
// the text g_NpcNmlTalkValues.unk_0x20 (the value of Func760CCC, BranchRe)
bool IsTextOfReactionValue(const script::TalkAttribute* attribute, s32 index); // 0x00179C7C
// the items of both lists of the record (unk_0x62 / unk_0x82) leave the set unless they are its last one (then false);
// true when the set still has items (history may be NULL)
bool RemoveHistoryItems(SvFgNameSet* set, const SvNpcHomeHistory* history); // 0x0016C36C
// the item of the approach C (Func637350): with isFromPockets a random item of the pockets of the player (default
// appearance, usual; fish/insects/furniture without a pending request of that kind (Func76EC30/Func76ED18), walls,
// carpets, tops without Func3107F4, diving fish, fossils, ores; none of the record), its slot into slotOut (may be
// NULL); else one of the four items of the villager (Func119910) or else tops/furniture/carpets/walls, without the
// items of the record and notItem
SvFgName PickApproachCItem(SvNpc* npc, const SvNpcHomeHistory* history, bool isFromPockets, const SvFgName* notItem,
                           u8* slotOut); // 0x001711A8

// the words STR_Common STR_COMMON_GHOST.. of the villagers (GetWord2AC; names after the texts)
enum MonsterWord : u8 {
    MONSTER_WORD_GHOST = 0,
    MONSTER_WORD_MONSTER = 1,
    MONSTER_WORD_BUG = 2,
    MONSTER_WORD_WEREWOLF = 3,
    MONSTER_WORD_MUMMY = 4,
    MONSTER_WORD_SKELETON = 5,
    MONSTER_WORD_NUM = 6, // none (no personality or race)
};
// the monster word of a villager by its race and personality (tables 0x009546AC / 0x008810CC)
u32 GetMonsterWord(const SvNpc* npc); // 0x00175438
// the Halloween masks of the monster words (by MonsterWord; dAcNpcNml_TextCallbacksTables.cpp)
extern const u16 s_MonsterMasks[MONSTER_WORD_NUM];
// fg is one of the Halloween masks of the monster words (imported by ModuleIndoor)
bool IsMonsterMask(const SvFgName* fg); // 0x0016F0BC
// the Halloween mask of the monster word of a villager, else empty (imported by ModuleIndoor)
SvFgName GetMonsterMaskOf(const SvNpc* npc); // 0x0017EE4C
