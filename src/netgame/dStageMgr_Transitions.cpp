#include "netgame/dStageMgr.h"

#include "netgame/dNetGameMgr.h"

// (the original calls these from StageMgr: another file)
namespace netgame {
namespace {
const u8 SLOT_NONE = 4;
} // namespace

// 0x00626628 (name is ours)
void netgame::StageMgr::CurrentTransition::Reset()
{
    player = PLAYER_NO_INVALID;
    stage = stage::NAME_NONE;
}

// 0x0062663C (name is ours)
void netgame::StageMgr::CurrentTransition::Set(PlayerNo newPlayer, stage::Name newStage)
{
    if (newPlayer < PLAYER_NO_MAX && newStage < stage::NAME_MAX) {
        player = newPlayer;
        stage = newStage;
    }
}

// 0x0062665C (name is ours)
void netgame::StageMgr::CurrentTransition::Assign(const CurrentTransition& other)
{
    *this = other;
}

// 0x00626668 (name is ours)
netgame::StageMgr::CurrentTransition::CurrentTransition()
{
    player = PLAYER_NO_INVALID;
    stage = stage::NAME_NONE;
}

// 0x0062667C (name is ours)
void netgame::StageMgr::Transitions::SetNextStage(PlayerNo player, stage::Name stage)
{
    if (NetGameMgr::s_pInstance->GetMyPlayerNo() != PLAYER_NO_HOST) {
        return;
    }
    if (stage <= stage::NAME_NONE && player < PLAYER_NO_MAX) {
        nextStages[player] = stage;
    }
}

// 0x006266B8 (name is ours)
void netgame::StageMgr::Transitions::SetSlot(PlayerNo player, u8 slot)
{
    if (NetGameMgr::s_pInstance->GetMyPlayerNo() != PLAYER_NO_HOST) {
        return;
    }
    if (slot <= SLOT_NONE && player < PLAYER_NO_MAX) {
        slots[player] = slot;
    }
}

// 0x006266F8 (name is ours)
void netgame::StageMgr::Transitions::Clear(PlayerNo player)
{
    if (player < PLAYER_NO_MAX) {
        nextStages[player] = stage::NAME_NONE;
        slots[player] = SLOT_NONE;
    }
}

// 0x00626718 (name is ours)
void netgame::StageMgr::Transitions::Reset()
{
    for (s32 i = 0; i < PLAYER_NO_MAX; i++) {
        Clear(static_cast<PlayerNo>(i));
    }
}

// 0x00626754 (name is ours)
netgame::StageMgr::Transitions::Transitions()
{
    for (s32 i = 0; i < PLAYER_NO_MAX; i++) {
        Clear(static_cast<PlayerNo>(i));
    }
}

// 0x0075FA60 (name is ours)
stage::Name netgame::StageMgr::Transitions::GetNextStage(PlayerNo player) const
{
    if (NetGameMgr::s_pInstance->GetMyPlayerNo() == PLAYER_NO_HOST && player < PLAYER_NO_MAX) {
        return nextStages[player];
    }
    return stage::NAME_NONE;
}

// 0x0075FA98 (name is ours)
u8 netgame::StageMgr::Transitions::GetSlot(PlayerNo player) const
{
    if (NetGameMgr::s_pInstance->GetMyPlayerNo() == PLAYER_NO_HOST && player < PLAYER_NO_MAX) {
        return slots[player];
    }
    return SLOT_NONE;
}

// (no address: armlink removed the bodies of the two empty destructors)
netgame::StageMgr::Transitions::~Transitions()
{
    // empty (in the original too)
}

netgame::StageMgr::CurrentTransition::~CurrentTransition()
{
    // empty (in the original too)
}
} // namespace netgame
