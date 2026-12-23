#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x3420 in ModuleMuseum.cro, offset_to_top 0, 22 entries
class BsArtPlateMgr : public ::UtlBase<Base>
{
public:
    BsArtPlateMgr(); // ModuleMuseum.cro +0x0023DC (import thunk 0x00150720)
    virtual ~BsArtPlateMgr(); // ModuleMuseum.cro +0x00240C slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleMuseum.cro +0x00290C slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleMuseum.cro +0x0029A8 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleMuseum.cro +0x0023D4 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMuseum.cro +0x0023CC slot 0x30
    virtual bool Unk0(); // ModuleMuseum.cro +0x0027B0 slot 0x3C
    virtual bool StartInitialize(); // ModuleMuseum.cro +0x0023AC slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMuseum.cro +0x002394 slot 0x44
    virtual bool EndInitialize(); // ModuleMuseum.cro +0x001F08 slot 0x48
    virtual bool StartFinalize(); // ModuleMuseum.cro +0x0023C4 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMuseum.cro +0x0023BC slot 0x50
    virtual bool EndFinalize(); // ModuleMuseum.cro +0x0023B4 slot 0x54
};
