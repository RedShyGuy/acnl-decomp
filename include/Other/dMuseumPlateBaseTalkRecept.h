#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvPersonalId.h"

// The talk of the plates in the museum (class name after the RTTI of ModuleMuseum, the rest is ours): the item of the
// plate, the date of its donation and the player who donated it (as words of the message). The class is in
// ModuleMuseum; ArtPlateTalkRecept and FossilSinglePlateTalkRecept (ModuleMusFossil) derive from it, the main program
// destroys it through the import thunk of the destructor.
// vtable +0x35E8 in ModuleMuseum.cro, offset_to_top 0, 72 entries
// vtable +0x3710 in ModuleMuseum.cro, offset_to_top -124, 14 entries
class MuseumPlateBaseTalkRecept : public ::ObjTalkRecept
{
public:
    explicit MuseumPlateBaseTalkRecept(DemoActor* actor); // ModuleMuseum.cro +0x00266C
    virtual ~MuseumPlateBaseTalkRecept(); // ModuleMuseum.cro +0x001D3C (import thunk 0x0014FE38)

    void SetupTalk() override; // ModuleMuseum.cro +0x002608 slot 0x104
    void OnStartTalk() override; // ModuleMuseum.cro +0x002564 slot 0x11C

    SvFgName m_Item;       // 0x102
    SvDate m_DonationDate; // 0x106
    SvPlayerId m_Donor;    // 0x10A
};
ASSERT_SIZE(MuseumPlateBaseTalkRecept, 0x120);
