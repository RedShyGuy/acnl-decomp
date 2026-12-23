#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x237C in ModuleMusFossil.cro, offset_to_top 0, 22 entries
class BsFossilPlateMgr : public ::UtlBase<Base>
{
public:
    BsFossilPlateMgr(); // ModuleMusFossil.cro +0x000A14 (import thunk 0x001509F8)
    virtual ~BsFossilPlateMgr(); // ModuleMusFossil.cro +0x000A44 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleMusFossil.cro +0x000FE4 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleMusFossil.cro +0x001080 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleMusFossil.cro +0x000A0C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMusFossil.cro +0x000A04 slot 0x30
    virtual bool Unk0(); // ModuleMusFossil.cro +0x000E90 slot 0x3C
    virtual bool StartInitialize(); // ModuleMusFossil.cro +0x0009E4 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMusFossil.cro +0x0009CC slot 0x44
    virtual bool EndInitialize(); // ModuleMusFossil.cro +0x0003C8 slot 0x48
    virtual bool StartFinalize(); // ModuleMusFossil.cro +0x0009FC slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMusFossil.cro +0x0009F4 slot 0x50
    virtual bool EndFinalize(); // ModuleMusFossil.cro +0x0009EC slot 0x54
};
