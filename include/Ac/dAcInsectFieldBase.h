#pragma once

#include "decomp.h"
#include "Ac/dAcInsectCommon.h"
#include "Ac/dAcInsectCatcher.h"
#include "nn/math/math_Vector3.h"

// RTTI 17AcInsectFieldBase @ 0x008CC418
// vtable 0x0083FB4C (vptr 0x0083FB54), offset_to_top 0, 56 entries
// vtable 0x0083FE90 (vptr 0x0083FE98), offset_to_top 0, 56 entries
// vtable 0x008401D4 (vptr 0x008401DC), offset_to_top 0, 56 entries
// vtable 0x00840604 (vptr 0x0084060C), offset_to_top 0, 56 entries
// vtable 0x008F2EE8 (vptr 0x008F2EF0), offset_to_top 0, 56 entries
// vtable 0x008F2FF8 (vptr 0x008F3000), offset_to_top -464, 11 entries
// vtable 0x0083FE58 (vptr 0x0083FE60), offset_to_top -468, 11 entries
// vtable 0x008404E0 (vptr 0x008404E8), offset_to_top -476, 11 entries
// vtable 0x00840910 (vptr 0x00840918), offset_to_top -484, 11 entries
// vtable 0x0084019C (vptr 0x008401A4), offset_to_top -496, 11 entries
class AcInsectFieldBase : public ::AcInsectCommon
{
public:
    AcInsectFieldBase(); // ctor address unknown
    virtual ~AcInsectFieldBase(); // 0x002C41A8 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x002C4194 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual bool CanCalc() const; // 0x002C2E7C slot 0x20 | slot vf_0x20 of oml::framework::Process
    virtual void HandleCalcResult(oml::framework::Result); // 0x002C335C slot 0x28 | slot vf_0x28 of oml::framework::Process
    virtual bool CanDraw() const; // 0x002C40EC slot 0x2C | slot vf_0x2C of oml::framework::Process
    virtual void vf_0x4C(); // 0x002D5EF0 slot 0x4C | virtual slot, introduced by AcObjectBase
    virtual void vf_0x64(); // 0x002C3F48 slot 0x64 | virtual slot, introduced by AcObjectBase
    virtual void vf_0x68(); // 0x002AC8E8 slot 0x68 | virtual slot, introduced by AcObjectBase
    virtual void vf_0x78(); // 0x002C4118 slot 0x78 | virtual slot, introduced by AcObjectBase
    virtual void vf_0x7C(); // 0x002C341C slot 0x7C | virtual slot, introduced by AcObjectBase
    virtual void vf_0x80(); // 0x002C3E4C slot 0x80 | virtual slot, introduced by AcObjectBase
    virtual void vf_0x84(); // 0x0071F89C slot 0x84 | virtual slot, introduced by AcObjectBase
    virtual void vf_0x88(); // 0x002C3CE4 slot 0x88 | virtual slot, introduced by AcObjectBase
    virtual void vf_0x90(); // 0x0071F7CC slot 0x90 | virtual slot, introduced by AcInsectCommon
    virtual void vf_0x98(); // 0x002C3070 slot 0x98 | virtual slot, introduced by AcInsectCommon
    virtual void vf_0x9C(); // 0x002C3284 slot 0x9C | virtual slot, introduced by AcInsectCommon
    virtual void vf_0xA0(); // 0x002C4114 slot 0xA0 | virtual slot, introduced by AcInsectFieldBase
    virtual void vf_0xA4(); // 0x00521750 slot 0xA4 | virtual slot, introduced by AcInsectFieldBase
    // (BsInsectFieldMgr: the insect goes away (in weather it does not like, at events); meaning unknown)
    virtual void vf_0xA8(); // 0x002C2F3C slot 0xA8 | virtual slot, introduced by AcInsectFieldBase
    virtual void vf_0xAC(); // 0x002C3DE4 slot 0xAC | virtual slot, introduced by AcInsectFieldBase
    // (BsInsectFieldMgr: a player came near at position; the insect flees)
    virtual void vf_0xB0(const nn::math::VEC3* position, u8 player); // 0x002C3F44 slot 0xB0 | virtual slot, introduced by AcInsectFieldBase
    // (the state for BsInsectFieldMgr::NetInsectState::state)
    virtual u32 vf_0xB4(); // 0x002C3A8C slot 0xB4 | virtual slot, introduced by AcInsectFieldBase
    // (BsInsectFieldMgr stops the insect when it is set and its net state is free; meaning unknown)
    virtual bool vf_0xB8(); // 0x002C3B1C slot 0xB8 | virtual slot, introduced by AcInsectFieldBase
    virtual void vf_0xBC(); // 0x002C3F14 slot 0xBC | virtual slot, introduced by AcInsectFieldBase
    virtual void vf_0xC0(); // 0x002C3340 slot 0xC0 | virtual slot, introduced by AcInsectFieldBase
    virtual void vf_0xC4(); // 0x002C3C10 slot 0xC4 | virtual slot, introduced by AcInsectFieldBase
    virtual void vf_0xC8(); // 0x002C3758 slot 0xC8 | virtual slot, introduced by AcInsectFieldBase
    virtual void vf_0xCC(); // 0x002C3F3C slot 0xCC | virtual slot, introduced by AcInsectFieldBase
    virtual void vf_0xD0(); // 0x002C3280 slot 0xD0 | virtual slot, introduced by AcInsectFieldBase
    virtual void vf_0xD4(); // 0x002C3320 slot 0xD4 | virtual slot, introduced by AcInsectFieldBase
    virtual void vf_0xD8(); // 0x002C3A98 slot 0xD8 | virtual slot, introduced by AcInsectFieldBase
    virtual void vf_0xDC(); // 0x002C3A94 slot 0xDC | virtual slot, introduced by AcInsectFieldBase

    struct Link;

    // (the members that BsInsectFieldMgr reads; names are ours)
    u8 m_Serial;                   // 0x18C the serial of BsInsectFieldMgr::ListInsectEntry
    u8 _unk18D[3];
    u8 _unk190[0x1B0 - 0x190];
    Link* m_pLinks;                // 0x1B0 the links that the insect entered (EnterLink)
    InsectCatcher* m_pCatcher;     // 0x1B4 the catcher that holds the insect (InsectCatcher::Catch)
    u8 _unk1B8[0x1C8 - 0x1B8];
    u8 m_ShowState;                // 0x1C8 (BsShowMgr: 2 while it is shown, 1 and 3 other steps; meanings unknown)
    u8 m_Unknown1C9;               // 0x1C9 (BsShowMgr clears it with m_ShowState)
    u8 _unk1CA[2];
    u8 m_Unknown1CC;               // 0x1CC (BsShowMgr: the insect is shown only while it is 0)
    u8 _unk1CD[3];

    // (game code, not decompiled yet; names are ours) a slot that the insect enters itself into while it is shown
    // (BsShowMgr keeps one per player)
    struct Link
    {
        DECOMP_NOINLINE Link() : pInsect(NULL), pNext(NULL) {} // 0x002C40BC
        DECOMP_NOINLINE ~Link(); // 0x002C40CC

        AcInsectFieldBase* pInsect; // 0x0
        Link* pNext;                // 0x4 the next link of the insect
    };
    void LeaveLink(Link* link); // 0x002C35A0
    void EnterLink(Link* link); // 0x002C3324
    void Func2C3F20(); // 0x002C3F20
    // the insect is put at a position (BsShowMgr: the left hand of the player that shows it)
    void Func2C3D24(const nn::math::VEC3* position); // 0x002C3D24
};
