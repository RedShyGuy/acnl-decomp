#pragma once

#include "decomp.h"
#include "Other/dDemoActor.h"
#include "Sound/dSoundLabel.h"
#include "math/dAngle16.h"

// The base of the structures of the field (class name after the RTTI, all other names are ours). The class lives in
// ModuleOutdoor (vtable +0x98040, offset_to_top 0, 54 entries); AcStrcCampingCar of code.bin derives from it and reaches
// its functions through the import table of static.crs. The vtable of AcStrcCampingCar has code.bin copies of the inline
// functions of the header (0x78, 0x88, 0x90 and the empty slots), and the import of the others (0x50, 0x58, 0x84, 0x9C,
// 0xA0, 0xC4, 0xD0, 0xD4).
class AcStrc : public ::DemoActor
{
public:
    class Recept;

    // what vf_0xC8 writes (the module and AcStrcCampingCar fill it alike; meanings unknown)
    struct InfoC8
    {
        math::Angle16 angle; // 0x0 the angle of the kind (AcStrcGetKindAngle)
        u8 kind;             // 0x2
        SeID sound;          // 0x4
        u8 value;            // 0x8 the value of the kind (AcStrcGetKindValue)
    };
    // what vf_0xCC writes
    struct InfoCC
    {
        u8 kind;  // 0x0
        u8 value; // 0x1 the value of the kind (AcStrcGetKindValue)
    };

    // (code.bin calls it through the static.crs thunk 0x001500D8; the address is not written as the address of the
    // declaration, because check.py would then compare the stub of the module with the thunk)
    AcStrc(); // ModuleOutdoor.cro +0x04B970
    // (code.bin: through the static.crs thunk 0x001500E0)
    virtual ~AcStrc(); // ModuleOutdoor.cro +0x04B92C slot 0x00
    // (the overrides of DemoActor; the module copies of the inline slots 0x3C..0x44 of Actor/DemoActor are not listed)
    // bit 0 of the flags at 0x7C or a flag of BsStrcMgr (0x6ACD)
    bool vf_0x48(DemoActor* actor) override; // ModuleOutdoor.cro +0x07E778 slot 0x48
    void vf_0x50(u8 message, netgame::PlayerNo player) override; // ModuleOutdoor.cro +0x060658 slot 0x50
    // the talk position (m_TalkPosition)
    const nn::math::VEC3_* vf_0x58() override; // ModuleOutdoor.cro +0x07E678 slot 0x58
    // (introduced by AcStrc; true once the structure has started: BsStrcMgr::UpdateInitialize waits for it)
    virtual bool vf_0x78() { return true; } // 0x00758AB4 slot 0x78 | the module has its own at ModuleOutdoor.cro +0x07E770
    virtual void vf_0x7C(u32 a, u32 b); // ModuleOutdoor.cro +0x05FF78 slot 0x7C
    virtual bool vf_0x80(); // ModuleOutdoor.cro +0x05FF6C slot 0x80
    virtual void vf_0x84(); // ModuleOutdoor.cro +0x05FF80 slot 0x84
    // (AcPlayer::TryStartStrcAction: true when the player starts ROD_FISH_SHOW at the structure; meaning unknown)
    virtual bool vf_0x88() { return false; } // 0x00758AAC slot 0x88 | the module has its own at ModuleOutdoor.cro +0x07E688
    virtual void vf_0x8C() {} // 0x005BF3F0 slot 0x8C | the module has its own at ModuleOutdoor.cro +0x05FEE8
    // (AcPlayer::StartFaceCutoutCamera: true when the structure gives the camera its own position, Func1502C8;
    // AcPlayer::TryStartStrcAction: the player puts its face into it with SIGNBOARD_WAIT = a face cutout standee)
    virtual bool vf_0x90() { return false; } // 0x00758AA4 slot 0x90 | the module has its own at ModuleOutdoor.cro +0x07E680
    virtual void vf_0x94() {} // 0x005BF3F4 slot 0x94 | the module has its own at ModuleOutdoor.cro +0x05FF84
    virtual void vf_0x98() {} // 0x005BF3E4 slot 0x98 | the module has its own at ModuleOutdoor.cro +0x05FAF8
    // fills out (the structures with a model write it first; meaning of the rest unknown)
    virtual void vf_0x9C(void* out); // ModuleOutdoor.cro +0x05FAF0 slot 0x9C
    // (meaning ours) whether the structure casts a shadow on the shadow map (BsShadowMapMgr)
    virtual bool vf_0xA0(); // ModuleOutdoor.cro +0x07E7AC slot 0xA0
    virtual void vf_0xA4() {} // 0x005BF400 slot 0xA4 | the module has its own at ModuleOutdoor.cro +0x060654
    virtual void vf_0xA8() {} // 0x005BF3FC slot 0xA8 | the module has its own at ModuleOutdoor.cro +0x060648
    virtual void vf_0xAC() {} // 0x005BF3F8 slot 0xAC | the module has its own at ModuleOutdoor.cro +0x060644
    virtual void vf_0xB0() {} // 0x005BF3E0 slot 0xB0 | the module has its own at ModuleOutdoor.cro +0x05FAF4
    virtual void vf_0xB4() {} // 0x005BF3E8 slot 0xB4 | the module has its own at ModuleOutdoor.cro +0x05FAFC
    virtual void vf_0xB8() {} // 0x005BF3DC slot 0xB8 | the module has its own at ModuleOutdoor.cro +0x05FAEC
    virtual void vf_0xBC() {} // 0x005BF3D8 slot 0xBC | the module has its own at ModuleOutdoor.cro +0x05FAE8
    virtual void vf_0xC0() {} // 0x005BF3EC slot 0xC0 | the module has its own at ModuleOutdoor.cro +0x05FCDC
    virtual bool vf_0xC4(); // ModuleOutdoor.cro +0x06064C slot 0xC4
    virtual void vf_0xC8(InfoC8* out); // ModuleOutdoor.cro +0x05FF88 slot 0xC8
    virtual void vf_0xCC(InfoCC* out); // ModuleOutdoor.cro +0x05FFD4 slot 0xCC
    virtual void vf_0xD0(); // ModuleOutdoor.cro +0x05FF74 slot 0xD0
    virtual void vf_0xD4(); // ModuleOutdoor.cro +0x05FF7C slot 0xD4

    // (the constructor of the module: 252 at 0x66, a null member function pointer at 0x74, -1 at 0x80, 1 at 0x89)
    u8 m_StructureId;                   // 0x66 the structure (StructureId; from the argument of the process)
    nn::math::VEC3_ m_TalkPosition;     // 0x68 (AcStrcSetTalkPosition; slot 0x58 of the module returns it)
    u8 m_UnknownAcStrc74[0x13];         // 0x74 a member function pointer, flags at 0x7C, -1 at 0x80
    u8 m_UnknownAcStrc87;               // 0x87 (AcStrcCampingCar::Calc calls AcStrcFunc1500D0 while it is set)
    u8 m_UnknownAcStrc88[2];            // 0x88 (UtlBase<AcStrc> keeps its flags at 0x8A)
};
ASSERT_OFFSET(AcStrc, m_StructureId, 0x66);
ASSERT_OFFSET(AcStrc, m_TalkPosition, 0x68);
ASSERT_OFFSET(AcStrc, m_UnknownAcStrc87, 0x87);

// (ModuleOutdoor, reached through the import thunks of static.crs; names are ours) the index of the demo actor from the
// unit of the position, then a reach of 48 (EndInitialize)
void AcStrcSetupDemoActor(AcStrc* strc); // 0x001500A0 (ModuleOutdoor +0x04BCD4)
// the position to talk at (0x68)
void AcStrcSetTalkPosition(AcStrc* strc, const nn::math::VEC3* position); // 0x001500A8 (ModuleOutdoor +0x04B90C)
// the structure, its flags and its position from the argument of the process (StartInitialize)
void AcStrcSetupFromArg(AcStrc* strc); // 0x001500B8 (ModuleOutdoor +0x04B9CC)
// the angle / a byte of a kind in a table of the module (eight bytes per kind; meanings unknown)
math::Angle16 AcStrcGetKindAngle(u32 kind); // 0x001500C0 (ModuleOutdoor +0x04AE78)
u8 AcStrcGetKindValue(u32 kind); // 0x001500C8 (ModuleOutdoor +0x04AE64)
// calls the member function pointer at 0x74 when it is set, else counts down a counter of the module (meaning unknown)
void AcStrcFunc1500D0(AcStrc* strc); // 0x001500D0 (ModuleOutdoor +0x04ADBC)
