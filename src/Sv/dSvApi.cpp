#include "Sv/dSvApi.h"
#include "Player/dPlayerWork.h"
#include "Bs/dBsPartsSaveMgr.h"
#include "Sv/dSvSave.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "Sv/dSvHolder.h"

// the objects that the access functions read (they belong to other files of the game)
// 0x0095CF94
SvSaveMemory g_SvSaveMemory;
// 0x0095CFA0
u8 g_SvIsSaveMemoryValid;
// 0x0095CFA1
u8 g_SvIsSaveMemoryLocked;

// 0x002FB344 (name is ours)
SvGardenPlus* GetGardenPlus()
{
    return g_SvSaveMemory.pData;
}

// 0x002FAEAC (name is ours)
SvGardenData* GetGardenData()
{
    IsSaveIoOnMainData();
    IsSaveIoOnWholeFile();
    return &g_SvSaveMemory.pData->data;
}

// 0x002FB32C (name is ours)
SvNpcData* SvGardenData::GetNpcData()
{
    IsSaveIoOnNpcData();
    return &npcData;
}

// 0x002FBA0C (name is ours)
SvSharedData* GetSharedData()
{
    IsSaveIoOnMainData();
    IsSaveIoOnWholeFile();
    return &g_SvSaveMemory.pData->sharedData;
}

// 0x002FD00C (name is ours)
SvCensus* GetCensus()
{
    return &GetSharedData()->playerStats.census;
}

// 0x002FBA40 | libgarden [tier A]
SvPlayer* SvGetCurrentPlayer()
{
    if (IsSaveIoOnMainData()) {
        return NULL;
    }
    return g_PlayerWork.own.pPlayer;
}

// 0x002FBA60 | libgarden [tier A]
SvPlayer* SvGetPlayer(PlayerSaveNumber save)
{
    if (IsSaveIoOnMainData()) {
        return NULL;
    }
    if (SvIsValidPlayerSaveNo(save)) {
        return GetGardenData()->players.Get(save);
    }
    if (SvIsNetPlayerSaveNo(save)) {
        u32 slot = SvGetNetPlayerSlot(save);
        if (slot < 4) {
            return &g_PlayerWork.netPlayerList.players.players[slot];
        }
    }
    return NULL;
}

// 0x002FF6CC (name after libgarden's sv.hpp)
PlayerSaveNumber SvGetPlayerSaveNo(netgame::PlayerNo player)
{
    u32 no = player < 4 ? player & 3 : netgame::GetMyPlayerNo();
    PlayerSaveNumber save = g_PlayerWork.netPlayerList.saveNumbers[no & 3];
    return SvIsAnyPlayerSaveNo(save) ? save : PLAYER_SAVE_NUMBER_INVALID;
}

// 0x002FEB2C | libgarden [tier A]
SvPlayer* SvGetNetPlayer(netgame::PlayerNo player)
{
    if (IsSaveIoOnMainData()) {
        return NULL;
    }
    u32 no = player < 4 ? player & 3 : netgame::GetMyPlayerNo();
    if (netgame::GetMyPlayerNo() == no) {
        return g_PlayerWork.own.pPlayer;
    }
    PlayerSaveNumber save = SvGetPlayerSaveNo(static_cast<netgame::PlayerNo>(no));
    if (save == PLAYER_SAVE_NUMBER_INVALID) {
        return NULL;
    }
    return SvGetPlayer(save);
}

// 0x001DF830 (name is ours)
// 0x0070FA20 (copy)
SvMailbox* GetMailbox(SvSharedData* shared, u8 index)
{
    return &shared->storageBox.playerMailBoxLetters[index];
}

// 0x001DF84C (name is ours)
void ClearSharedDataOfPlayer(SvSharedData* shared, u32 index)
{
    if (!SvIsValidPlayerSaveNo(static_cast<PlayerSaveNumber>(index))) {
        return;
    }
    shared->storageBox.playerMailBoxLetters[index].Clear();
    shared->storageBox.playerSecretStorages[index].Clear();
    shared->storageBox.unk_0x153FC.ClearPlayer(index);
}

// 0x001DF90C (name is ours)
// 0x0070FA3C (copy)
SvSecretStorage* GetSecretStorage(SvSharedData* shared, u32 index)
{
    return &shared->storageBox.playerSecretStorages[index];
}

// 0x001E08AC (name is ours)
void SvSharedData::ClearUnk_0x0()
{
    unk_0x0.Clear();
}

// 0x001DF9E8 (name is ours)
void SvSharedData::Reset()
{
    unk_0x24.Func2D44E4();
    for (s32 i = 0; i < 4; i++) {
        storageBox.playerMailBoxLetters[i].Clear();
        storageBox.playerSecretStorages[i].Clear();
    }
    storageBox.letterPool.Clear();
    playerStats.Clear();
    storageBox.unk_0x153FC.Func27A458();
    storageBox.unk_0x16170 = 0;
    storageBox.unk_0x16164 = 0;
    storageBox.unk_0x16168 = 0;
    storageBox.unk_0x16174 = 0;
    storageBox.unk_0x16178 = 0;
}

// 0x001DF8B4 | libgarden [tier A]
SvBestFriendList* SvGetBestFriendList()
{
    if (BsPartsSaveMgr<SvBestFriendList>::s_HasData && !BsPartsSaveMgr<SvBestFriendList>::s_IsSaving) {
        return BsPartsSaveMgr<SvBestFriendList>::s_pData;
    }
    return NULL;
}

// 0x001DF8E0 (name is ours)
svholder::Mail* SvGetMail()
{
    if (BsPartsSaveMgr<svholder::Mail>::s_HasData && !BsPartsSaveMgr<svholder::Mail>::s_IsSaving) {
        return BsPartsSaveMgr<svholder::Mail>::s_pData;
    }
    return NULL;
}

// 0x001DF924 (name is ours)
svholder::MyDesign* SvGetMyDesign()
{
    if (BsPartsSaveMgr<svholder::MyDesign>::s_HasData && !BsPartsSaveMgr<svholder::MyDesign>::s_IsSaving) {
        return BsPartsSaveMgr<svholder::MyDesign>::s_pData;
    }
    return NULL;
}

// 0x001DF950 (name is ours)
SvBestFriendList* SvGetBestFriendListAlways()
{
    return BsPartsSaveMgr<SvBestFriendList>::s_HasData ? BsPartsSaveMgr<SvBestFriendList>::s_pData : NULL;
}

// 0x001DF970 (name is ours)
svholder::Mail* SvGetMailAlways()
{
    return BsPartsSaveMgr<svholder::Mail>::s_HasData ? BsPartsSaveMgr<svholder::Mail>::s_pData : NULL;
}

// 0x001DF990 (name is ours)
// 0x0070FA54 (copy)
SvMailbox* GetCurrentMailbox(SvSharedData* shared)
{
    const u32 save = SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO);
    if (save >= PLAYER_SAVE_NUMBER_NET_PLAYER_SLOT_0) {
        return NULL;
    }
    return &shared->storageBox.playerMailBoxLetters[save];
}

// 0x001DF9C8 (name is ours)
svholder::MyDesign* SvGetMyDesignAlways()
{
    return BsPartsSaveMgr<svholder::MyDesign>::s_HasData ? BsPartsSaveMgr<svholder::MyDesign>::s_pData : NULL;
}

// 0x005C7ED8 (name is ours)
u32 SvGetCurrentTownSlot()
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return 0;
    }
    const u32 slot = player->townSlot & 3;
    return slot < 4 ? slot : 0;
}

// (forwards to SvGetExhibition)
// 0x00537D80
SvExhibition* Func537D80()
{
    return SvGetExhibition();
}

// (a removed call, falls through into SvGetExhibition)
// 0x005CB1C8 (name is ours)
SvExhibition* SvGetExhibitionEntry()
{
    return SvGetExhibition();
}

// 0x001E0818 (name is ours)
void SetSharedTransferableId(u32 isSet)
{
    if (isSet) {
        GetSharedData()->unk_0x0.SetTransferableId();
    } else {
        GetSharedData()->unk_0x0.ClearTransferableId();
    }
}

// 0x001E0870 (name is ours)
void SetSharedUnk_0x1_0(u32 isSet)
{
    if (isSet) {
        GetSharedData()->unk_0x0.SetUnk_0x1_0();
    } else {
        GetSharedData()->unk_0x0.ClearUnk_0x1_0();
    }
}

// 0x00758CDC (name is ours)
bool SvGardenData::IsSaveVerifier2Valid()
{
    return header.IsSaveVerifier2Valid();
}

// 0x00758CF4 (name is ours)
bool SvGardenData::IsSaveVerifier1Valid()
{
    return header.IsSaveVerifier1Valid();
}
