#pragma once

#include "decomp.h"
#include "Bs/dBsScene.h"

// the static object of the start of the game at 0x00AB8F30, not decompiled yet (the class and its names are ours)
class BootSequence
{
public:
    static BootSequence* GetInstance(); // 0x00313AE8
    // runs the steps of the start; true when all of them are done
    bool Initialize(); // 0x00109C10
    void Calc(); // 0x00109CC0
    // (both empty and out of line: ScBoot calls them, armlink replaced the calls by nops; no address)
    void Draw();
    void Wait();
};

// RTTI 6ScBoot @ 0x008CD308
// vtable 0x008F8CA4 (vptr 0x008F8CAC), offset_to_top 0, 17 entries
// the scene of the start of the game (Thumb code but vf_0x40; all names but the class are ours)
class ScBoot : public ::BsScene
{
public:
    ScBoot(); // (inline in its factory Process::Create<ScBoot> 0x007F2F7C; the class is not written yet)
    virtual ~ScBoot();
    virtual oml::framework::Result Initialize(); // 0x00114435 slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x0011447F slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual bool CanCalc() const; // 0x00114411 slot 0x20 | slot vf_0x20 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x00114471 slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x00114427 slot 0x30 | slot vf_0x30 of oml::framework::Process
    oml::framework::Result vf_0x40(); // 0x00758BD8 slot 0x40
};
