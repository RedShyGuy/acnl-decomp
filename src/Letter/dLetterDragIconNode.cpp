#include "Letter/dLetterDragIconNode.h"

#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "Sound/dSoundLabel.h"
#include "Sv/dSvMail.h"
#include "lyt/dTextAreaMail.h"
#include "sead/seadFixedSafeString.h"
#include "ssys/ma/lyt/dArcResAccReader.h"

namespace {
// the layer of the layout of an icon
const u8 LETTER_ICON_LAYER = 158;
// the size of the command cache of the layout of an icon
const u32 LETTER_ICON_CMD_CACHE_SIZE = 0x1000;
} // namespace

// 0x002E3908 (name is ours)
void LetterDragIconNode::SetIconVisible(bool visible)
{
    SetFlagVisible(GetIconPane(), visible);
    m_IsActive = visible;
}

// 0x002E393C (name is ours)
void LetterDragIconNode::SetMail(const SvMail* mail)
{
    if (mail->Func759120()) {
        m_CanAttach = false;
        SetFlagVisible(GetIconPane(), false);
        m_IsActive = false;
    } else {
        SetFlagVisible(GetIconPane(), true);
        m_IsActive = true;
        // the frame of the picture
        s32 frame = 0;
        m_CanAttach = true;
        if (!mail->attachedItem.IsEmpty()) {
            frame = 1;
            m_CanAttach = false;
        }
        if (mail->Func7590D4()) {
            if (mail->Func75910C()) {
                frame += 10;
            } else if (mail->Func7590A8() || mail->Func759208()) {
                frame += 4;
            } else if (mail->Func7590C0()) {
                frame += 6;
            }
        } else if (mail->GetStatus() == SvMail::STATUS_UNREAD) {
            if (mail->letterType & 0x80) {
                frame = 12;
                m_CanAttach = false;
            } else if (mail->Func75910C()) {
                frame += 8;
            }
        } else if (mail->GetStatus() == SvMail::STATUS_UNKNOWN_2) {
            if (mail->letterType & 0x80) {
                frame += 13;
                m_CanAttach = false;
            } else if (mail->Func75910C()) {
                frame += 10;
            } else {
                frame += 2;
            }
        }
        m_IconLayout.BindAnimation(m_pIconAnim);
        m_pIconAnim->SetFrame(static_cast<f32>(frame));
        m_IconLayout.Animate();
        m_IconLayout.UnbindAnimation(m_pIconAnim);
    }
    m_IconLayout.m_IsAnimationChanged = true;
    m_IsDropTarget = m_CanAttach || m_IsAlwaysDropTarget;
}

// 0x002E3B34 (name is ours)
void LetterDragIconNode::Update()
{
    if (m_pMail != NULL) {
        SetMail(m_pMail);
        return;
    }
    m_CanAttach = false;
    SetFlagVisible(GetIconPane(), false);
    m_IsActive = false;
}

// 0x002E3B9C (name is ours)
void LetterDragIconNode::SetDisabled(bool disabled)
{
    if (m_DisableAnim.GetAnimTransform() != NULL) {
        m_IconLayout.BindAnimation(&m_DisableAnim);
        if (disabled) {
            m_DisableAnim.SetFrame(0.0f);
        } else {
            m_DisableAnim.SetLastFrame();
        }
        m_IconLayout.Animate();
        m_IconLayout.UnbindAnimation(&m_DisableAnim);
    }
    m_IsActive = !disabled;
    m_IsDropTarget = !disabled;
}

// 0x002E3C0C (name is ours)
void LetterDragIconNode::Setup(s32 index, ssys::ma::lyt::Animation* iconAnim, ssys::ma::lyt::ArcResAccReader* reader)
{
    m_pIconAnim = iconAnim;
    m_pReader = reader;
    m_IconLayout.SetArcResAccReader(reader);
    g_FormatBuffer.format("%s.bclyt", "ltr_icon");
    m_IconLayout.Build(g_FormatBuffer.getCString(), NULL, LETTER_ICON_CMD_CACHE_SIZE);
    m_pLayout->SetLayer(LETTER_ICON_LAYER);
    ButtonActionNode::Info info = {0};
    info.pane = m_IconLayout.FindPane("B_letrIcon_00");
    info.pos.x = 0.0f;
    info.pos.y = 0.0f;
    info.index = index;
    Initialize(info);
    SetFlagVisible(GetIconPane(), true);
    m_IsActive = true;
    SetSounds(true);
}

// 0x002E3D44 slot 0x50
void LetterDragIconNode::SetSounds(bool isOn)
{
    m_Se = SE_SYS_ITEM_ICON_ACTIVE;
    m_SoundEnabled = true;
    m_SoundMode = true;
    m_SeOk = isOn ? SE_SYS_ITEM_ICON_SELECTED : SE_SYS_ITEM_ICON_MARKING_ON;
    m_OkSoundEnabled = true;
}

// 0x002E3D78 (name after the RTTI)
LetterDragIconNode::LetterDragIconNode()
    : m_pReader(NULL), m_pIconAnim(NULL), m_CanAttach(false), m_IsAlwaysDropTarget(false), m_pMail(NULL)
{
    m_pLayout = &m_IconLayout;
}

// 0x002E3E20 slot 0x00
// 0x002E3DC0 (deleting dtor)
LetterDragIconNode::~LetterDragIconNode()
{
    m_DisableAnim.SetAnimTransform(NULL);
}
