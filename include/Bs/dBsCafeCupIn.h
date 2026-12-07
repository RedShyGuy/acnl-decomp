#pragma once

#include "decomp.h"
#include "Bs/dBsGeneralObj.h"
#include "g3d/dMaterialAnim.h"

// A general object with the material animation "milk_round" of its file (a cup of the café; names are ours, after
// the class): it plays its last skeletal animation and the material animation from the start.
// RTTI 11BsCafeCupIn @ 0x008CB240
// vtable 0x008EC7B8 (vptr 0x008EC7C0), offset_to_top 0, 25 entries
class BsCafeCupIn : public ::BsGeneralObj
{
public:
    BsCafeCupIn(); // 0x001C28A0
    virtual ~BsCafeCupIn(); // slot 0x00 (deleting: slot 0x04)
    bool EndInitialize() override; // 0x001C268C slot 0x48
    bool StartFinalize() override; // 0x001C283C slot 0x4C

    // an object as a child of parent (see BsGeneralObj::Create)
    static oml::framework::Process* Create(oml::framework::Process* parent, const Param* param,
                                           const nn::math::VEC3* position,
                                           const math::Angle16Vec3* rotation); // 0x001C285C

    g3d::MaterialAnim m_MaterialAnim; // 0x214 "milk_round"
};
ASSERT_SIZE(BsCafeCupIn, 0x234);
