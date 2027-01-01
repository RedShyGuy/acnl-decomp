#include "Other/dMelodyIcon.h"
#include "ssys/ma/dVec3.h"

#include "Bs/dBsMenuMelody.h"
#include "nw/lyt/lyt_Pane.h"
#include "Sound/dSoundMgr.h"

namespace {
// the distance of two positions of an icon
const f32 POSITION_STEP = 3.0f;
} // namespace

// 0x00950D0C
SeID MelodyIcon::s_NoteSound;

// 0x001AD63C (name is ours)
MelodyIcon::MelodyIcon()
    : m_pNames(NULL), m_pPositionPane(NULL), m_pButton(NULL), m_Name(4), m_MoveWait(0), m_MoveDelay(0),
      m_BottomY(0.0f), m_TopY(0.0f), m_DragOffset(0.0f), m_Position(POSITION_REST)
{
    m_pSingAnims[POSITION_REST] = &m_SingAnims[1];
    m_pSingAnims[POSITION_HOLD] = &m_SingAnims[2];
    for (s32 i = POSITION_FIRST_PITCH; i < POSITION_RANDOM; i++) {
        m_pSingAnims[i] = &m_SingAnims[0];
    }
    m_pSingAnims[POSITION_RANDOM] = &m_SingAnims[3];
}

// 0x001AD724 (name is ours)
MelodyIcon::~MelodyIcon()
{
    // (only the members are destroyed)
}

// 0x001AD4C4 (name is ours)
void MelodyIcon::SetPosition(u8 position, bool isSound, bool isMoved)
{
    // 0x0098D334 (guard 0x00950D10)
    static const ssys::ma::Vec3 s_Rotate(0.0f, 0.0f, 0.0f);
    m_Layout.FindPane("N_All_00")->SetRotate(s_Rotate);
    m_Position = position;
    if (isMoved) {
        m_pPositionPane->m_Translate.y = m_BottomY + position * POSITION_STEP;
        nw::ut::ClearBits(&m_pPositionPane->m_Flag, nw::lyt::Pane::FLAG_MTX_CONDITION_MASK);
    }
    m_Layout.BindAnimation(&m_KindAnim);
    m_KindAnim.SetFrame(m_Position);
    m_Layout.BindAnimation(&m_ColorAnim);
    m_ColorAnim.SetFrame(m_Position);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_KindAnim);
    m_Layout.UnbindAnimation(&m_ColorAnim);
    m_Name.SetText(&m_pNames[m_Position]);
    m_Name.CommitText();
    if (isSound && m_Position > POSITION_HOLD) {
        SoundMgr::SPlayEditorNote(s_NoteSound, BsMenuMelody::s_PositionToNote[m_Position]);
    }
}
