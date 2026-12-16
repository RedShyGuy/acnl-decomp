#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// RTTI 8AcFtrBed @ 0x008CD41C
// vtable 0x008F9298 (vptr 0x008F92A0), offset_to_top 0, 67 entries
// vtable 0x008F93AC (vptr 0x008F93B4), offset_to_top -104, 4 entries
// vtable 0x008F93C4 (vptr 0x008F93CC), offset_to_top -176, 72 entries
// vtable 0x008F94EC (vptr 0x008F94F4), offset_to_top -300, 14 entries
// the beds: the own player lies down when it walks against the bed (names are ours)
class AcFtrBed : public ::AcFtr
{
public:
    // the frames the player has to walk against the bed before it lies down
    static const u16 LIE_DOWN_WAIT_FRAMES = 10;

    // the result of CheckGetOut (the values of AcPlayer::CheckBedSideRight / CheckBedSideLeft)
    enum GetOutResult
    {
        GET_OUT_FAIL = 0,     // the player cannot get out there (FTR_BED_FAIL)
        GET_OUT_NONE = 1,     // (ftr::CheckBedGetOutRight/Left) no bed at the position
        GET_OUT_TURN_OVER = 2, // the bed (or a bed next to it) goes on there (FTR_BED_TURN_PREPARE)
        GET_OUT_STAND_UP = 3,  // the place is free (FTR_BED_STANDUP_PREPARE)
    };

    ~AcFtrBed() override; // 0x00631F14 slot 0x00
    // 0x00631F04 slot 0x04 (deleting dtor)
    bool OnModelBuilt() override;             // 0x00631BB0 slot 0xB0
    bool OnCalc() override;                   // 0x0063191C slot 0xB8
    bool PlayMoveSound(bool isPush) override; // 0x006319F8 slot 0xF8

    // the animation goes on in this frame (m_IsAnimKept; called from 0x004E7A8C; the same as AcFtrChair::KeepAnim)
    void KeepAnim(); // 0x00631B98
    // the own player lies down on the bed when it has walked against it for LIE_DOWN_WAIT_FRAMES
    // (PlayerStartFtrBedLiedownPrepare; the invisible bed and couch of the Dream Suite call ModuleDream)
    void UpdateLieDown(); // 0x00631668
    // (the side of the bed at position + offset turned by angle, from 0x004E4614 / 0x004E4A94; checker is their object
    // and is not used) GetOutResult
    s32 CheckGetOut(void* checker, const nn::math::VEC3* position, const math::Angle16* angle,
                    const nn::math::VEC3* offset, bool checkNpcs); // 0x00631C7C

    // (inline copies) the units of the bed after the shape (local offsets, SHAPE_2X1: one, SHAPE_2X2: two; units has
    // two places; the number) / the two units beside the bed the player lies down from / the one of them nearer to
    // position
    DECOMP_NOINLINE u32 GetBedUnits(FtrUnitList::Unit* units);                      // 0x007607CC
    DECOMP_NOINLINE u32 GetAccessUnits(FtrUnitList::Unit* units);                   // 0x007609FC
    DECOMP_NOINLINE FtrUnitList::Unit GetNearAccessUnit(const nn::math::VEC3* position); // 0x00760938

    u16 m_LieDownWait; // 0x834 the frames the player walks against the bed
    u8 _836[2];
};
ASSERT_SIZE(AcFtrBed, 0x838);
