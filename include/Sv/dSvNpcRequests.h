#pragma once

// The records of the villagers and of the players in the save data that are not decompiled elsewhere (ARM
// code 0x005B7B28..0x005BF34C; all names are ours unless noted): the lost item of a villager (SvNpcDataUnk1764E, the items
// of kind KIND_LOST_QUEST), the records SvNpcDataUnk173F0/SvNpcDataUnk173A4, the time capsules (svqst::TimeCapsule), the
// requests of the villagers to a player (SvPlayerUnk8D4C/8D5C/8D6C/8D84/8DFA/8E08/8EBE) and the day change of the
// villagers around them. Functions that callers already declare are declared in their headers (Sv/dSvNpcDay.h,
// Sv/dSvNpcMove.h, Other/dHelpers31.h, Ac/dAcNpcNml_TalkRcptExtern.h, Sv/dSvProcExtern.h, Sv/dSvPlayer.h ...).

#include "decomp.h"
#include "Sv/dSvNpc.h"
#include "sead/seadDelegate1.h"

namespace script {
class IWord;
class Phrase;
} // namespace script

// (svqst::TimeCapsule and SvTimeCapsuleList are in Sv/dSvNpc.h)
extern sead::Delegate1<svqst::TimeCapsule, script::Phrase*> g_TimeCapsuleLetterDelegate;

struct SvNpcDataUnk173F0;

// (called by ModuleOutdoor) one of the three bytes unk_0x56 is set (index below 3)
void Func5BC830(SvNpcDataUnk173F0* data, u32 index, u8 value); // 0x005BC830
// one of the three bits of unk_0x5A[1] is set (index below 3)
void Func5BC840(SvNpcDataUnk173F0* data, u32 index); // 0x005BC840
class SvPlayer;
class AcNpcNml;
struct SvPlayerId;

// (called by ModuleOutdoor; the talk flow "Q10") a letter of the villager of the record (fromRecord: the first villager
// unk_0x56[0], else the villager filledWithFF.villagerIds[4] of the player) with kind 4 is sent to the player; not sent: the
// villager keeps it for the player (true: sent)
bool Func5BC520(SvNpcDataUnk173F0* data, bool fromRecord, SvPlayer* player); // 0x005BC520
// (called by ModuleOutdoor) the record is started for three villagers and a player: unk_0x46 gets the time now (state
// bytes 18, 0, 9), unk_0x56 the indices of the villagers, unk_0x5A[0] 10 or 15 at random
void Func5BC708(SvNpcDataUnk173F0* data, AcNpcNml* a, AcNpcNml* b, AcNpcNml* c, const SvPlayerId* player); // 0x005BC708
// the letter of Blanca ("_SP_Mysterycat", the paper NAME_BUTTERFLY_PAPER, with NAME_PIC_OF_BLANCA) is sent to the player;
// not sent: kept with kind 9 (called through the veneer 0x0030CCB0)
void SendMysteryCatLetter(SvPlayer* player); // 0x005BC064
// the day change of a time capsule by days days
void Func5BADA0(svqst::TimeCapsule* capsule, s32 days); // 0x005BADA0
struct SvPlayerUnk8DFA;
// (called by ModuleIndoor) the request unk_0x8DFA is started (the state bytes 4, 0, 3; the time now; the value at
// unk_0xB); a villager index of the old request that equals Func51D8A4 is given up (Func2FE520(-1))
void Func5BC43C(SvPlayerUnk8DFA* data, u8 value); // 0x005BC43C

// the request topics (SvPlayerUnk8D4C..8E08::unk_0x8, NpcNmlRecord::unk_0x24: 0..32, 33 none) fall into twelve groups
// [s_RequestTopicStarts[i], s_RequestTopicLimits[i]) (src/Sv/dSvNpcRequestsTable.cpp; the group of a request record:
// Func318A5C)
const s32 REQUEST_TOPIC_GROUP_NUM = 12;
extern const s32 s_RequestTopicStarts[REQUEST_TOPIC_GROUP_NUM];
extern const s32 s_RequestTopicLimits[REQUEST_TOPIC_GROUP_NUM];

struct SvNpcDataUnk173A4;
// (called by ModuleIndoor) the appointment gets the time now (unk_0x22 the hour, unk_0x23 the minute)
void Func5BDF3C(SvNpcDataUnk173A4* data); // 0x005BDF3C
// (called by ModuleIndoor/ModuleOutdoor) a bit of unk_0x24 is set
void Func5BE20C(SvNpcDataUnk173A4* data, u32 bit); // 0x005BE20C
struct SvPlayerUnk8D6C;
// (tail-called by 0x0051E240) the item of a finished request (state 2) goes to the villager (unk_0x14) at the index
// unk_0x16 (an item there is given back first), the result 1 is sent and the state becomes 1
void Func5BE25C(SvPlayerUnk8D6C* data); // 0x005BE25C
// the payload of the NPC part packet 18 (Func7D20C8): an item id and a value, sent as one word (names are ours)
struct ItemResultPayload {
    /* 0x0 */ u16 itemId;
    /* 0x2 */ u8 value;
    /* 0x3 */ u8 pad;
};
ASSERT_SIZE(ItemResultPayload, 0x4);
// (name after the address; in Other/dDayHelpers2.cpp) with netgame::IsMultiPlayer the NPC part packet 18 (packet 65) with
// the payload goes to the target
void Func7D20C8(u8 target, const ItemResultPayload* data); // 0x007D20C8
struct SvPlayerUnk8EBE;
// the kept letters of the villager are given up (every kind with the villager becomes 0xFFFF)
void Func5BF314(SvPlayerUnk8EBE* data, u16 villagerId); // 0x005BF314
// (the time capsules) a capsule is buried in a ring of radius 0..3 around unitX/unitZ on an empty place of the same
// ground (soil or sand) / the buried capsule is dug out of the town field (or its place; false: none) / the capsule ends
// (the villager learns it, the letter of the owner gets 0x28)
bool Func5BA264(svqst::TimeCapsule* capsule, s32* outX, s32* outZ); // 0x005BA264
bool Func5BA798(svqst::TimeCapsule* capsule, s32* outX, s32* outZ); // 0x005BA798
void Func5BA9B0(svqst::TimeCapsule* capsule); // 0x005BA9B0

// (no referrer in the program or the modules; names after the address) bits of SvNpc::status: unk_0x1_1 (the move
// state) is cleared / unk_0x1_7 is set or cleared / unk_0x0_3 (a bit for each player) is cleared
void Func5B8C70(SvNpc* npc); // 0x005B8C70
// (called by Func5B8CE4) the furniture item is put into the room of the villager (SvNpc::furniture through Func112D48;
// isSend: in the multi player game the slot is sent to all): a wall item (Func303BD4) into the slot 10 or 11 by
// Func3054B8, else into a slot of the range of Func3054B8 (0..2): a random slot with furniture of the same type, else a
// random empty slot, else a slot whose item came from a former home of the villager (unk_0x82[0] of SvNpcHomeHistory);
// the replaced item goes to the list unk_0x8D6, the item leaves the list unk_0x8C6 (Func113CBC)
void PlaceItemInNpcRoom(SvNpc* npc, const SvFgName* item, s32 isSend); // 0x005B81BC
void Func5B8C88(SvNpc* npc, bool isSet); // 0x005B8C88
void Func5B8CCC(SvNpc* npc); // 0x005B8CCC
// (tail-called by 0x0030A1A8) SvNpc::status.unk_0x2_2 is set
void Func5B8CA8(SvNpc* npc); // 0x005B8CA8
struct SvNpcDataUnk1767A;
// (no referrer; reached only through the island 0x0030698C, which nothing calls) &unk_0xF50 (the type is a guess: the
// only Sv structure with a field at 0xF50)
u8* Func5B7B28(SvNpcDataUnk1767A* data); // 0x005B7B28

// (called only by ModuleVillage/ModuleIncSave; names after the address) bytes 0, 1 and 3 of g_Unknown95D2D8 (read signed;
// nothing in the program writes them except the two clear functions)
// (only ModuleVillage (BsTitle) and ModuleIncSave (BsIncludeSave) call it, with a local WordFix<9> before a talk)
// word gets a copy of the word g_UnknownAD6594 (virtual Copy)
void Func5BA0A8(script::IWord* word); // 0x005BA0A8
s8 Func5BA0BC(); // 0x005BA0BC
s8 Func5BA0CC(); // 0x005BA0CC
void Func5BA0DC(); // 0x005BA0DC
s8 Func5BA0F0(); // 0x005BA0F0
void Func5BA100(); // 0x005BA100
extern s8 g_Unknown95D2D8[4];
// (Thumb, no start in symbols.json; reached through the island 0x0010C880; name after the address) the camper record
// is set up for the villager id (calls Func5B7B28)
void Func10C888(SvNpcDataUnk1767A* data, u16 villagerId); // 0x0010C889 (Thumb)
// (Thumb day change parts without a declaration; names after the address) called by Func5B7F24 with the days (at least
// 1): the first with a flag (the search for a villager who moves in may start) and a result, the second a value 0..2
bool Func10CB0C(SvNpc* npcs, s32 days, bool flag); // 0x0010CB0C (Thumb)
s32 Func10D754(SvNpc* npcs, s32 days); // 0x0010D754 (Thumb)
