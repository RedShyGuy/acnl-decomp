#pragma once

#include "decomp.h"
#include "Other/dDragIconNode.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"

struct SvMail;
namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// The icon of a letter in a slot of the letter windows (the mailbox, the letters of the item window ...): its own layout
// ltr_icon with the picture of the letter, chosen by a frame of the animation of the window (the kind of the letter,
// opened, with a present ...). Class name from the RTTI, the slot names after DragIconNode, the others are ours.
// RTTI 18LetterDragIconNode @ 0x008CC85C
// vtable 0x008F4744 (vptr 0x008F474C), offset_to_top 0, 29 entries
class LetterDragIconNode : public ::DragIconNode
{
public:
    LetterDragIconNode(); // 0x002E3D78
    // 0x002E3DC0 (deleting dtor)
    ~LetterDragIconNode(); // 0x002E3E20 slot 0x00
    void SetSounds(bool isOn) // 0x002E3D44 slot 0x50
    {
        m_Se = SE_SYS_ITEM_ICON_ACTIVE;
        m_SoundEnabled = true;
        m_SoundMode = true;
        m_SeOk = isOn ? SE_SYS_ITEM_ICON_SELECTED : SE_SYS_ITEM_ICON_MARKING_ON;
        m_OkSoundEnabled = true;
    }

    // the icon is shown and usable (or hidden and unusable)
    void SetIconVisible(bool visible); // 0x002E3908
    // the picture of the letter (an empty letter hides the icon)
    void SetMail(const SvMail* mail); // 0x002E393C
    // the icon of m_pMail
    void Update(); // 0x002E3B34
    // the icon looks disabled and takes neither touches nor drops (or is usable again)
    void SetDisabled(bool disabled); // 0x002E3B9C
    // the layout ltr_icon is built from the archive of the window; the button gets index
    void Setup(s32 index, ssys::ma::lyt::Animation* iconAnim, ssys::ma::lyt::ArcResAccReader* reader); // 0x002E3C0C

    ssys::ma::lyt::ArcResAccReader* m_pReader;   // 0x130
    ::Layout m_IconLayout;                       // 0x134 ltr_icon.bclyt
    ssys::ma::lyt::Animation m_DisableAnim;      // 0x280 (the transform of ltr_icon_ng of the group)
    ssys::ma::lyt::Animation* m_pIconAnim;       // 0x2A8 the animation of the window (its frame is the picture)
    bool m_CanAttach;                            // 0x2AC a letter without a present (items can be dropped on it)
    bool m_IsAlwaysDropTarget;                   // 0x2AD (the post and stock windows)
    SvMail* m_pMail;                             // 0x2B0
};
ASSERT_OFFSET(LetterDragIconNode, m_IconLayout, 0x134);
ASSERT_OFFSET(LetterDragIconNode, m_DisableAnim, 0x280);
ASSERT_OFFSET(LetterDragIconNode, m_pMail, 0x2B0);
ASSERT_SIZE(LetterDragIconNode, 0x2B4);
