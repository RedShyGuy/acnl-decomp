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

class SvPlayer;
class AcNpcNml;
struct SvPlayerId;

struct SvPlayerUnk8DFA;

// the request topics (SvPlayerUnk8D4C..8E08::unk_0x8, NpcNmlRecord::unk_0x24: 0..32, 33 none) fall into twelve groups
// [s_RequestTopicStarts[i], s_RequestTopicLimits[i]) (src/Sv/dSvNpcRequestsTable.cpp; the group of a request record:
// Func318A5C)
const s32 REQUEST_TOPIC_GROUP_NUM = 12;
extern const s32 s_RequestTopicStarts[REQUEST_TOPIC_GROUP_NUM];
extern const s32 s_RequestTopicLimits[REQUEST_TOPIC_GROUP_NUM];

struct SvNpcDataUnk173A4;
struct SvPlayerUnk8D6C;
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

struct SvNpcDataUnk1767A;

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
