#include "Item/dItemDragIconNode.h"
#include "Player/dPlayerWork.h"

#include "Item/item_Api.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"
#include "nw/lyt/lyt_Material.h"
#include "nw/lyt/lyt_Picture.h"
#include "nw/lyt/lyt_TexMap.h"
#include "script/dWordNumDigit.h"
#include "sead/seadFixedSafeString.h"
#include "ssys/ma/lyt/dArcResAccReader.h"

// 0x00954420
const char* g_ItemDragIconNames[3] = {"icn_391", "icn_392", "icn_427"};

namespace {
// the layer of the layout of an icon
const u8 ICON_LAYER = 158;
// the size of the command cache of the layout of an icon
const u32 ICON_CMD_CACHE_SIZE = 0x1000;

// the texture of the item icon is replaced (the picture of the icon layout)
inline void SetIconTexture(nw::lyt::Material* material, const nw::lyt::TextureInfo& texture)
{
    material->GetTexMapAry()->Set(texture);
    material->SetCacheDirty();
}
} // namespace

// 0x002B8F24 (name is ours)
void ItemDragIconNode::SetIconVisible(bool visible)
{
    SetFlagVisible(GetIconPane(), visible);
    m_IsActive = visible;
}

// 0x002B8FB8 (name is ours)
void ItemDragIconNode::SetItem(const SvFgName& item, s32 mode)
{
    m_Item = item;
    if (item.IsEmpty()) {
        SetFlagVisible(GetIconPane(), false);
        m_IsActive = false;
        return;
    }
    const u16 iconId = item.GetIconId();
    const item::Kind kind = item.GetKind();
    const char* icon;
    if (mode == ICON_MODE_PRESENT) {
        icon = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_PRESENT)).GetIconName();
    } else if (mode == ICON_MODE_VILLAGER_PRESENT_IF) {
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (!player->unk_0x8D84.unk_0x6C.IsEmpty() && Func2FE704(&item, &player->unk_0x8D84.unk_0x6C)) {
            icon = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_PRESENT_FOR_ANOTHER_VILLAGER_SPRITE)).GetIconName();
        } else {
            icon = item.GetIconName();
        }
    } else if (mode == ICON_MODE_VILLAGER_PRESENT) {
        icon = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_PRESENT_FOR_ANOTHER_VILLAGER_SPRITE)).GetIconName();
    } else if (item.Func3132A8()) {
        icon = g_ItemDragIconNames[1];
    } else if (item.Func76CD48()) {
        icon = g_ItemDragIconNames[0];
    } else if (item.Func769190()) {
        icon = g_ItemDragIconNames[2];
    } else {
        icon = item.GetIconName();
    }

    nw::lyt::Material* material = m_IconLayout.FindPicture("P_itemIcon")->GetMaterial(0);
    sead::FixedSafeString<32> name;
    name.format("%s.bclim", icon);
    const nw::lyt::TextureInfo texture =
        m_pReader->GetResourceAccessorVRAM()->nw::lyt::ArcResourceAccessor::GetTexture(name.getCString());
    if (texture.physicalAddress != 0) {
        SetIconTexture(material, texture);
    } else {
        SetIconTexture(material,
                       m_pReader->GetResourceAccessorVRAM()->nw::lyt::ArcResourceAccessor::GetTexture("icn_000.bclim"));
    }

    SetFlagVisible(m_pNumberPane, false);
    if (mode == ICON_MODE_ITEM) {
        if (kind == item::KIND_MONEY) {
            // the money bags: icons 1..9 and 10..108
            s32 number = 0;
            if (static_cast<u32>(iconId - 1) < 9) {
                number = iconId;
            } else if (static_cast<u32>(iconId - 10) <= 98) {
                number = iconId - 9;
            }
            SetNumber(number);
        } else if (kind == item::KIND_KABU) {
            SetNumber(iconId - 108);
        } else if (kind == item::KIND_SIGNATURE_QUEST) {
            SetNumber(Func7580CC(&PlayerGetOwnSvPlayer()->unk_0x8E08));
        } else if (kind == item::KIND_MT_FRUIT || kind == item::KIND_GOOD_MT_FRUIT) {
            SetNumber(item.Func76C9CC());
        } else if (kind == item::KIND_PAPER) {
            SetNumber(item.Func76C290());
        }
    }
    OnDropTargetLeave();
    SetFlagVisible(GetIconPane(), true);
    m_IsActive = true;
    m_IconLayout.Animate();
}

// 0x002B9450 (name is ours)
void ItemDragIconNode::SetNumber(s32 number)
{
    SetFlagVisible(m_pNumberPane, true);
    script::WordNumDigit word;
    word.Func312CD4(number, 2, 10, 4);
    m_Render.SetText(&word);
    m_Render.CommitText();
}

// 0x002B94BC (name is ours)
void ItemDragIconNode::StartChangeAnimation(s32 index)
{
    ssys::ma::lyt::Animation* anim = m_pChangeAnims[index];
    m_pChangeAnim = anim;
    if (anim == NULL || anim->GetAnimTransform() == NULL) {
        return;
    }
    anim->SetPlayParametersNoUpdate(anim->GetFrameCount(), 1.0f, 0.0f,
                                    ssys::ma::lyt::FrameCtrl::LOOP_FLAG_ONCE | ssys::ma::lyt::FrameCtrl::LOOP_FLAG_REVERSE);
    m_pMainAnim->SetPlayParametersNoUpdate(m_pMainAnim->GetFrameCount(), 1.0f, 0.0f,
                                           ssys::ma::lyt::FrameCtrl::LOOP_FLAG_ONCE);
    m_IconLayout.BindAnimation(m_pMainAnim);
    m_pMainAnim->SetFrame(0.0f);
    m_IconLayout.Animate();
    m_AnimState = ANIM_STATE_MAIN_BACK;
    SoundMgr::PlaySound(SE_SYS_ITEM_PRESENT_WRAP, GetPan());
}

// 0x002B957C (name is ours)
void ItemDragIconNode::SetDisabled(bool disabled)
{
    if (m_pDisableAnim != NULL) {
        m_IconLayout.BindAnimation(m_pDisableAnim);
        if (disabled) {
            m_pDisableAnim->SetFrame(0.0f);
        } else {
            m_pDisableAnim->SetLastFrame();
        }
        m_IconLayout.Animate();
        m_IconLayout.UnbindAnimation(m_pDisableAnim);
    }
    m_IsActive = !disabled;
    m_IsDropTarget = !disabled;
}

// 0x002B95F0 slot 0x74 (name is ours)
void ItemDragIconNode::Setup(s32 index, ssys::ma::lyt::ArcResAccReader* reader)
{
    m_IconLayout.SetArcResAccReader(reader);
    g_FormatBuffer.format("%s.bclyt", "item_icon");
    m_IconLayout.Build(g_FormatBuffer.getCString(), NULL, ICON_CMD_CACHE_SIZE);
    m_pLayout->SetLayer(ICON_LAYER);
    ButtonActionNode::Info info = {0};
    info.pane = m_pLayout->FindPane("B_itm_00");
    info.pos.x = 0.0f;
    info.pos.y = 0.0f;
    info.index = index;
    Initialize(info);
    m_pReader = reader;
    m_Render.SetTextBoxes(m_IconLayout.FindTextBox("T_number_00"), NULL);
    m_pNumberPane = m_IconLayout.FindPane("T_number_00");
    m_pSelectCircle = m_IconLayout.FindPane("im_slctCircle_00");
    SetFlagVisible(GetIconPane(), false);
    m_IsActive = false;
    SetFlagVisible(m_pNumberPane, false);
    m_IsMarked = false;
}

// 0x002B972C slot 0x10 (name after libgarden)
void ItemDragIconNode::FUN_002b72e0()
{
    DragIconNode::FUN_002b72e0();
    if (m_AnimState == ANIM_STATE_NONE) {
        return;
    }
    switch (m_AnimState) {
    case ANIM_STATE_CHANGE_IN:
        if (m_pChangeAnim->IsDone()) {
            m_IconLayout.UnbindAnimation(m_pChangeAnim);
            m_pMainAnim->SetPlayParametersNoUpdate(m_pMainAnim->GetFrameCount(), 1.0f, 0.0f,
                                                   ssys::ma::lyt::FrameCtrl::LOOP_FLAG_ONCE);
            m_IconLayout.BindAnimation(m_pMainAnim);
            m_pMainAnim->SetFrame(m_pMainAnim->GetStartFrame());
            m_AnimState = ANIM_STATE_MAIN_IN;
        } else {
            m_pChangeAnim->IncreaseFrame();
        }
        break;
    case ANIM_STATE_MAIN_IN:
        if (m_pMainAnim->IsDone()) {
            Select(false, false);
            SetItem(m_Item, ICON_MODE_ITEM);
            m_pMainAnim->SetPlayParametersNoUpdate(m_pMainAnim->GetFrameCount(), 1.0f, 0.0f,
                                                   ssys::ma::lyt::FrameCtrl::LOOP_FLAG_ONCE |
                                                       ssys::ma::lyt::FrameCtrl::LOOP_FLAG_REVERSE);
            m_pMainAnim->SetFrame(m_pMainAnim->GetStartFrame());
            m_AnimState = ANIM_STATE_MAIN_OUT;
        } else {
            m_pMainAnim->IncreaseFrame();
        }
        break;
    case ANIM_STATE_MAIN_OUT:
        if (m_pMainAnim->IsDone()) {
            m_IconLayout.UnbindAnimation(m_pMainAnim);
            m_AnimState = ANIM_STATE_NONE;
        } else {
            m_pMainAnim->IncreaseFrame();
        }
        break;
    case ANIM_STATE_MAIN_BACK:
        if (m_pMainAnim->IsDone()) {
            m_pMainAnim->SetFrame(m_pMainAnim->GetStartFrame());
            m_IconLayout.Animate();
            m_IconLayout.UnbindAnimation(m_pMainAnim);
            m_IconLayout.BindAnimation(m_pChangeAnim);
            m_pChangeAnim->SetFrame(m_pChangeAnim->GetStartFrame());
            SetFlagVisible(m_pNumberPane, false);
            m_AnimState = ANIM_STATE_CHANGE_OUT;
        } else {
            m_pMainAnim->IncreaseFrame();
        }
        break;
    case ANIM_STATE_CHANGE_OUT:
        if (m_pChangeAnim->IsDone()) {
            m_IconLayout.UnbindAnimation(m_pChangeAnim);
            m_AnimState = ANIM_STATE_NONE;
        } else {
            m_pChangeAnim->IncreaseFrame();
        }
        break;
    }
    m_IconLayout.Animate();
}

// 0x002B99D8 slot 0x50
void ItemDragIconNode::SetSounds(bool isOn)
{
    m_Se = SE_SYS_ITEM_ICON_ACTIVE;
    m_SoundEnabled = true;
    m_SoundMode = true;
    m_SeOk = isOn ? SE_SYS_ITEM_ICON_SELECTED : SE_SYS_ITEM_ICON_MARKING_ON;
    m_OkSoundEnabled = true;
}

// 0x002B9A0C (name after the RTTI)
ItemDragIconNode::ItemDragIconNode()
    : m_pReader(NULL), m_pDisableAnim(NULL), m_pMainAnim(NULL), m_pChangeAnim(NULL), m_pNumberPane(NULL),
      m_pSelectCircle(NULL), m_Render(3), m_IsMarked(false), m_AnimState(ANIM_STATE_NONE)
{
    m_pLayout = &m_IconLayout;
    m_pChangeAnims[0] = NULL;
    m_pChangeAnims[1] = NULL;
    m_pChangeAnims[2] = NULL;
}

// 0x002B9AD8 slot 0x00
// 0x002B9A80 (deleting dtor)
ItemDragIconNode::~ItemDragIconNode()
{
    // (only the members are destroyed)
}

// 0x0071DD34
bool ItemDragIconNode::IsAnimationDone() const
{
    return m_AnimState == ANIM_STATE_NONE;
}
