#pragma once

#include "decomp.h"
#include "collision/dWorld.h"
#include "Other/dBase.h"

// The collision world of the objects of the field (names are ours): the bodies are added each frame and tested in pairs
// against each other by CheckBodies.
// RTTI 13BsObjCheckMgr @ 0x008CB964
// vtable 0x008EF044 (vptr 0x008EF04C), offset_to_top 0, 16 entries
class BsObjCheckMgr : public ::Base
{
public:
    BsObjCheckMgr(); // 0x00225C00
    virtual ~BsObjCheckMgr(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Initialize() override; // 0x00225BA0 slot 0x0C
    oml::framework::Result Finalize() override; // 0x00225BE8 slot 0x18
    oml::framework::Result Calc() override; // 0x00225BD4 slot 0x24
    oml::framework::Result Draw() override; // 0x00225B98 slot 0x30

    static BsObjCheckMgr* s_pInstance;

    collision::World m_World; // 0x14
};
ASSERT_SIZE(BsObjCheckMgr, 0x1AC);

// (game code, not decompiled yet; name is ours) the test of a pair of bodies of the world of BsObjCheckMgr
void CheckBodies(collision::World::Body* a, collision::World::Body* b); // 0x0016F18C
