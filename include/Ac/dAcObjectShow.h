#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "Other/dActor.h"
#include "Resource/dResourceGetSklMat.h"
#include "Sv/dSvFgName.h"


// RTTI 12AcObjectShow @ 0x008CB3E0
// vtable 0x008ED2C4 (vptr 0x008ED2CC), offset_to_top 0, 19 entries
// vtable 0x008ED31C (vptr 0x008ED324), offset_to_top -72, 9 entries
// vtable 0x008ED370 (vptr 0x008ED378), offset_to_top -852, 11 entries
class AcObjectShow : public ::Actor, public ::ResourceGetSklMat
{
public:
    AcObjectShow(); // ctor address unknown
    virtual ~AcObjectShow(); // 0x001F7A8C slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x001F7A78 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x001F778C slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x001F790C slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x001F7820 slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x001F7638 slot 0x30 | slot vf_0x30 of oml::framework::Process
    virtual void vf_0x44(); // 0x001F6494 slot 0x44 | virtual slot, introduced by AcObjectShow
    virtual void vf_0x48(); // 0x002F71F4 slot 0x48 | virtual slot, introduced by AcObjectShow

    // (game code, not decompiled yet; name is ours) shows an item (a fish or an insect) at a position, turned by rotationY,
    // scaled, with an offset (BsShowMgr; the parameters from Insect/InsectFishShowParam.bin)
    void Show(const SvFgName* item, const nn::math::VEC3* position, s16 rotationY, f32 scale,
              const nn::math::VEC3* offset); // 0x001F6E00
    // (the same; names after the addresses, BsShowMgr calls them) the item of the encyclopedia
    void Func1F5668(const SvFgName* item); // 0x001F5668
    // the item in the hand at position (rotation: ShowParam::rotationY; rotationY counts if hasRotation)
    bool ShowAt(const SvFgName* item, const nn::math::VEC3* position, const nn::math::VEC3* scale, s32 rotation, s32 rotationY,
                bool hasRotation); // 0x001F5BDC
    // the position of the shown item (NULL: none; *value: a value of the states 4 and 5)
    const nn::math::VEC3* Func1F6418(u8* value); // 0x001F6418
    // the item is let go at position (a fish, a sea creature or their eggs / an insect)
    void ReleaseFish(const SvFgName* item, const nn::math::VEC3* position, const nn::math::VEC3* target,
                     bool isFishShown); // 0x001F68B0
    bool ReleaseInsect(const SvFgName* item, const nn::math::VEC3* position); // 0x001F7490

    // (the members that BsShowMgr reads; names are ours)
    u32 _unk98[(0x20C - 0x98) / 4];
    SvFgName m_Item;      // 0x20C
    u32 _unk210[(0x248 - 0x210) / 4];
    u8 m_State;           // 0x248 0: nothing is shown
    u8 _unk249[3];
};
ASSERT_OFFSET(AcObjectShow, m_Item, 0x20C);
ASSERT_OFFSET(AcObjectShow, m_State, 0x248);
