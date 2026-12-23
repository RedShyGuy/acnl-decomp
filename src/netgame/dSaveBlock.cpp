// The blocks of the save data that the host sends to the guests (netgame::SaveBlock; names are ours).

#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Npc/dNpcId.h"
#include "Other/dAddressBook.h"
#include "Other/dDayHelpers.h"
#include "Other/dFriendList.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvNpcRef.h"
#include "netgame/dPacketId.h"
#include "netgame/dSaveBlock.h"
#include "netgame/netgame_Api.h"
#include <string.h>

// 0x009545F0
s8 g_Unknown9545F0;

// 0x001ADC10 (name is ours)
void netgame::SaveBlock::BuildFromKeptVillager()
{
    SvNpc* kept = GetGardenData()->GetNpcData()->unk_0x1976C;
    SvNpc* first = GetKeptVillager(kept, 0, 0);
    SvNpc* second = GetKeptVillager(kept, 1, 0);
    CopyNpc(&m_Npc, first);
    ClearKeptVillager(kept, 0, 0);
    m_PrincipalId = FriendList::s_pInstance->GetMyPrincipalId();
    m_Flags = !second->npc.Func302050() ? FLAG_KEPT_2_EMPTY : 0;
    if (GetGardenPlus()->data.npcData.villagers.HasRoomForVillager()) {
        m_Flags |= FLAG_HAS_ROOM;
    }
    g_Unknown9545F0 = (m_Flags & FLAG_HAS_ROOM) >> 1;
}

// 0x0029BDFC (name is ours)
void netgame::NpcInfo::Set(u32 id)
{
    if (id < NPC_ID_VILLAGER_NUM) {
        data[id >> 3] |= 1 << (id & 7);
    }
}

// 0x0029BE24 (name is ours)
void netgame::NpcInfo::Clear()
{
    std::memset(this, 0, sizeof(*this));
}

// 0x0029BE2C (name is ours)
netgame::NpcInfo::NpcInfo()
{
    std::memset(this, 0, sizeof(*this));
}

// 0x0029BE44 (name is ours)
netgame::NpcInfo::~NpcInfo()
{
    // empty (in the original too)
}

// 0x00312210 (name is ours)
void SendNpcPacket17(netgame::PlayerNo target, const u32* value)
{
    if (!netgame::IsMultiPlayer()) {
        return;
    }
#pragma pack(push, 1)
    struct Packet {
        u8 kind;
        u32 value;
    };
#pragma pack(pop)
    Packet packet;
    // (NpcPacketKind 17, not named yet)
    packet.kind = 17;
    packet.value = *value;
    netgame::EnqueuePacket(netgame::PACKET_UNKNOWN_65, target, &packet, sizeof(packet));
}
