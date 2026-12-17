#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"

// RTTI 11AddressBook @ 0x008CB22C
// The base of the books of the fields (VillageBook, DowntownBook, the exhibition books ...; one object of each is made
// by 0x00244210 and kept in the pointers 0x00AB8DF4..). The binary has no vtable of the base (it is abstract); the
// class name is from the RTTI, the slots are unnamed until their user (0x00240240..0x002443xx) is decompiled.
class AddressBook
{
public:
    // (inline: the constructors of the books only set their vptr)
    AddressBook() {}
    // (the destructors of all books are empty)
    virtual ~AddressBook() {}
    virtual void vf_0x08() = 0;
    virtual void vf_0x0C() = 0;
    virtual void vf_0x10() = 0;
    virtual void vf_0x14() = 0;
    // (TourIslandBook enters the position into its table and returns the index of the entry) the default returns 0
    virtual s32 vf_0x18(const nn::math::VEC3* position); // 0x001C0B40
    // (TourIslandBook, AutoCampBook and VillageSpBook clear their tables) the default does nothing
    virtual void vf_0x1C(); // 0x001C0B3C
};
