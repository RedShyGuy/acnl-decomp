#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The countdown of the Photo Booth (layout photo_box_00 of Layout/photoBox/photo_box.arc, the animation
// photo_box_00_count on the groups G_count_00..02, one for each number); a member of AcPhotoMgr, which calls its
// functions. Class name from the RTTI, all other names are ours.
// RTTI 13PhotoBoxFrame @ 0x008CBA6C
// vtable 0x008EF6B8 (vptr 0x008EF6C0), offset_to_top 0, 3 entries
class PhotoBoxFrame : public ::state::Mode<PhotoBoxFrame>
{
public:
    // the numbers of the countdown (a group for each)
    static const u8 COUNT_NUM = 3;

    // (inline in the owner)
    PhotoBoxFrame() : m_Count(0) {}
    ~PhotoBoxFrame() override; // 0x0023D088 slot 0x00
    // 0x0023D058 (deleting dtor)

    // the next number: the group of m_Count - 1 is set to frame 1 (nothing when the count is not 1..3)
    void CountDown(); // 0x0023CCEC
    // every group at frame 0 (the countdown starts), m_Count 3
    void StartCount(); // 0x0023CD80
    // the layout is drawn on the top screen this frame
    void Register(); // 0x0023CE1C
    // the archive, the layout and the animation; every group at frame 1 (false: the archive could not be read)
    bool Initialize(); // 0x0023CE38
    void Finalize(); // 0x0023CF84
    void Calc(); // 0x0023CFA0
    // every group at frame 1 again, m_Count 3
    void ResetCount(); // 0x0023CFBC

    Layout m_Layout;                              // 0x024 photo_box_00
    ssys::ma::lyt::ArcResAccReader m_ResAccReader; // 0x170
    ssys::ma::lyt::Animation m_Anim;              // 0x3B8 photo_box_00_count
    u8 m_Count;                                   // 0x3E0 the number shown (3..0)

private:
    // the animation at frame on the group of index (bound, set, the layout animated and unbound again)
    void SetCountFrame(u32 index, f32 frame);

    // the groups of the numbers
    static const char* s_CountGroups[COUNT_NUM];
};
ASSERT_OFFSET(PhotoBoxFrame, m_Layout, 0x24);
ASSERT_OFFSET(PhotoBoxFrame, m_ResAccReader, 0x170);
ASSERT_OFFSET(PhotoBoxFrame, m_Anim, 0x3B8);
ASSERT_OFFSET(PhotoBoxFrame, m_Count, 0x3E0);
ASSERT_SIZE(PhotoBoxFrame, 0x3E4);
