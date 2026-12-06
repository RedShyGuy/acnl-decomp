#pragma once

#include "decomp.h"
#include "field/dFieldAttribute.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// The waves at the shore: a level 0..1 that rises and falls with the cosine of a time (a period of 150); the water
// part of a shore unit is wet as far as the level reaches (GetShoreAttribute). Member and function names are ours.
// RTTI 9BsWaveMgr @ 0x008CD76C
// vtable 0x008FA578 (vptr 0x008FA580), offset_to_top 0, 22 entries
class BsWaveMgr : public ::UtlBase<Base>
{
public:
    // the period of the waves in units of m_Time
    static const s32 WAVE_PERIOD = 150;

    BsWaveMgr(); // 0x006E1BBC
    virtual ~BsWaveMgr(); // 0x006E1BFC slot 0x00
    // 0x006E1BEC slot 0x04 (deleting dtor)
    oml::framework::Result Calc() override; // 0x006E1B3C slot 0x24
    oml::framework::Result Draw() override; // 0x006E1B34 slot 0x30
    bool StartInitialize() override; // 0x006E1700 slot 0x40
    oml::framework::Result UpdateInitialize() override; // 0x006E16F8 slot 0x44
    bool EndInitialize() override; // 0x006E16E4 slot 0x48
    bool StartFinalize() override; // 0x006E1B24 slot 0x4C
    oml::framework::Result UpdateFinalize() override; // 0x006E1B1C slot 0x50
    bool EndFinalize() override; // 0x006E1AF4 slot 0x54

    static BsWaveMgr* GetInstance(); // 0x006E1B0C
    // the attribute of a water part of a shore unit (s_ShoreAttributes) at an offset from the unit center: WATER where
    // the wave reaches (straight edges: the level times a unit from the edge; corners: the level times a radius around
    // the corner), SAND_16 elsewhere; other attributes are WATER
    FieldAttribute GetShoreAttribute(FieldAttribute attribute, const nn::math::VEC3& offset) const; // 0x006E1708
    // the time of the waves
    void SetTime(f32 time); // 0x006E1B2C

    static BsWaveMgr* s_pInstance;

    f32 m_Time;   // 0x14
    f32 m_Level;  // 0x18 0..1
};
ASSERT_SIZE(BsWaveMgr, 0x1C);
