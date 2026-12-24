#pragma once

#include "decomp.h"
#include "math/dAngle16.h"
#include "nn/fnd/fnd_DateTime.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBitFlag2.h"
#include "Other/dBitFlag4.h"
#include "Other/dBitFlag9.h"
#include "Player/dPlayerAnnouncement.h"
#include "Player/dPlayerApi.h"
#include "Player/dPlayerState.h"
#include "ssys/ma/dHeapAllocator.h"
#include "stage/stage_Api.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPlayerInventory.h"

extern const nn::math::VEC3 VEC3_ZERO;

// The work object of the player API (game code; all names are ours): one global object at 0x00A85790 with its
// constructor 0x005C9E50 and destructor 0x005CA15C (registered with __aeabi_atexit by the static initializer 0x00785580,
// which also builds objects of other files). It holds the copies of the players of other towns, the states of the
// players, the work of the stage and of the own player.

// the players of the network game: the copies of the players of other towns (save numbers 4..7) and the save number
// of each netgame::PlayerNo
struct SvNetPlayerList
{
    SvPlayerData players;               // 0x00000
    PlayerSaveNumber saveNumbers[4];    // 0x29200 (PLAYER_SAVE_NUMBER_INVALID after a reset)
};

// a start position of the players after a scene change
struct PlayerStartPosition
{
    PlayerStartPosition(); // 0x005C02CC
    PlayerStartPosition(const nn::math::VEC3_& position, const math::Angle16& rotation); // 0x005C029C

    nn::math::VEC3_ position; // 0x00
    u16 rotationY;            // 0x0C
    u32 _10;                  // 0x10
};
ASSERT_SIZE(PlayerStartPosition, 0x14);

// where the players start in the next stage
class PlayerStartInfo
{
public:
    // (inline; the same as Reset)
    PlayerStartInfo() { ResetInline(); }

    void Reset(); // 0x005C03C0
    void Set(stage::Name name, u32 hostAction, u32 guestAction, const PlayerStartPosition& position0,
             const PlayerStartPosition& position1, const PlayerStartPosition& position2,
             const PlayerStartPosition& position3); // 0x005C02FC

    // (inline) the body of Reset
    void ResetInline()
    {
        for (u32 i = 0; i < 4; i++) {
            m_Positions[i].position = VEC3_ZERO;
            m_Positions[i].rotationY = 0;
            m_Positions[i]._10 = 0;
        }
        m_Stage = stage::NAME_NONE;
        m_GuestAction = PlayerAction::IDLE;
        m_HostAction = PlayerAction::IDLE;
    }

    PlayerStartPosition m_Positions[4]; // 0x00
    stage::Name m_Stage;                // 0x50
    u32 m_HostAction;                   // 0x54
    u32 m_GuestAction;                  // 0x58
};
ASSERT_SIZE(PlayerStartInfo, 0x5C);

// the work of the stage (reset by PlayerResetStageWork at the start of each stage)
// the object of PlayerStageWork::unk_0x18 (ModuleIndoor sets it through Func5C913C; in a private room
// AcPlayer::TryStartPickUp calls its first slot instead of picking up; names are ours, meaning unknown)
class PlayerStageUnknown18
{
public:
    virtual void vf_0x00() = 0;
};

struct PlayerStageWork
{
    // a bit for each unit of the 112 x 112 units of the field and a flag that one was set (name is ours). The fish
    // shadows flee from marked units (AcFsFdShadow::PreMove).
    //   [0] shown items, beans in the water, swaying field objects and the floats of the players (ScStage::Calc clears it)
    //   [1] the beans and swaying field objects of the player (BsSeadParticleMgr::Calc clears it)
    //   [2] the fountain fireworks while they burn (fgobj::Proc::Calc clears it)
    struct UnitMarks
    {
        static const u32 SIZE = 112;

        UnitMarks() : isSet(false) { memset(bits, 0, sizeof(bits)); }

        // (inline) the bit of the unit x, z (nothing outside; the form of the player code and ScStage)
        void SetUnit(s32 x, s32 z)
        {
            if (static_cast<u32>(x) < SIZE && static_cast<u32>(z) < SIZE) {
                const u32 index = z * SIZE + x;
                if (index < sizeof(bits) * 8) {
                    bits[index >> 3] |= 1 << (index & 7);
                    isSet = true;
                }
            }
        }

        // (inline) the same in the form of the fountain fireworks
        void Set(s32 x, s32 z)
        {
            u32 index = (static_cast<u32>(x) < SIZE && static_cast<u32>(z) < SIZE) ? x + z * SIZE : SIZE * SIZE;
            if (index < SIZE * SIZE) {
                bits[index >> 3] |= 1 << (index & 7);
                isSet = true;
            }
        }

        // (inline) the bit of the unit x, z is set (AcFsFdShadow::PreMove)
        bool IsMarked(s32 x, s32 z) const
        {
            const u32 index = (static_cast<u32>(x) < SIZE && static_cast<u32>(z) < SIZE) ? z * SIZE + x : SIZE * SIZE;
            return index < SIZE * SIZE && (bits[index >> 3] & (1 << (index & 7))) != 0;
        }

        // (inline) all bits and the flag are cleared
        void Clear()
        {
            memset(bits, 0, sizeof(bits));
            isSet = false;
        }

        u8 bits[SIZE * SIZE / 8]; // 0x000
        bool isSet;               // 0x620
    };

    // (the original constructs the buffers and the list, then resets all)
    inline PlayerStageWork() { Reset(); }

    void Reset(); // 0x005C9B60

    // (inline) one of the unit marks is set
    bool IsAnyUnitMarkSet() const { return (unitMarks[0].isSet | unitMarks[1].isSet | unitMarks[2].isSet) != 0; }
    // (inline) the unit x, z is marked in one of the unit marks (AcFsFdShadow, InsectFear)
    bool IsUnitMarked(s32 x, s32 z) const
    {
        if (!IsAnyUnitMarkSet()) {
            return false;
        }
        for (u32 i = 0; i < 3; i++) {
            if (unitMarks[i].IsMarked(x, z)) {
                return true;
            }
        }
        return false;
    }

    // (the original does not construct it)
    PlayerAnnouncement announcement; // 0x0000
    PlayerStageUnknown18* unk_0x18;  // 0x0018
    UnitMarks unitMarks[3];          // 0x001C
    u8 pad_0x127F;                   // 0x127F
    BeanLandList beanLandList;       // 0x1280
    nn::math::VEC3_ unk_0x1430;      // 0x1430 VEC3_ZERO after a reset
};
ASSERT_SIZE(PlayerStageWork::UnitMarks, 0x621);
ASSERT_OFFSET(PlayerStageWork, beanLandList, 0x1280);
ASSERT_SIZE(PlayerStageWork, 0x143C);

// an outfit of the work (the outfit with a byte behind it)
struct PlayerWorkOutfit
{
    SvPlayerOutfit outfit; // 0x00
    u8 pad_0x21;           // 0x21
};
ASSERT_SIZE(PlayerWorkOutfit, 0x22);

// the work of the own player (+0x234: the player of this console)
struct PlayerOwnWork
{
    // (inline in PlayerWork)
    inline PlayerOwnWork() : unk_0x18(27000), savedStateFlags2(0) { Reset(); }

    void Reset(); // 0x005C0424

    // an announcement for the own player (started by AcPlayer::UpdateDoorExit with bit 0 of PlayerWork::unkFlags)
    PlayerAnnouncement announcement;      // 0x000
    u16 unk_0x18;                         // 0x018 27000 after a reset
    u8 savedStateFlags2;                  // 0x01A PlayerState::flags2 of the own player when it was removed
                                          // (AcPlayer::StartFinalize), given back by AcPlayer::InitializeOwnState
    u8 pad_0x1B;                          // 0x01B
    SvFgName unk_0x1C[2][4];              // 0x01C
    SvFgName unk_0x3C[4];                 // 0x03C
    SvPlayerInventory storedInventories[2]; // 0x04C the pockets of the own player (PlayerStoreInventory)
    SvPlayerInventory unk_0xEC;           // 0x0EC (Func5C6C4C copies storedInventories[0] into it)
    PlayerWorkOutfit outfits[4];          // 0x13C the outfits of the players (Func5C9D54 copies one into a player)
    BitFlag2 unk_0x1C4[4];                // 0x1C4
    BitFlag2 storedInventoryFlags;        // 0x1C8 one bit per stored inventory
    BitFlag4 unk_0x1C9;                   // 0x1C9 (Func5C9D54: one bit per player)
    u8 pad_0x1CA[2];                      // 0x1CA
    PlayerStartInfo startInfo;            // 0x1CC
    nn::fnd::DateTimeParameters date;     // 0x228 time::GetFirstDate2 after a reset
    SvPlayer* pPlayer;                    // 0x234 the player of this console (NULL: none)
    u8 arrivalType;                       // 0x238 PlayerArrivalType
    u8 pad_0x239[3];                      // 0x239
};
ASSERT_OFFSET(PlayerOwnWork, outfits, 0x13C);
ASSERT_OFFSET(PlayerOwnWork, startInfo, 0x1CC);
ASSERT_OFFSET(PlayerOwnWork, pPlayer, 0x234);
ASSERT_SIZE(PlayerOwnWork, 0x23C);

// the pocket slot of the last tool that the own player took into the hand or put away, with the player it belongs
// to (the tools are swapped from there: PlayerSwapNextTool/PlayerSwapPrevTool)
struct PlayerPocketSlot
{
    PlayerPocketSlot() : slot(-1), isLastNext(false), isPutAway(0) { ClearPersonalId(&owner); }

    SvPersonalId owner; // 0x00
    u8 pad_0x2E[2];     // 0x2E
    s32 slot;           // 0x30 (-1: none)
    bool isLastNext;    // 0x34 the last swap took the next tool (not the previous one)
    u8 isPutAway;       // 0x35 the tool was put away into the slot (the next swap starts at the slot itself)
    u8 pad_0x36[2];     // 0x36
};
ASSERT_SIZE(PlayerPocketSlot, 0x38);

struct PlayerWork
{
    // the bits of unkFlags (all unknown; the comments say who uses them)
    enum UnkFlag
    {
        UNK_FLAG_0 = 0, // AcPlayer::UpdateDoorExit: the announcement of Func67FAF8 (cleared then)
        UNK_FLAG_1 = 1, // AcPlayer::UpdateDoorExit: the sleepy emoticon; AcPlayer::EndFinalize clears it
        UNK_FLAG_2 = 2, // AcPlayer::EndInitialize and SetUnkFlag2IfOutdoor set it, SvProc and netgame clear it;
                        // UpdateDoorExit: the random
                        // action after the door ran
        UNK_FLAG_3 = 3, // AcPlayer::EndDoorExit sets it
        UNK_FLAG_4 = 4, // PlayerStartDoorExit: no door exit
        UNK_FLAG_5 = 5, // Func5C1B5C sets it
    };

    PlayerWork(); // 0x005C9E50
    ~PlayerWork(); // 0x005CA15C

    SvNetPlayerList netPlayerList;        // 0x00000
    AcPlayer* actors[4];                  // 0x29204 the player actors (PlayerSetActor, PlayerGetActor)
    PlayerState states[4];                // 0x29214 the states of the players (PlayerGetState)
    PlayerState savedStates[4];           // 0x292AC copies of the states (PlayerSaveStates; the reset copies the
                                          // cleared states)
    UnknownAAEAD4 flags;                  // 0x29344
    u8 pad_0x29346[2];                    // 0x29346
    PlayerStageWork stage;                // 0x29348
    BitFlag9 unkFlags;                    // 0x2A784
    u8 pad_0x2A786[2];                    // 0x2A786
    PlayerOwnWork own;                    // 0x2A788
    PlayerPocketSlot pocketSlot;          // 0x2A9C4
    ssys::ma::HeapAllocator allocator;    // 0x2A9FC
    // two values from the height of the own player (AcPlayer::EndInitialize, PlayerGetHeight*): above 0 the first sets
    // BsStrcMgr::m_Unknown6B5D; BsWeatherSakura: the petals of the village fade with 1 - the second
    f32 unk_0x2AA04;                      // 0x2AA04
    f32 unk_0x2AA08;                      // 0x2AA08
};
ASSERT_OFFSET(PlayerWork, states, 0x29214);
ASSERT_OFFSET(PlayerWork, flags, 0x29344);
ASSERT_OFFSET(PlayerWork, stage, 0x29348);
ASSERT_OFFSET(PlayerWork, unkFlags, 0x2A784);
ASSERT_OFFSET(PlayerWork, own, 0x2A788);
ASSERT_OFFSET(PlayerWork, pocketSlot, 0x2A9C4);
ASSERT_OFFSET(PlayerWork, allocator, 0x2A9FC);
ASSERT_SIZE(PlayerWork, 0x2AA0C);
extern PlayerWork g_PlayerWork;

// the player of this console (PlayerWork::own; name is ours). The original reads it over the address of own,
// which keeps the offset 0x234 in the load; only some functions of dPlayerApi.cpp and dSvApi.cpp read the member
// directly.
inline SvPlayer* PlayerGetOwnSvPlayer()
{
    const PlayerOwnWork* own = &g_PlayerWork.own;
    return own->pPlayer;
}

// resets the work of all players (the title and the save data apply it)
void PlayerResetAll(); // 0x005C06A4
// resets the flags of unkFlags, the work of the own player and of the stage (from a Thumb veneer)
void PlayerResetOwnWork(); // 0x005C0640
// resets the work of the stage (at the start of each stage)
void PlayerResetStageWork(); // 0x005C0664
