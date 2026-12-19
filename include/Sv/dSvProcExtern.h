#pragma once

#include "decomp.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvPersonalId.h"

struct SvBulletinBoardMessage;
struct SvLostAndFound;
struct SvTimeCapsuleList;
struct SvGardenData;
struct SvGardenDataUnk52BB0;
struct SvNpcSickness;
struct SvMinigameData;
struct SvNpc;
struct SvPlayer;
struct SvPlayerData;
struct SvPlayerHouse;
struct SvPlayerHouseList;
struct SvSharedData;
struct SvTownId;

// Game code that the apply functions of the file of SvProc and the file of the save data in memory call (not decompiled yet; names after the address, the
// parameters after the calls).

// the steps that every apply function runs after the data was taken over (the order of the original)
void Func6A6EE0(); // 0x006A6EE0
void Func5D1080(); // 0x005D1080
void Func28554C(); // 0x0028554C
void Func226DA0(); // 0x00226DA0
// (byte 0: 4, bytes 1 and 2: 0)
extern u8 g_Unknown94EDD4[3];

void Func51D910(); // 0x0051D910
void Func10CCA8(SvNpc* npcs); // 0x0010CCA8 (Thumb)
void Func304D04(); // 0x00304D04
void Func20DE60(s64* time); // 0x0020DE60
void Func51D3F4(); // 0x0051D3F4
void Func1082E4(SvBulletinBoardMessage* messages); // 0x001082E4 (Thumb)
void Func10F168(SvNpc* npcs); // 0x0010F168 (Thumb)
void Func116D0C(); // 0x00116D0C (Thumb)
void Func30C97C(SvNpc* npcs, u32 a, u32 b); // 0x0030C97C (Thumb)
bool Func150260(); // 0x00150260
void Func537AD8(); // 0x00537AD8
void Func537EF8(); // 0x00537EF8
void Func27E6F8(); // 0x0027E6F8
void Func27AB50(SvPlayerData* players); // 0x0027AB50
bool Func76E7C0(SvPlayer* player); // 0x0076E7C0
// (game code, not decompiled yet; names are ours) the low 14 bits of the second half of an item (the time
// capsule: the index of its data), the state byte +9 of a time capsule of index (8 of them in two halves of 0x40 bytes)
u16 Func76BD80(const SvFgName* item); // 0x0076BD80
void Func5BAAFC(SvTimeCapsuleList* capsules, u32 index); // 0x005BAAFC
void Func5D07C0(); // 0x005D07C0
void Func3052C4(); // 0x003052C4
void Func305080(); // 0x00305080
void Func27D8CC(); // 0x0027D8CC
struct SvTownMap;
void Func27C884(SvTownMap* map, s32 index); // 0x0027C884
void Func10E9A4(SvNpc* npcs); // 0x0010E9A4 (Thumb)

// (the parts of a player that SvProc::ApplyMovePlayerPls copies from mvplayer_pls.dat)
void Func24E16C(SvPlayerHouse* house, const SvPlayerHouse* source); // 0x0024E16C
void Func6CDAB8(void* part, const void* source); // 0x006CDAB8
void Func2BF890(SvMinigameData* data, const void* source, u32 index); // 0x002BF890
void Func2D49E8(SvGardenDataUnk52BB0* data, const void* source, u32 index); // 0x002D49E8

// (called by the functions of the save data in memory after loads, dSvSaveMemory.cpp)
namespace sead {
class Heap;
} // namespace sead
void Func116CF4(); // 0x00116CF4 (Thumb)
void Func10E7A8(SvNpc* npcs); // 0x0010E7A8 (Thumb)
void Func2D5E14(); // 0x002D5E14
void Func6FA9E4(u32 value); // 0x006FA9E4
void Func108350(SvBulletinBoardMessage* messages); // 0x00108350 (Thumb)
void Func226DE4(); // 0x00226DE4
struct SvFgName;
struct SvNooksHomesShop;
// the day state mask and the villager ids of g_Unknown95D250 are reset from the villagers (0x00119298 is its ARM veneer)
void Func1192A0(SvNpc* npcs); // 0x001192A0 (Thumb)
// the item (a house part) takes the place of its kind in the stock of Nook's Homes
void Func2FC8A4(SvNooksHomesShop* shop, const SvFgName* item); // 0x002FC8A4
// the object of Func2FC0D0 (0x00A85270; the values of the day that Func2FC0DC clears; names after the users, the other
// fields are unknown)
struct UnknownA85270 {
    /* 0x00 */ u8 unk_0x0;
    /* 0x01 */ u8 isSaharahWaiting;       // she waits for the player (the event 7 sets it)
    /* 0x02 */ u8 isSaharahRedecorating;  // the player leaves the house after paying (the event 7 in the house)
    /* 0x03 */ u8 isSaharahInHouse;       // she goes into the house of the player (AcNpcSpRollan::vf_0x64)
    /* 0x04 */ u8 unk_0x4[5];
    /* 0x09 */ u8 pad_0x9;
    /* 0x0A */ u16 unk_0xA;
    /* 0x0C */ u8 unk_0xC[5];
    /* 0x11 */ u8 bingoDrawnIndex;        // cleared to 0xFF (BsMenuBingoCard)
    /* 0x12 */ u8 isBingoNumberDrawn;     // (BsMenuBingoCard)
    /* 0x13 */ u8 unk_0x13;
    /* 0x14 */ u8 isLyleVipAsked;         // the branch 96 of NPC_Honma_Vip came once (AcNpcSpHonma)
    /* 0x15 */ u8 isMaikoFollowing;       // AcNpcSpMaiko::m_IsFollowing, kept while the stage changes
    /* 0x16 */ SvPersonalId unk_0x16;
    /* 0x44 */ u8 unk_0x44;  // cleared to 0xFF
    /* 0x45 */ u8 pad_0x45[3];
    /* 0x48 */ s32 unk_0x48; // cleared to -1
    /* 0x4C */ s32 unk_0x4C; // cleared to -1
};
ASSERT_SIZE(UnknownA85270, 0x50);
// (defined in src/Other/dHelpers2F.cpp)
extern UnknownA85270 g_UnknownA85270;
// returns the global 0x00A85270
UnknownA85270* Func2FC0D0(); // 0x002FC0D0
void Func2FC0DC(UnknownA85270* object); // 0x002FC0DC (clears the values of the day)

// (called by the functions of SvGardenData in dSvSaveMemory.cpp: the parts of the town data; names after the addresses)
struct SvGardenDataUnk52BB0;
struct SvMinigameData;
struct SvNpcData;
struct SvTimeCapsuleList;
struct SvPersonalId;
struct SvPlayerData;
struct SvPlayerFlags;
struct SvPwpProject;
struct SvSnowman;
struct SvStrc;
struct SvStrcData;
struct SvTownFlags;
struct SvMuseum;
void Func10D640(SvNpc* npcs, u32 saveNo); // 0x0010D640 (Thumb)
struct SvTownHistory;
void Func10DF18(SvNpc* npcs, u32 saveNo); // 0x0010DF18 (Thumb)
void Func5BBCF0(SvTimeCapsuleList* data, u32 saveNo); // 0x005BBCF0
void Func10DB4C(SvNpc* npcs, u32 saveNo); // 0x0010DB4C (Thumb)
void Func10F040(SvNpc* npcs, SvPlayer* player); // 0x0010F040 (Thumb)
struct SvTownDataUnk1C7A8;
void Func32CEB4(SvTownDataUnk1C7A8* data, u32 saveNo); // 0x0032CEB4
void Func1147C0(u32 saveNo); // 0x001147C0 (Thumb)

void Func6142B0(SvTownMap* map); // 0x006142B0
void Func27B044(SvPlayerData* players); // 0x0027B044
void Func112550(SvNpcData* data); // 0x00112550 (Thumb)
void Func2BFA34(SvMinigameData* data); // 0x002BFA34
void Func2D4B08(SvGardenDataUnk52BB0* data); // 0x002D4B08
// (Thumb; meaning unknown) a test of the villagers (with SvNpcData::unk_0x1767A: the camper's tent stays)
bool Func11926C(SvNpc* npcs); // 0x0011926C (Thumb)
void Func1082C4(SvBulletinBoardMessage* messages); // 0x001082C4 (Thumb)
void Func77A53C(SvTownDataUnk1C7A8* data); // 0x0077A53C
struct SvTownDataUnk1CA92;
void Func2EC05C(SvTownDataUnk1CA92* island); // 0x002EC05C
void Func20DE14(SvSnowman* snowmen); // 0x0020DE14
struct SvTownDataUnk1E448;
void Func24AAE4(SvTownDataUnk1E448* data); // 0x0024AAE4
struct SvMyDesign;
