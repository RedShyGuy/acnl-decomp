#include "Other/dBookIconBase.h"

#include "nw/lyt/lyt_Material.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dPaneVisible.h"
#include "sead/seadFixedSafeString.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "Sv/dSvFgName.h"

namespace {
// the frames of the hand cursor of the button and the offset of the cursor
const s32 CURSOR_TIMER = 7;
const f32 CURSOR_OFFSET_Y = -60.0f;
} // namespace

// 0x0084943C
const BookIconBase::Info BookIconBase::s_StateInfos[4] = {
    {"Neutral", &BookIconBase::Trans_Neutral, &BookIconBase::State_Neutral},
    {"FadeIn", &BookIconBase::Trans_FadeIn, &BookIconBase::State_FadeIn},
    {"FadeOut", &BookIconBase::Trans_FadeOut, &BookIconBase::State_FadeOut},
    {"Idle", &BookIconBase::Trans_Idle, &BookIconBase::State_Idle},
};

// 0x001F8794 (name is ours)
void BookIconBase::SetIcon(ssys::ma::lyt::ArcResAccReader* reader, const SvFgName* item)
{
    // (the arguments of a removed debug output)
    item->GetIconId();
    item->GetKind();
    const char* icon = item->GetIconName();
    nw::lyt::Material* material = m_pIcon->GetMaterial(0);
    nw::lyt::Material* shadow = m_pIconShadow->GetMaterial(0);
    sead::FixedSafeString<32> name;
    name.format("%s.bclim", icon);
    const nw::lyt::TextureInfo info =
        reader->GetResourceAccessorVRAM()->nw::lyt::ArcResourceAccessor::GetTexture(name.getCString());
    if (info.physicalAddress != 0) {
        material->GetTexMapAry()[0].Set(info);
        material->SetCacheDirty();
        shadow->GetTexMapAry()[0].Set(info);
        shadow->SetCacheDirty();
    } else {
        const nw::lyt::TextureInfo noIcon =
            reader->GetResourceAccessorVRAM()->nw::lyt::ArcResourceAccessor::GetTexture("icn_000.bclim");
        material->GetTexMapAry()[0].Set(noIcon);
        material->SetCacheDirty();
        shadow->GetTexMapAry()[0].Set(noIcon);
        shadow->SetCacheDirty();
    }
    m_Layout.Animate();
}

// 0x001F8A14 Idle
void BookIconBase::State_Idle()
{
    // empty (in the original too)
}

// 0x001F8A18 Idle
void BookIconBase::Trans_Idle()
{
    // empty (in the original too)
}

// 0x001F8A1C FadeIn
void BookIconBase::State_FadeIn()
{
    if (m_FadeInAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_FadeInAnim, m_pGroup, false);
        ChangeInline(&BookIconBase::State_Idle);
        return;
    }
    m_FadeInAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x001F8B6C FadeIn
void BookIconBase::Trans_FadeIn()
{
    m_Layout.BindAnimation(&m_FadeInAnim, m_pGroup, false);
    m_FadeInAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x001F8BA4 FadeOut
void BookIconBase::State_FadeOut()
{
    if (m_FadeOutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_FadeOutAnim, m_pGroup, false);
        ChangeInline(&BookIconBase::State_Idle);
        return;
    }
    m_FadeOutAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x001F8CF4 Neutral
void BookIconBase::State_Neutral()
{
    m_Control.Update();
    if (m_Control.m_pCurrent != NULL) {
        m_Layout.Animate();
    }
}

// 0x001F8D20 FadeOut
void BookIconBase::Trans_FadeOut()
{
    m_Layout.BindAnimation(&m_FadeOutAnim, m_pGroup, false);
    m_FadeOutAnim.SetFrame(0.0f);
}

// 0x001F8D50 Neutral
void BookIconBase::Trans_Neutral()
{
    // empty (in the original too)
}

// 0x001F8D54 (name is ours)
void BookIconBase::SetupButton(ssys::ma::lyt::ArcResAccReader* reader)
{
    ButtonActionControl::Description desc = {
        NULL,
        NULL,
        NULL,
        "m_book_icn_touch.bclan",
        "m_book_icn_select.bclan",
        "m_book_icn_touch_ok.bclan",
        "m_book_icn_select_ok.bclan",
        CURSOR_TIMER,
        NULL,
    };
    desc.resAcc = reader;
    desc.layout = &m_Layout;
    m_Control.Initialize(desc, NULL);
    m_Control.m_Flags |= ButtonActionControl::ENABLE_BUTTON_SHORTCUT;
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, CURSOR_OFFSET_Y), 0, 0, NULL};
    info.pane = m_pButtonPane;
    info.group = m_pGroup;
    m_Button.Initialize(info);
    m_Control.AddNode(&m_Button, true);
    m_Button.m_SeOk = SE_SYS_BOOK_ICON_SELECTED;
    m_Button.m_OkSoundEnabled = true;
    m_Button.m_Se = SE_SYS_BTN_ACTIVE_S;
    m_Button.m_SoundEnabled = true;
    m_Button.m_SoundMode = true;
    m_Control.SetCursor(false);
    m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
}

// 0x001F8E50 (name is ours)
void BookIconBase::Update()
{
    Call();
}

// 0x001F8ED8 (name is ours)
void BookIconBase::SetKind(s32 kind)
{
    switch (kind) {
    case KIND_INSECT:
        SetFlagVisible(m_pKindPanes[KIND_INSECT], true);
        SetFlagVisible(m_pKindPanes[KIND_FISH], false);
        SetFlagVisible(m_pKindPanes[KIND_SEA_CREATURE], false);
        m_pIcon = m_pIconPanes[KIND_INSECT][0];
        m_pIconShadow = m_pIconPanes[KIND_INSECT][1];
        m_pGroup = m_pKindGroups[KIND_INSECT];
        break;
    case KIND_FISH:
        SetFlagVisible(m_pKindPanes[KIND_INSECT], false);
        SetFlagVisible(m_pKindPanes[KIND_FISH], true);
        SetFlagVisible(m_pKindPanes[KIND_SEA_CREATURE], false);
        m_pIcon = m_pIconPanes[KIND_FISH][0];
        m_pIconShadow = m_pIconPanes[KIND_FISH][1];
        m_pGroup = m_pKindGroups[KIND_FISH];
        break;
    case KIND_SEA_CREATURE:
        SetFlagVisible(m_pKindPanes[KIND_INSECT], false);
        SetFlagVisible(m_pKindPanes[KIND_FISH], false);
        SetFlagVisible(m_pKindPanes[KIND_SEA_CREATURE], true);
        m_pIcon = m_pIconPanes[KIND_SEA_CREATURE][0];
        m_pIconShadow = m_pIconPanes[KIND_SEA_CREATURE][1];
        m_pGroup = m_pKindGroups[KIND_SEA_CREATURE];
        break;
    }
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, CURSOR_OFFSET_Y), 0, 0, NULL};
    info.pane = m_pButtonPane;
    info.group = m_pGroup;
    m_Button.Initialize(info);
}

// 0x001F903C
BookIconBase::BookIconBase()
    : m_pAllPane(NULL), m_pButtonPane(NULL), m_pKindPanes(), m_pKindGroups(), m_pIconPanes(), m_pIcon(NULL),
      m_pIconShadow(NULL), m_pGroup(NULL)
{
}

// 0x001F912C slot 0x00
// 0x001F90EC (deleting dtor)
BookIconBase::~BookIconBase()
{
    // (only the members are destroyed)
}
