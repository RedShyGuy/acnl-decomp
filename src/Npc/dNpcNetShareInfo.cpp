#include "Npc/dNpcNetShareInfo.h"
#include "Npc/dNpcFeeling.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsSvDemo.h"
#include "netgame/dAvatarId.h"
#include "netgame/netgame_Api.h"
#include "Npc/dNpcNetShareInfo_SingletonDisposer_.h"
#include "sead/seadHeap.h"
#include "sead/seadNew.h"
#include <stddef.h>
#include <new>

namespace
{
// (the empty value of unk_0xA8; meaning unknown)
const u16 UNKNOWN_A8_NONE = 0x7FFE;
} // namespace

// 0x0095488C
NpcNetShareInfo* NpcNetShareInfo::s_pInstance;
// 0x00954890
NpcNetShareInfo::SingletonDisposer_* NpcNetShareInfo::s_pSingletonDisposer;

// 0x0029D538
NpcNetShareInfo* NpcNetShareInfo::createInstance(sead::Heap* heap)
{
    if (s_pInstance == NULL) {
        u8* buffer = new (heap, 4) u8[sizeof(NpcNetShareInfo)];
        s_pSingletonDisposer =
            new (buffer + offsetof(NpcNetShareInfo, m_SingletonDisposerBuf)) SingletonDisposer_(heap);
        s_pInstance = buffer != NULL ? new (buffer) NpcNetShareInfo() : NULL;
    }
    return s_pInstance;
}

// 0x0029D5E8 slot 0x00
// 0x0029D5A4 (deleting dtor)
NpcNetShareInfo::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pSingletonDisposer) {
        s_pSingletonDisposer = NULL;
        s_pInstance = NULL;
    }
}

// 0x0071F6A0 (name is ours)
bool NpcNetShareInfo::IsOwnPlayerUnk34Set() const
{
    if (((unk_0x00 >> 2) & 0xF) < 3) {
        return false;
    }
    if (!netgame::IsMultiplePlayer()) {
        return true;
    }
    return unk_0x34[netgame::GetMyPlayerNo()];
}

// 0x002FA2FC (name is ours)
NpcNetShareInfo::NpcNetShareInfo()
{
    unk_0x00 = 0;
    unk_0x01 = 0;
    unk_0x02 = 0;
    unk_0x03 = 0;
    unk_0x04 = 0;
    unk_0x05 = 0;
    unk_0x06 = 0;
    unk_0x07 = 0;
    unk_0x08 = 0;
    unk_0x09 = 0;
    unk_0x34[0] = false;
    unk_0x34[1] = false;
    unk_0x34[2] = false;
    unk_0x34[3] = false;
    unk_0x38 = 0;
    unk_0x39 = 0;
    unk_0x3A = 0;
    unk_0x3B = 0;
    unk_0x68 = 0;
    villagersInTown[0] = 0;
    villagersInTown[1] = 0;
    aprilFoolsVillager = -1;
    unk_0x9B = -1;
    unk_0x9C = 0;
    unk_0x9D = 0;
    unk_0x9E = 0;
    unk_0x9F = 0;
    unk_0xAA = 0;
    unk_0xAB = 0;
    unk_0xAC = 0;
    unk_0xAE = 0;
    unk_0xB0 = 0;
    unk_0xB2 = 0;
    for (s32 i = 0; i < PLAYER_NUM; i++) {
        weedPullerPids[i] = netgame::INVALID_PLAYER_ID;
    }
    unk_0xA8 = UNKNOWN_A8_NONE;
    unk_0x64 = 0;
    unk_0x65 = 0;
}

// 0x002FA1FC (name is ours)
void NpcNetShareInfo::Reset()
{
    Func2C2644(this);
    unk_0x68 = 0;
    for (s32 i = 0; i < UNKNOWN_6C_NUM; i++) {
        unk_0x6C[i] = Func51D990(static_cast<u8>(i), 1);
    }
    unk_0x82 = Func51DFB8(1, 1);
    unk_0x83 = Func51DFB8(0, 1);
    for (s32 i = 0; i < VILLAGER_NUM; i++) {
        const NpcNmlRecord* villager = Func2FE4A0(i);
        if (villager != NULL) {
            villagerUnk78[i] = villager->unk_0x4E;
            villagerUnk79[i] = villager->unk_0x4F;
        } else {
            villagerUnk78[i] = 0;
            villagerUnk79[i] = 0;
        }
    }
    villagersInTown[0] = 0;
    villagersInTown[1] = 0;
    unk_0x9B = -1;
    unk_0x9C = 0;
    unk_0x9E = 0;
    unk_0x9F = 0;
    for (s32 i = 0; i < PLAYER_NUM; i++) {
        weedPullerPids[i] = netgame::INVALID_PLAYER_ID;
    }
    unk_0xA8 = UNKNOWN_A8_NONE;
    unk_0x64 = 0;
    unk_0x65 = 0;
    unk_0xAA = 0;
    unk_0xAC = 0;
}

// 0x00282284 (name is ours)
NpcNetShareInfo* NpcNetShareInfo::GetInstance()
{
    return s_pInstance;
}
