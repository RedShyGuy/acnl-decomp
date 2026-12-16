#pragma once

#include "decomp.h"
#include "Ac/dAcSimpleTalkBase.h"

// An object the player reads or talks to with the talk T (an ObjTalkRecept) as a member (class name after the RTTI, the
// rest is ours). The talk gets the object as its demo actor; the index of the demo actor is the argument of the process.
// Instantiations found in the binary (their destructors and GetActorIndex are in dAcSimpleTalk.cpp):
//   AcSimpleTalk<ArtPlateTalkRecept>  typeinfo 0x008CB454  vtable 0x008ED804
//   AcSimpleTalk<BoardRecept>  typeinfo 0x008CB40C  vtable 0x008ED45C
//   AcSimpleTalk<BrochureTalkRecept>  typeinfo 0x008CB460  vtable 0x008ED8A0
//   AcSimpleTalk<DonationBoxTalkRecept>  typeinfo 0x008CB478  vtable 0x008ED9D8
//   AcSimpleTalk<FossilPartsPlateTalkRecept>  typeinfo 0x008CB4CC  vtable 0x008EDE1C
//   AcSimpleTalk<FossilSinglePlateTalkRecept>  typeinfo 0x008CB4D8  vtable 0x008EDEB8
//   AcSimpleTalk<IslandHutPlateTalkRecept>  typeinfo 0x008CB4B4  vtable 0x008EDCE4
//   AcSimpleTalk<MuseumListRecept>  typeinfo 0x008CB43C  vtable 0x008ED6CC
//   AcSimpleTalk<NpcHousePlateTalkRecept>  typeinfo 0x008CB49C  vtable 0x008EDBAC
//   AcSimpleTalk<NpcWanderTalkRecept>  typeinfo 0x008CB46C  vtable 0x008ED93C
//   AcSimpleTalk<PhotoBoxRecept>  typeinfo 0x008CB424  vtable 0x008ED594
//   AcSimpleTalk<PosterTalkRecept>  typeinfo 0x008CB448  vtable 0x008ED768
//   AcSimpleTalk<RecycleSignTalkRecept>  typeinfo 0x008CB484  vtable 0x008EDA74
//   AcSimpleTalk<RentalHaniwaTalkRecept>  typeinfo 0x008CB490  vtable 0x008EDB10
//   AcSimpleTalk<ScreenRecept>  typeinfo 0x008CB418  vtable 0x008ED4F8
//   AcSimpleTalk<ServeTimeRecept>  typeinfo 0x008CB430  vtable 0x008ED630
//   AcSimpleTalk<SignRecept>  typeinfo 0x008CB400  vtable 0x008ED3C0
//   AcSimpleTalk<VersatileFlowTalkRecept>  typeinfo 0x008CB4A8  vtable 0x008EDC48
//   AcSimpleTalk<VersatilePlateTalkRecept>  typeinfo 0x008CB4C0  vtable 0x008EDD80
template <typename T>
class AcSimpleTalk : public ::AcSimpleTalkBase
{
public:
    AcSimpleTalk() : AcSimpleTalkBase(&m_Recept), m_Recept(this) {}
    virtual ~AcSimpleTalk(); // slot 0x00 (deleting dtor: slot 0x04)

    // the argument of the process
    u16 GetActorIndex() override; // slot 0x90

    T m_Recept; // 0x78
};

template <typename T>
AcSimpleTalk<T>::~AcSimpleTalk()
{
    // (only the members are destroyed)
}

template <typename T>
u16 AcSimpleTalk<T>::GetActorIndex()
{
    return GetArg();
}
