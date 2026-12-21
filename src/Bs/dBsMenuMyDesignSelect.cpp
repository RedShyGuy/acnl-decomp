#include "Bs/dBsMenuMyDesignSelect.h"
#include "Player/dPlayerApi.h"

#include "Bank/bank_Extern.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsMenuBg.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMyDesignExtern.h"
#include "Bs/dBsMenuTab.h"
#include "field/dField.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "Other/dControl2Button.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "script/dDesignWords.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "sead/seadBitFlagUtil.h"
#include "sead/seadSafeStringBase.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/lyt/lyt_Api.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvPlayer.h"

extern const nn::math::VEC3 VEC3_ZERO;

namespace {
// the units of the field that are looked at per frame
const s32 FIELD_UNITS_PER_FRAME = 1000;
// the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x6000;
// the heap and the textures of the icons (32x32, RGBA4)
const u32 ICON_HEAP_SIZE = 0x6400;
const s32 ICON_TEXTURE_SIZE = 32;

// the designs of the current player
DECOMP_ALWAYS_INLINE SvPlayerDesigns* GetDesigns()
{
    return &g_PlayerWork.own.pPlayer->designs;
}
} // namespace

// 0x0085344C
const BsMenuMyDesignSelect::Info BsMenuMyDesignSelect::s_StateInfos[5] = {
    {"window in", &BsMenuMyDesignSelect::Trans_In, &BsMenuMyDesignSelect::State_In},
    {"window out", &BsMenuMyDesignSelect::Trans_Out, &BsMenuMyDesignSelect::State_Out},
    {"処理待ち", &BsMenuMyDesignSelect::Trans_Main, &BsMenuMyDesignSelect::State_Main},
    {"マイデザインを脱ぐ", &BsMenuMyDesignSelect::Trans_Undress, &BsMenuMyDesignSelect::State_Undress},
    {"待機", &BsMenuMyDesignSelect::Trans_Wait, &BsMenuMyDesignSelect::State_Wait},
};

// 0x00319158 slot 0x44
void BsMenuMyDesignSelect::OnClose()
{
    Change(&BsMenuMyDesignSelect::State_Out);
}

// 0x00319174 待機
void BsMenuMyDesignSelect::State_Wait()
{
    // empty (in the original too)
}

// 0x00319178 待機
void BsMenuMyDesignSelect::Trans_Wait()
{
    // empty (in the original too)
}

// 0x0031917C (name is ours)
void BsMenuMyDesignSelect::UpdateDisabled()
{
    if (m_DisabledStep < 2) {
        m_DisabledStep++;
        return;
    }
    if (m_MenuKind != BsMenuMgr::MENU_MY_DESIGN_SELECT_FIELD) {
        for (u32 i = 0; i < DESIGN_NUM; i++) {
            MyDesignDragIconNode* node = &m_Nodes[i];
            const SvMyDesign* design = node->m_pDesign;
            bool isDisabled = false;
            if (m_MenuKind == BsMenuMgr::MENU_MY_DESIGN_SELECT_SPECIAL_ONLY) {
                isDisabled = !design->IsSpecial();
            } else if (m_MenuKind == BsMenuMgr::MENU_MY_DESIGN_SELECT_OWN_NORMAL) {
                if (!design->IsCreatedByCurrentPlayer() || design->IsWearable()) {
                    isDisabled = true;
                }
            } else {
                if (!m_AllowsOthers && !design->IsCreatedByCurrentPlayer()) {
                    isDisabled = true;
                }
                if (!m_AllowsSpecial && design->IsSpecial()) {
                    isDisabled = true;
                }
            }
            node->ApplyAnim(isDisabled);
        }
        m_DisabledStep = -1;
        return;
    }
    // the designs shown on the field
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        m_DisabledStep = -1;
        return;
    }
    const FieldRect rect(field->GetUnitBounds());
    const FieldRect::iterator end = rect.end();
    if (m_DisabledStep < 3) {
        // the pro designs can always be chosen
        m_DisabledMask = 0;
        for (u32 i = 0; i < DESIGN_NUM; i++) {
            if (!m_Nodes[i].m_pDesign->IsWearable()) {
                m_DisabledMask |= 1 << i;
            }
        }
        if (sead::BitFlagUtil::countOnBit(m_DisabledMask) == DESIGN_NUM) {
            m_DisabledStep = -1;
            return;
        }
        m_FieldUnit = rect.begin();
        m_DisabledStep++;
    }
    s32 budget = FIELD_UNITS_PER_FRAME;
    while (m_FieldUnit != end) {
        const Vector2i& unit = *m_FieldUnit;
        const SvFgName* item = field->GetFg(unit.x, unit.y, 0);
        if (item != NULL && item->Func30F704()) {
            const void* design = Func76AD48(item);
            for (u32 i = 0; i < DESIGN_NUM; i++) {
                const u32 bit = 1 << i;
                if (!(m_DisabledMask & bit) && m_Nodes[i].m_pDesign == design) {
                    m_Nodes[i].ApplyAnim(true);
                    m_DisabledMask |= bit;
                    if (sead::BitFlagUtil::countOnBit(m_DisabledMask) == DESIGN_NUM) {
                        m_DisabledStep = -1;
                        return;
                    }
                }
            }
        }
        budget--;
        ++m_FieldUnit;
        if (!(m_FieldUnit != end)) {
            break;
        }
        if (budget <= 0) {
            return;
        }
    }
    // the designs the player wears
    for (u32 i = 0; i < DESIGN_NUM; i++) {
        if (m_DisabledMask & (1 << i)) {
            continue;
        }
        const SvMyDesign* design = m_Nodes[i].m_pDesign;
        if (design == PlayerGetTopWearDesign(SvGetPlayerSaveNo()) || design == PlayerGetHatDesign(SvGetPlayerSaveNo()) ||
            design == PlayerGetHeldItemDesign(SvGetPlayerSaveNo())) {
            m_Nodes[i].ApplyAnim(true);
        }
    }
    m_DisabledStep = -1;
}

// 0x003197C8 window in
void BsMenuMyDesignSelect::State_In()
{
    if (m_InAnim.IsDone()) {
        BsMenuTab::s_Flags |= BsMenuTab::MENU_IN_DONE;
        m_Layout.UnbindAnimation(&m_InAnim);
        m_IsBusy = false;
        Change(&BsMenuMyDesignSelect::State_Main);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x00319844 window in
void BsMenuMyDesignSelect::Trans_In()
{
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_DESIGN);
    BsMenuTab::s_Flags &= ~BsMenuTab::MENU_IN_DONE;
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
    m_Buttons.m_Control.StartIn();
    m_Title.StartIn();
    m_Selected = -1;
}

// 0x003198CC window out
void BsMenuMyDesignSelect::State_Out()
{
    if (m_OutAnim.IsDone()) {
        BsMenuTab::s_Flags &= ~BsMenuTab::MENU_IN_DONE;
        m_Layout.UnbindAnimation(&m_OutAnim);
        StopSelf();
        Change(&BsMenuMyDesignSelect::State_Wait);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x00319940 window out
void BsMenuMyDesignSelect::Trans_Out()
{
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_BACK);
    BsMenuTab::s_Flags &= ~BsMenuTab::MENU_OUT;
    if (m_NameWindow.m_IsShown == 1) {
        m_NameWindow.Hide();
    }
    m_Buttons.m_Control.StartOut();
    m_Title.StartOut();
    m_Layout.BindAnimation(&m_OutAnim);
    m_OutAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
    m_IsBusy = true;
}

// 0x003199E0 処理待ち
void BsMenuMyDesignSelect::State_Main()
{
    DragIconControl* control = &m_Control;
    if (control->UpdateNameWindow(&m_NameWindow, &m_NameIndex, &m_PendingNameIndex, &DragIconControl::GetNameIndex)) {
        SvPlayerDesigns* designs = GetDesigns();
        DesignWords words(designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(m_NameIndex))));
        m_NameWindow.Open(&words.title, m_Nodes[m_NameIndex].GetParentPane(), &VEC3_ZERO);
    }
    ControlButtonBase* buttons = &m_Buttons.m_Control;
    if (control->IsSelectOkDone()) {
        m_Nodes[m_Selected].m_IsActive = false;
        control->Reset();
        m_Nodes[m_Selected].Select(true);
    } else if (control->IsSelectingOk()) {
        if (m_Selected != -1) {
            m_Nodes[m_Selected].Select(false);
            m_Nodes[m_Selected].m_IsActive = true;
        }
        m_Selected = control->GetSelectedIndex();
        m_Nodes[m_Selected].DragIconNode::SetDropMarker(true);
        buttons->SetButtonDisabled(Control2Button::BUTTON_RIGHT, false);
    }
    if (buttons->IsSelectOkDone()) {
        if (m_MenuKind == BsMenuMgr::MENU_MY_DESIGN_SELECT_FIELD &&
            buttons->GetDecidedIndex() == Control2Button::BUTTON_RIGHT) {
            Change(&BsMenuMyDesignSelect::State_Undress);
            return;
        }
        Change(&BsMenuMyDesignSelect::State_Out);
    }
}

// 0x00319C30 処理待ち
void BsMenuMyDesignSelect::Trans_Main()
{
    m_PendingNameIndex = -1;
    m_NameIndex = -1;
}

// 0x00319C50 マイデザインを脱ぐ
void BsMenuMyDesignSelect::State_Undress()
{
    if (!PlayerIsChangingOutfit()) {
        Change(&BsMenuMyDesignSelect::State_Out);
    }
}

// 0x00319C7C マイデザインを脱ぐ
void BsMenuMyDesignSelect::Trans_Undress()
{
    SvPlayer* player = g_PlayerWork.own.pPlayer;
    if (player != NULL) {
        PlayerTakeOffDesign(player->designs.GetOrderedIndex(static_cast<u8>(m_Selected)));
    }
    m_IsBusy = true;
}

// 0x00319DB8 slot 0x30
oml::framework::Result BsMenuMyDesignSelect::Draw()
{
    m_NameWindow.Draw();
    m_Title.Draw();
    m_Buttons.Draw();
    m_Layout.Animate();
    m_Control.DrawDraggedIcons();
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    return oml::framework::RESULT_SUCCESS;
}

// 0x00319E10 slot 0x0C
oml::framework::Result BsMenuMyDesignSelect::Initialize()
{
    bool isRead = m_NameWindow.ReadArchive();
    isRead &= m_Title.ReadArchive();
    isRead &= m_Buttons.ReadArchive();
    if (!(m_Reader.ReadArc("Layout/mydsnWin/m_design.arc") & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    if (m_DisabledStep == 0) {
        m_NameWindow.Setup(NULL);
        m_Title.Setup();
        m_Buttons.Setup();
        m_DisabledStep++;
        return oml::framework::RESULT_RETRY;
    }
    if (m_DisabledStep == 1) {
        m_Layout.m_pArcReader = &m_Reader;
        g_FormatBuffer.format("%s.bclyt", "m_design_scrn");
        m_Layout.Build(g_FormatBuffer.getCString(), NULL, CMD_CACHE_SIZE);
        DragIconGroup::SetupArg arg = {
            &m_Reader,
            &m_Layout,
            m_Layout.FindPane("N_dsgn_crsl"),
            NULL,
            "m_design_scrn_on_itm_hole.bclan",
            &m_Reader,
            "m_design_icon_touch.bclan",
            "m_design_icon_select.bclan",
            "m_design_icon_touch_ok.bclan",
            "m_design_icon_select_ok.bclan",
            "m_design_icon_catch.bclan",
        };
        m_Group.Setup(arg);
        g_FormatBuffer.format("%s_%s.bclan", "m_design_icon", "ng");
        m_Group.InitializeExtra(g_FormatBuffer.getCString(), &m_Reader);
        SetFlagVisible(m_Layout.FindPane("N_Mii"), false);
        Control2Button* buttons = &m_Buttons.m_Control;
        buttons->SetDecide(false, true);
        buttons->SetText(SYS_2D_UI_BUTTON_QUIT, SYS_2D_UI_BUTTON_CONFIRM, "SYS_2D_UI");
        buttons->SetButtonDisabled(Control2Button::BUTTON_RIGHT, true);
        SetupTitle();
        SetupIcons();
    }
    UpdateDisabled();
    if (m_DisabledStep != -1) {
        return oml::framework::RESULT_RETRY;
    }
    m_Control.InitializeDrag();
    m_Control.AddGroup(&m_Group);
    m_Control.m_IsDragEnabled = false;
    m_IsBusy = true;
    g_FormatBuffer.format("%s_%s.bclan", "m_design_scrn", "in");
    m_InAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "m_design_scrn", "out");
    m_OutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    Start("BsMenuMyDesignSelect", s_StateInfos, 5);
    return oml::framework::RESULT_SUCCESS;
}

// 0x0031AB58 slot 0x24
oml::framework::Result BsMenuMyDesignSelect::Calc()
{
    if (BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) {
        Change(&BsMenuMyDesignSelect::State_Out);
    }
    ButtonActionControl* buttons = &m_Buttons.m_Control;
    const bool isBusy = m_IsBusy || buttons->IsSelectOkDone() || buttons->IsSelectOkOngoing();
    if (isBusy) {
        m_Control.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    DragIconControl* control = &m_Control;
    control->DragIconControl::Update();
    const bool isDisabled = m_IsBusy || control->IsSelectOkDone() || control->IsSelectOkOngoing() ||
                            m_Control.m_IsDragging;
    if (isDisabled) {
        buttons->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        buttons->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_Buttons.Update();
    Call();
    m_NameWindow.Update();
    m_Title.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0031AD0C slot 0x18
oml::framework::Result BsMenuMyDesignSelect::Finalize()
{
    m_Layout.UnbindAllAnimation();
    m_NameWindow.Finalize();
    m_Title.Finalize();
    m_Buttons.Finalize();
    m_Control.Finalize();
    if (m_Buttons.m_Control.GetDecidedIndex() != Control2Button::BUTTON_RIGHT) {
        BsMenuMgr::s_Result = 0;
    } else {
        BsMenuMgr::s_Unknown950DB0 = g_PlayerWork.own.pPlayer->designs.GetOrderedIndex(static_cast<u8>(m_Selected));
        BsMenuMgr::s_Result = 1;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0031ADB4 (name is ours)
void BsMenuMyDesignSelect::SetupIcons()
{
    const sead::SafeStringBase<char> name("BsMenuMyDesign");
    m_Allocator.CreateExpHeap(ICON_HEAP_SIZE, ssys::ma::lyt::GetAllocator()->m_pHeap, name,
                              sead::Heap::HEAP_DIRECTION_FORWARD, false);
    nw::gfx::res::ResImageTexture::DynamicDescription description;
    description.height = ICON_TEXTURE_SIZE;
    description.width = ICON_TEXTURE_SIZE;
    description.mipmapLevels = 1;
    description.locationFlag = nw::gfx::res::ResTexture::LOCATION_VRAM_A;
    description.pLocationAddress = NULL;
    description.format = nw::gfx::res::ResTexture::FORMAT_RGBA4;
    description.isCleared = false;
    description.isAllocated = true;
    SvPlayerDesigns* designs = GetDesigns();
    for (u32 i = 0; i < DESIGN_NUM; i++) {
        designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(i)));
        MyDesignDragIconNode* node = &m_Nodes[i];
        node->Setup(i, &m_Reader);
        node->m_Texture = nw::gfx::res::ResImageTexture::CreateDynamic(description, &m_Allocator);
        node->m_pDesign = const_cast<SvMyDesign*>(
            static_cast<const SvPlayerDesigns*>(designs)->GetDesign(designs->GetOrderedIndex(static_cast<u8>(i))));
        node->Refresh();
        node->MyDesignDragIconNode::SetSounds(false);
        g_FormatBuffer.format("%s_%02d", "B_dsgn", i);
        m_Group.AddNode(node, m_Layout.FindPane(g_FormatBuffer.getCString()));
    }
}

// 0x0031AF40 (name is ours)
void BsMenuMyDesignSelect::SetupTitle()
{
    m_MenuKind = m_Kind;
    Control2Button* buttons = &m_Buttons.m_Control;
    switch (m_MenuKind) {
    case 78:
        m_Title.Set(78, 9, SYS_2D_UI_TITLE_CHOOSE_DESIGN);
        buttons->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        m_AllowsOthers = false;
        m_AllowsSpecial = false;
        break;
    case 79:
        m_Title.Set(79, 2, SYS_2D_UI_TITLE_CHOOSE_DESIGN);
        buttons->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        m_AllowsSpecial = false;
        break;
    case 80:
        m_Title.Set(80, 12, SYS_2D_UI_TITLE_CHOOSE_DESIGN);
        buttons->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        m_AllowsSpecial = false;
        break;
    case 81:
        m_Title.Set(81, 18, SYS_2D_UI_TITLE_CHOOSE_DESIGN);
        buttons->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 82:
        m_Title.Set(82, 6, SYS_2D_UI_TITLE_CHOOSE_DESIGN);
        buttons->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        m_AllowsSpecial = false;
        break;
    case 83:
        m_Title.Set(83, 7, SYS_2D_UI_TITLE_CHOOSE_DESIGN);
        buttons->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        m_AllowsOthers = false;
        break;
    case 84:
        m_Title.Set(84, 15, SYS_2D_UI_TITLE_TAKE_DESIGN);
        break;
    case BsMenuMgr::MENU_MY_DESIGN_SELECT_SPECIAL_ONLY:
        m_Title.Set(BsMenuMgr::MENU_MY_DESIGN_SELECT_SPECIAL_ONLY, 6, SYS_2D_UI_TITLE_CHOOSE_DESIGN);
        buttons->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case BsMenuMgr::MENU_MY_DESIGN_SELECT_FIELD:
        m_Title.Set(BsMenuMgr::MENU_MY_DESIGN_SELECT_FIELD, 6, SYS_2D_UI_TITLE_SAVE_WHERE);
        buttons->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case BsMenuMgr::MENU_MY_DESIGN_SELECT_OWN_NORMAL:
        m_Title.Set(BsMenuMgr::MENU_MY_DESIGN_SELECT_OWN_NORMAL, 6, SYS_2D_UI_TITLE_CHOOSE_DESIGN);
        buttons->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 88:
        m_Title.Set(88, 9, SYS_2D_UI_TITLE_SAVE_WHERE);
        buttons->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 89:
        m_Title.Set(89, 9, SYS_2D_UI_TITLE_SAVE_WHERE);
        buttons->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 90:
        m_Title.Set(90, 7, SYS_2D_UI_TITLE_SAVE_WHERE);
        buttons->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 91:
        m_Title.Set(91, 11, SYS_2D_UI_TITLE_SAVE_WHERE);
        buttons->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 92:
        m_Title.Set(92, 15, SYS_2D_UI_TITLE_SAVE_WHERE);
        break;
    default:
        break;
    }
}

// 0x0031B2FC (name after the RTTI)
BsMenuMyDesignSelect::BsMenuMyDesignSelect()
    : m_Unknown0x205C(0), m_Unknown0x2084(0), m_Selected(-1), m_NameIndex(-1), m_PendingNameIndex(-1), m_MenuKind(0),
      m_DisabledMask(0), m_AllowsOthers(true), m_AllowsSpecial(true), m_IsBusy(false), m_DisabledStep(0)
{
}

// 0x0031B8EC slot 0x00
// 0x0031B8D4 (deleting dtor)
// 0x00774CF4 (thunk 164)
// 0x00777A74 (thunk 40)
// 0x00777A60 (deleting thunk 40)
// 0x00774CE0 (deleting thunk 164)
BsMenuMyDesignSelect::~BsMenuMyDesignSelect()
{
    // (only the members are destroyed)
}

// 0x007F1E88
template oml::framework::Process* oml::framework::Process::Create<BsMenuMyDesignSelect>();
