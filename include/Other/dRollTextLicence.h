#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "script/dRenderGarden.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class TextBox;
} // namespace lyt
} // namespace nw
namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// The end of the credits (crdt_licence.bclyt): the copyright notice comes in (SYS_2D_UI_COPYRIGHT_NOTICE), fades over
// to the copyright line (SYS_2D_UI_COPYRIGHT) and goes out; then the machine waits (Idle). Class name from the RTTI,
// the state names from the table, all other names are ours.
// RTTI 15RollTextLicence @ 0x008CC13C
// vtable 0x008F1F28 (vptr 0x008F1F30), offset_to_top 0, 3 entries
class RollTextLicence : public ::state::Mode<RollTextLicence>
{
public:
    static const u32 TEXT_LENGTH = 100;
    // the frames a text stays before it fades out / goes out
    static const s32 SHOW_FRAMES = 40;

    // (inline in the constructor of BsMenuWhatTreeIsThisTree)
    RollTextLicence() : m_Text0(TEXT_LENGTH), m_Text1(TEXT_LENGTH), m_Timer(0), m_Unknown0x39C(0) {}
    // 0x002A30A4 (deleting dtor)
    ~RollTextLicence() {} // 0x002A30F4

    void Draw(); // 0x002A2E1C
    void Initialize(ssys::ma::lyt::ArcResAccReader* reader); // 0x002A2E38
    void Calc(); // 0x002A3014
    void Finalize(); // 0x002A309C

    bool IsIdle() const { return GetState() == &RollTextLicence::State_Idle; }

    // the states (names from the table)
    void State_Idle(); // 0x002A2B58
    void Trans_Idle(); // 0x002A2B5C
    void State_In(); // 0x002A289C
    void Trans_In(); // 0x002A2914
    void State_FadeOut(); // 0x002A2D30
    void Trans_FadeOut(); // 0x002A2DBC
    void State_FadeIn(); // 0x002A2B60
    void Trans_FadeIn(); // 0x002A2BD8
    void State_Out(); // 0x002A2A6C
    void Trans_Out(); // 0x002A2AF8

    static const Info s_StateInfos[5]; // 0x0087AD3C

private:
    // (inline) both texts show the SYS_2D_UI text
    void SetText(u32 label);
    // (inline) the group of the layout with the animation plays from the start
    void StartAnimation(ssys::ma::lyt::Animation* anim);
    // (inline) the animation of the group plays; true when it is done (then it is unbound)
    bool UpdateAnimation(ssys::ma::lyt::Animation* anim);

public:
    ::Layout m_Layout;                          // 0x024
    ssys::ma::lyt::Animation m_InAnim;          // 0x170 crdt_licence_in
    ssys::ma::lyt::Animation m_FadeInAnim;      // 0x198 crdt_licence_fade_in
    ssys::ma::lyt::Animation m_FadeOutAnim;     // 0x1C0 crdt_licence_fade_out
    ssys::ma::lyt::Animation m_OutAnim;         // 0x1E8 crdt_licence_out
    script::RenderGarden m_Text0;               // 0x210 T_licence_00
    script::RenderGarden m_Text1;               // 0x2D4 T_licence_01
    s32 m_Timer;                                // 0x398 the frames before the fade out / the out
    u32 m_Unknown0x39C;                         // 0x39C (only cleared)
};
ASSERT_OFFSET(RollTextLicence, m_Layout, 0x24);
ASSERT_OFFSET(RollTextLicence, m_InAnim, 0x170);
ASSERT_OFFSET(RollTextLicence, m_OutAnim, 0x1E8);
ASSERT_OFFSET(RollTextLicence, m_Text0, 0x210);
ASSERT_OFFSET(RollTextLicence, m_Timer, 0x398);
ASSERT_SIZE(RollTextLicence, 0x3A0);
