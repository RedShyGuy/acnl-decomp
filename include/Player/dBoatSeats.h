#pragma once

#include "types.h"
#include "decomp.h"

// the seats of the players on Kapp'n's boat (netgame::g_UnknownA83000; a seat per player number, -1: none; the guests
// ask the host for a seat with packet PACKET_BOAT_SEAT; names are ours)
struct BoatSeats
{
    static const u32 SEAT_NUM = 4;

    BoatSeats(); // 0x005C0CD4

    // the seat of the player (-1: none)
    s32 Get(u32 player) const { return m_Seats[player] < static_cast<s32>(SEAT_NUM) ? m_Seats[player] : -1; }
    // a player has a seat
    bool IsAnySeated() const
    {
        for (u32 i = 0; i < SEAT_NUM; i++) {
            if (static_cast<u32>(m_Seats[i]) < SEAT_NUM) {
                return true;
            }
        }
        return false;
    }
    // the seat of the player is set (a player number of 4 and more is ignored)
    DECOMP_NOINLINE void Set(u32 player, u32 seat); // 0x005C0BC0
    // the body of Set (ARMCC embeds it in Assign)
    DECOMP_ALWAYS_INLINE void SetImpl(u32 player, u32 seat)
    {
        if (player < SEAT_NUM) {
            m_Seats[player] = seat % SEAT_NUM;
        }
    }
    // the player keeps its seat or gets the first free one (returned)
    DECOMP_NOINLINE s32 Assign(u32 player); // 0x005C0BD0
    // the player gives its seat up
    DECOMP_NOINLINE void Clear(u32 player); // 0x005C0CC4

    s8 m_Seats[SEAT_NUM]; // 0x0
};
ASSERT_SIZE(BoatSeats, 0x4);

// the data of packet PACKET_BOAT_SEAT (names are ours)
struct BoatSeatPacket
{
    enum Kind
    {
        KIND_REQUEST = 0, // a guest asks the host for a seat
        KIND_SET = 1,     // the host gives a player its seat
        KIND_CLEAR = 2,   // a player gave its seat up
    };

    u8 player : 2;
    u8 seat : 2;
    u8 kind : 2;
};
ASSERT_SIZE(BoatSeatPacket, 0x1);
