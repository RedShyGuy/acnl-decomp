#pragma once

#include "decomp.h"
#include "Other/dMenuBase.h"
#include "script/dRenderGarden.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "ssys/ma/lyt/dLayout.h"
#include "state/dMode.h"
#include "Sv/dSvMyDesign.h"

// The reader of the QR codes of designs (the camera image, the read design and its name). Class name from the RTTI, all
// other names are ours.
// vtable +0x26840 in ModuleShop.cro, offset_to_top 0, 25 entries
// vtable +0x268AC in ModuleShop.cro, offset_to_top -40, 3 entries
class BsMenuQRReader : public ::MenuBase, public ::state::Mode<BsMenuQRReader>
{
public:
    BsMenuQRReader(); // (inline in its factory 0x007EEB38, see Other/dProcessTables.cpp)
    virtual ~BsMenuQRReader(); // ModuleShop.cro +0x0129A8 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleShop.cro +0x005470 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleShop.cro +0x005D58 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleShop.cro +0x005C14 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleShop.cro +0x0053FC slot 0x30

    ssys::ma::lyt::Layout m_Layout;             // 0x004C QR
    ssys::ma::lyt::Layout m_BgLayout;           // 0x0198 QR_bg
    ssys::ma::lyt::Layout m_BgLayout2;          // 0x02E4 QR_bg (wider)
    ssys::ma::lyt::Layout m_WhiteLayout;        // 0x0430 QR_white
    ssys::ma::lyt::ArcResAccReader m_Reader;    // 0x057C Layout/QR/qr.arc
    ssys::ma::lyt::Animation m_CameraInAnim;    // 0x07C4 QR_in_camera (G_camera)
    ssys::ma::lyt::Animation m_NameInAnim;      // 0x07EC QR_in_camera (G_name)
    ssys::ma::lyt::Animation m_LoopAnim;        // 0x0814 QR_loop
    ssys::ma::lyt::Animation m_InAnim;          // 0x083C QR_in
    ssys::ma::lyt::Animation m_OutAnim;         // 0x0864 QR_out
    ssys::ma::lyt::Animation m_FadeOutAnim;     // 0x088C QR_fade_out
    ssys::ma::lyt::Animation m_FadeInAnim;      // 0x08B4 QR_fade_in
    ssys::ma::lyt::Animation m_BgInAnim;        // 0x08DC QR_bg_in
    ssys::ma::lyt::Animation m_BgOutAnim;       // 0x0904 QR_bg_out
    ssys::ma::lyt::Animation m_BgInAnim2;       // 0x092C QR_bg_in
    ssys::ma::lyt::Animation m_BgOutAnim2;      // 0x0954 QR_bg_out
    ssys::ma::lyt::Animation m_WhiteInAnim;     // 0x097C QR_white_in
    ssys::ma::lyt::Animation m_WhiteOutAnim;    // 0x09A4 QR_white_out
    u32 m_Unknown0x9CC;                         // 0x09CC
    u32 m_Unknown0x9D0;                         // 0x09D0
    script::RenderGarden m_NameText;            // 0x09D4 T_name
    SvMyDesign m_Design;                        // 0x0A98
    u8 m_Unknown0x1308;                         // 0x1308
    u8 m_Unknown0x1309;                         // 0x1309
    u8 m_Unknown0x130A;                         // 0x130A
    u8 m_Unknown0x130B;                         // 0x130B
    u8 m_Unknown0x130C;                         // 0x130C
    u8 m_Unknown0x130D;                         // 0x130D
    u8 m_Unknown0x130E;                         // 0x130E
    u8 m_Unknown0x130F;                         // 0x130F
    u32 m_Unknown0x1310;                        // 0x1310
    u32 m_Unknown0x1314;                        // 0x1314
    u32 m_Unknown0x1318;                        // 0x1318
    u32 m_Unknown0x131C;                        // 0x131C
    u32 m_Unknown0x1320;                        // 0x1320
    u32 m_Unknown0x1324;                        // 0x1324
    u32 m_Unknown0x1328;                        // 0x1328
    u32 m_Unknown0x132C;                        // 0x132C
};
ASSERT_OFFSET(BsMenuQRReader, m_Reader, 0x57C);
ASSERT_OFFSET(BsMenuQRReader, m_CameraInAnim, 0x7C4);
ASSERT_OFFSET(BsMenuQRReader, m_NameText, 0x9D4);
ASSERT_OFFSET(BsMenuQRReader, m_Design, 0xA98);
ASSERT_OFFSET(BsMenuQRReader, m_Unknown0x1308, 0x1308);
ASSERT_SIZE(BsMenuQRReader, 0x1330);
