#include "Bs/dBsMenuMyDesignKeep.h"
#include "Player/dPlayerApi.h"

#include "Bs/dBsMenuBg.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMyDesignExtern.h"
#include "Bs/dBsMenuTab.h"
#include "font/dMgr.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "nw/lyt/lyt_Picture.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "script/dDesignWords.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "sead/seadSafeStringBase.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/lyt/lyt_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvHolder.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvSave.h"

extern const nn::math::VEC3 VEC3_ZERO;

namespace {
// the data of the drop choices (s_DropActions)
const s32 DROP_SWAP = 0;
const s32 DROP_COPY = 1;
// the first node index of the stored designs (after the ten designs of the player)
const s32 STOCK_FIRST_INDEX = 10;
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

// (inline) design is put at a node index: a stored slot or a design of the player
DECOMP_ALWAYS_INLINE void SetDesignAt(ChangeStockMyDesign* stock, s32 index, const SvMyDesign* design)
{
    if (stock->IsIconIndex(index)) {
        stock->SetDesign(index, design);
    } else if (index >= 0 && index < BsMenuMyDesignKeep::DESIGN_NUM) {
        SvPlayerDesigns* designs = &SvGetCurrentPlayer()->designs;
        designs->SetDesign(designs->GetOrderedIndex(static_cast<u8>(index)), design);
    }
}
} // namespace

// 0x00950FFC
BsMenuMyDesignKeep* BsMenuMyDesignKeep::s_pInstance;

// 0x008532A0
const BsMenuMyDesignKeep::Info BsMenuMyDesignKeep::s_StateInfos[9] = {
    {"入場", &BsMenuMyDesignKeep::Trans_In, &BsMenuMyDesignKeep::State_In},
    {"退場", &BsMenuMyDesignKeep::Trans_Out, &BsMenuMyDesignKeep::State_Out},
    {"処理待ち", &BsMenuMyDesignKeep::Trans_Main, &BsMenuMyDesignKeep::State_Main},
    {"マイデザイン脱衣", &BsMenuMyDesignKeep::Trans_Undress, &BsMenuMyDesignKeep::State_Undress},
    {"選択肢決定待ち", &BsMenuMyDesignKeep::Trans_SelectWait, &BsMenuMyDesignKeep::State_SelectWait},
    {"選択肢終了待ち", &BsMenuMyDesignKeep::Trans_ChoiceEnd, &BsMenuMyDesignKeep::State_ChoiceEnd},
    {"メニュー待ち", &BsMenuMyDesignKeep::Trans_MenuWait, &BsMenuMyDesignKeep::State_MenuWait},
    {"基底監視", &BsMenuMyDesignKeep::Trans_Watch, &BsMenuMyDesignKeep::State_Watch},
    {"待機", &BsMenuMyDesignKeep::Trans_Wait, &BsMenuMyDesignKeep::State_Wait},
};

// 0x00853380
const BsMenuMyDesignKeep::ActionFunc BsMenuMyDesignKeep::s_ChoiceActions[2] = {
    &BsMenuMyDesignKeep::Action_Erase,
    &BsMenuMyDesignKeep::Action_Quit,
};

// 0x00853390
const BsMenuMyDesignKeep::ActionFunc BsMenuMyDesignKeep::s_DropActions[3] = {
    &BsMenuMyDesignKeep::Action_Swap,
    &BsMenuMyDesignKeep::Action_Copy,
    &BsMenuMyDesignKeep::Action_Quit,
};

// 0x002DB1AC 入場
void BsMenuMyDesignKeep::State_In()
{
    if (m_InAnim.IsDone() && m_Stock.IsIdle()) {
        m_Layout.UnbindAnimation(&m_InAnim);
        Change(&BsMenuMyDesignKeep::State_Main);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x002DB280 入場
void BsMenuMyDesignKeep::Trans_In()
{
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_DESIGN);
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
    m_Stock.StartIn();
}

// 0x002DB2D8 slot 0x44
void BsMenuMyDesignKeep::OnClose()
{
    Change(&BsMenuMyDesignKeep::State_Out);
}

// 0x002DB2F4 退場
void BsMenuMyDesignKeep::State_Out()
{
    if (m_OutAnim.IsDone() && m_Stock.IsIdle()) {
        m_Layout.UnbindAnimation(&m_OutAnim);
        StopSelf();
        Change(&BsMenuMyDesignKeep::State_Wait);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x002DB3D4 退場
void BsMenuMyDesignKeep::Trans_Out()
{
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_BACK);
    m_Layout.BindAnimation(&m_OutAnim);
    m_OutAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
    m_Stock.StartOut();
    m_IsBusy = true;
}

// 0x002DB438 待機
void BsMenuMyDesignKeep::State_Wait()
{
    // empty (in the original too)
}

// 0x002DB43C 待機
void BsMenuMyDesignKeep::Trans_Wait()
{
    // empty (in the original too)
}

// 0x002DB440 (name is ours)
bool BsMenuMyDesignKeep::CanDrop(s32 /* src */, s32 dst)
{
    ChangeStockMyDesign* stock = &s_pInstance->m_Stock;
    if (!stock->IsIconIndex(dst)) {
        return true;
    }
    return stock->HasDesign(dst);
}

// 0x002DB484 基底監視
void BsMenuMyDesignKeep::State_Watch()
{
    if (m_Stock.state::Mode<ChangeListBase>::GetState() == &ChangeListBase::State_Main && m_Control.IsSelectOkDone()) {
        m_Control.Reset();
        Change(&BsMenuMyDesignKeep::State_Main);
    }
}

// 0x002DB50C 基底監視
void BsMenuMyDesignKeep::Trans_Watch()
{
    // empty (in the original too)
}

// 0x002DB510 選択肢決定待ち
void BsMenuMyDesignKeep::State_SelectWait()
{
    if (m_Choice.CallIsWindowClosed()) {
        Change(&BsMenuMyDesignKeep::State_Undress);
    }
}

// 0x002DB540 メニュー待ち
void BsMenuMyDesignKeep::State_MenuWait()
{
    if (m_Choice.CallIsIdle()) {
        Change(&BsMenuMyDesignKeep::State_Main);
    }
}

// 0x002DB570 選択肢決定待ち
void BsMenuMyDesignKeep::Trans_SelectWait()
{
    // empty (in the original too)
}

// 0x002DB574 メニュー待ち
void BsMenuMyDesignKeep::Trans_MenuWait()
{
    // empty (in the original too)
}

// 0x002DB578 (name is ours; a nop at the end falls into UpdateIcon)
void BsMenuMyDesignKeep::Action_Copy()
{
    const s32 dst = m_Control.GetDropTargetIndex();
    const SvMyDesign* design = GetDesign(m_Control.GetCurrentIndex());
    SetDesignAt(&m_Stock, dst, design);
    UpdateIcon(m_Control.GetDropTargetIndex());
}

// 0x002DB628 (name is ours)
void BsMenuMyDesignKeep::UpdateIcon(s32 index)
{
    if (m_Stock.IsIconIndex(index)) {
        m_Stock.UpdateIcon(index);
        return;
    }
    if (!IsPlayerIndex(index)) {
        return;
    }
    SvPlayerDesigns* designs = GetDesigns();
    SvMyDesign* design = designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(index)));
    MyDesignDragIconNode* node = &m_Nodes[index];
    design->DrawToTextureByPairs(node->m_Texture.ptr(), true);
    node->UpdatePicture();
    node->SetWearableMarkVisible(design->IsWearable());
}

// 0x002DB6E4 (name is ours)
void BsMenuMyDesignKeep::BuildDropChoices()
{
    DesignWords words(GetDesign(m_Control.GetDropTargetIndex()));
    m_Choice.SetTitle(words.title);
    script::ChoiceItemData choices[3];
    choices[0].SetLabel("SYS_2D_UI", SYS_2D_UI_SWAP, 0, 0, DROP_SWAP, script::ChoiceItem::KIND_SELECT_ITEM);
    choices[1].SetLabel("SYS_2D_UI", SYS_2D_UI_COPY, 0, 0, DROP_COPY, script::ChoiceItem::KIND_COPY);
    choices[2].SetLabel("SYS_2D_UI", SYS_2D_UI_QUIT, 0, 0, 2, script::ChoiceItem::KIND_CANCEL);
    m_Choice.Start(3, 2);
    for (u32 i = 0; i < 3; i++) {
        m_Choice.SetItem(i, &choices[i]);
    }
    m_Choice.Stop();
    m_Choice.Hold();
    m_Choice.CallBegin(NULL, NULL, NULL);
}

// 0x002DB880 選択肢終了待ち
void BsMenuMyDesignKeep::State_ChoiceEnd()
{
    if (m_Choice.CallIsIdle()) {
        const script::ChoiceItem* item = m_Choice.CallGetChosenItem();
        m_Choice.CallGetCursor();
        (this->*s_ChoiceActions[item->m_Data])();
        m_Control.Reset();
        Change(&BsMenuMyDesignKeep::State_MenuWait);
    }
}

// 0x002DB908 選択肢終了待ち
void BsMenuMyDesignKeep::Trans_ChoiceEnd()
{
    // empty (in the original too)
}

// 0x002DB90C (name is ours)
void BsMenuMyDesignKeep::BuildChoices()
{
    DesignWords words(GetDesign(m_Control.GetSelectedIndex()));
    m_Choice.SetTitle(words.title);
    script::ChoiceItemData choices[2];
    choices[0].SetLabel("SYS_2D_UI", SYS_2D_UI_ERASE, 0, 0, 0, script::ChoiceItem::KIND_SELECT_ITEM);
    choices[1].SetLabel("SYS_2D_UI", SYS_2D_UI_QUIT, 0, 0, 1, script::ChoiceItem::KIND_CANCEL);
    m_Choice.Start(2, 1);
    for (u32 i = 0; i < 2; i++) {
        m_Choice.SetItem(i, &choices[i]);
    }
    m_Choice.Stop();
    m_Choice.CallBegin(NULL, NULL, NULL);
}

// 0x002DBA78 処理待ち
void BsMenuMyDesignKeep::State_Main()
{
    DragIconControl* control = &m_Control;
    // the name of the design under the cursor
    if (control->UpdateNameWindow(&m_NameWindow, &m_NameIndex, &m_PendingNameIndex,
                                  &DragIconControl::GetNameIndex)) {
        if (m_Stock.IsIconIndex(m_NameIndex) || IsPlayerIndex(m_NameIndex)) {
            DesignWords words(GetDesign(m_NameIndex));
            const s32 index = m_NameIndex;
            nw::lyt::Pane* pane;
            if (m_Stock.IsIconIndex(index)) {
                pane = m_Stock.GetParentPane(index);
            } else if (IsPlayerIndex(index)) {
                pane = m_Nodes[index].GetParentPane();
            } else {
                pane = NULL;
            }
            m_NameWindow.Open(&words.title, pane, &VEC3_ZERO);
        } else {
            m_PendingNameIndex = -1;
            m_NameIndex = -1;
        }
    }
    if (m_Stock.m_Button.IsSelectOkDone()) {
        // the close button of the list
        Change(&BsMenuMyDesignKeep::State_Out);
        return;
    }
    if (control->IsSelectOkDone()) {
        if (control->IsSelectOkDone() && control->m_pDropTarget != NULL) {
            // a design was dropped onto another one
            m_IsChanged = m_IsChanged | m_Stock.IsIconIndex(control->GetCurrentIndex()) |
                          m_Stock.IsIconIndex(control->GetDropTargetIndex());
            const s32 dst = control->GetDropTargetIndex();
            if (!m_Stock.IsIconIndex(dst) || m_Stock.HasDesign(dst)) {
                control->UpdateItemWindow(&m_Choice);
                BuildDropChoices();
                Change(&BsMenuMyDesignKeep::State_SelectWait);
                return;
            }
            // into an empty stored slot: a design of the player is copied, a stored design is moved
            if (IsPlayerIndex(control->GetCurrentIndex())) {
                const s32 target = control->GetDropTargetIndex();
                const SvMyDesign* design = GetDesign(control->GetCurrentIndex());
                SetDesignAt(&m_Stock, target, design);
                UpdateIcon(control->GetDropTargetIndex());
            } else {
                const s32 target = control->GetDropTargetIndex();
                const SvMyDesign* design = GetDesign(control->GetCurrentIndex());
                SetDesignAt(&m_Stock, target, design);
                UpdateIcon(control->GetDropTargetIndex());
                m_Stock.ClearDesign(control->GetCurrentIndex());
                m_Stock.UpdateIcon(control->GetCurrentIndex());
            }
            control->EndDrag(false, SE_SYS_ITEM_ICON_SET);
            return;
        }
        if (m_Stock.ChangePage(control->GetPressedIndex())) {
            Change(&BsMenuMyDesignKeep::State_Watch);
        }
        return;
    }
    if (!control->IsSelectingOk()) {
        return;
    }
    if ((control->IsSelectOkDone() || control->IsSelectOkOngoing()) && control->m_pDropTarget != NULL) {
        return;
    }
    const s32 index = control->GetSelectedIndex();
    if (m_Stock.ChangeHolder(index)) {
        Change(&BsMenuMyDesignKeep::State_Watch);
        return;
    }
    if (!m_Stock.IsIconIndex(index)) {
        return;
    }
    // a stored design was chosen
    m_Choice.m_Window.m_pAttachPane = control->GetCurrentParentPane();
    nn::math::VEC3 position;
    control->GetCurrentPosition(&position);
    m_Choice.m_Window.m_AttachPosition = position;
    BuildChoices();
    m_IsBusy = true;
    if (m_NameWindow.m_IsShown) {
        m_NameWindow.Hide();
    }
    Change(&BsMenuMyDesignKeep::State_ChoiceEnd);
}

// 0x002DC030 処理待ち
void BsMenuMyDesignKeep::Trans_Main()
{
    if (m_NameWindow.IsWaiting()) {
        m_PendingNameIndex = -1;
        m_NameIndex = -1;
        if (m_NameWindow.m_IsShown == 1) {
            m_NameWindow.Hide();
        }
    }
    m_IsBusy = false;
}

// 0x002DC094 (name is ours)
void BsMenuMyDesignKeep::Action_Swap()
{
    DragIconControl* control = &m_Control;
    if (IsPlayerIndex(control->GetCurrentIndex()) && IsPlayerIndex(control->GetDropTargetIndex())) {
        SvPlayerDesigns* designs = &SvGetCurrentPlayer()->designs;
        const u8 dst = control->GetDropTargetIndex();
        designs->SwapOrder(static_cast<u8>(control->GetCurrentIndex()), dst);
    } else {
        SvMyDesign design;
        design.CopyFrom(GetDesign(control->GetCurrentIndex()));
        const s32 current = control->GetCurrentIndex();
        SetDesignAt(&m_Stock, current, GetDesign(control->GetDropTargetIndex()));
        SetDesignAt(&m_Stock, control->GetDropTargetIndex(), &design);
    }
    UpdateIcon(control->GetCurrentIndex());
    UpdateIcon(control->GetDropTargetIndex());
}

// 0x002DC278 マイデザイン脱衣
void BsMenuMyDesignKeep::State_Undress()
{
    if (PlayerIsChangingOutfit() || !m_Choice.CallIsIdle()) {
        return;
    }
    const script::ChoiceItem* item = m_Choice.CallGetChosenItem();
    m_Choice.CallGetCursor();
    (this->*s_DropActions[item->m_Data])();
    m_Control.EndDrag(item->m_Data != DROP_COPY, SE_SYS_ITEM_ICON_SET);
    Change(&BsMenuMyDesignKeep::State_MenuWait);
}

// 0x002DC328 マイデザイン脱衣
void BsMenuMyDesignKeep::Trans_Undress()
{
    DragIconControl* control = &m_Control;
    // the design of the player that is replaced comes off
    if (m_Choice.CallGetCursor() == DROP_SWAP) {
        if (IsPlayerIndex(control->GetDropTargetIndex()) != IsPlayerIndex(control->GetCurrentIndex())) {
            SvPlayerDesigns* designs = GetDesigns();
            if (IsPlayerIndex(control->GetDropTargetIndex())) {
                PlayerTakeOffDesign(designs->GetOrderedIndex(static_cast<u8>(control->GetDropTargetIndex())));
            } else {
                PlayerTakeOffDesign(designs->GetOrderedIndex(static_cast<u8>(control->GetCurrentIndex())));
            }
        }
    } else if (m_Choice.CallGetCursor() == DROP_COPY) {
        if (IsPlayerIndex(control->GetDropTargetIndex())) {
            SvPlayerDesigns* designs = GetDesigns();
            PlayerTakeOffDesign(designs->GetOrderedIndex(static_cast<u8>(control->GetDropTargetIndex())));
        }
    }
    m_Choice.Unhold();
}

// 0x002DC460 (name is ours)
void BsMenuMyDesignKeep::Action_Erase()
{
    m_Stock.ClearDesign(m_Control.GetSelectedIndex());
    m_Stock.UpdateIcon(m_Control.GetSelectedIndex());
    m_IsChanged = true;
    SoundMgr::PlaySound(SE_SYS_ERASE, m_Control.GetCurrentPan());
}

// 0x002DC4C8 (name is ours)
void BsMenuMyDesignKeep::Action_Quit()
{
    // empty (in the original too)
}

// 0x002DC4CC slot 0x30
oml::framework::Result BsMenuMyDesignKeep::Draw()
{
    m_Layout.Animate();
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    m_Stock.ChangeListBase::Draw();
    m_NameWindow.Draw();
    m_Choice.Draw();
    m_Control.DrawDraggedIcons();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DC520 slot 0x0C
oml::framework::Result BsMenuMyDesignKeep::Initialize()
{
    bool isRead = m_NameWindow.ReadArchive();
    isRead &= m_Reader.ReadArc("Layout/mydsnWin/m_design.arc");
    if (!(m_Stock.ReadArchive() & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    if (!m_Stock.Setup(STOCK_FIRST_INDEX, &m_Reader)) {
        return oml::framework::RESULT_RETRY;
    }
    // the creators of the stored designs get the current town
    svholder::MyDesign* storage = SvGetMyDesign();
    storage->Func76FF2C();
    SvPlayer* player = g_PlayerWork.own.pPlayer;
    SvPersonalId id;
    Func30F66C(player, &id);
    for (u32 holder = 0; holder < svholder::MyDesign::HOLDER_NUM; holder++) {
        for (u32 page = 0; page < svholder::MyDesign::PAGE_NUM; page++) {
            for (u32 slot = 0; slot < svholder::MyDesign::SLOT_NUM; slot++) {
                if (!storage->IsEmpty(holder, page, slot)) {
                    storage->FindDesign(holder, page, slot)->UpdateCreatorTown(&id, &player->playerInfo.townData);
                }
            }
        }
    }
    storage->Func6CD998();
    m_NameWindow.Setup(NULL);
    m_Choice.SetupTextBoxes(m_NameWindow.m_IsArchiveRead ? &m_NameWindow.m_Reader : NULL);
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                    fonts->GetFont(font::GARDEN_MSG_16));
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
    SetFlagVisible(m_Layout.FindPicture("P_Mii_texture"), false);
    g_FormatBuffer.format("%s_%s.bclan", "m_design_scrn", "in_set");
    m_InAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "m_design_scrn", "out_set");
    m_OutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    m_Control.InitializeDrag();
    m_Control.m_pCanDrop = &BsMenuMyDesignKeep::CanDrop;
    SetupIcons();
    m_Group.m_IsTapEnabled = false;
    m_Stock.m_IconGroup.m_IsTapEnabled = true;
    m_Control.AddGroup(&m_Group);
    m_Control.AddGroup(&m_Stock.m_HolderGroup);
    m_Control.AddGroup(&m_Stock.m_PageGroup);
    m_Control.AddGroup(&m_Stock.m_IconGroup);
    m_Control.m_Flags |= ButtonActionControl::ENABLE_BUTTON_SHORTCUT;
    Start("BsMenuMyDesignKeep", s_StateInfos, 9);
    s_pInstance = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DC950 slot 0x24
oml::framework::Result BsMenuMyDesignKeep::Calc()
{
    if ((BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) && !FUN_006ab450()) {
        Change(&BsMenuMyDesignKeep::State_Out);
        m_IsChanged = false;
        FUN_006ab3f4(true);
    }
    ButtonActionControl* button = &m_Stock.m_Button;
    const bool isBusy = m_IsBusy || button->IsSelectOkDone() || button->IsSelectOkOngoing();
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
        button->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        button->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_Stock.ChangeListBase::Update();
    Call();
    m_NameWindow.Update();
    m_Choice.Run();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DCB40 slot 0x18
oml::framework::Result BsMenuMyDesignKeep::Finalize()
{
    BsMenuMgr::s_Result = m_IsChanged != 0;
    m_Layout.UnbindAllAnimation();
    m_NameWindow.Finalize();
    m_Choice.Finalize();
    m_Stock.ChangeStockMyDesign::Finalize();
    m_Control.Finalize();
    for (u32 i = 0; i < DESIGN_NUM; i++) {
        m_Nodes[i].m_Texture.DestroyDynamic();
    }
    m_Allocator.DestroyHeap();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DCBE4 (name is ours)
void BsMenuMyDesignKeep::SetupIcons()
{
    const sead::SafeStringBase<char> name("BsMenuMyDesignKeep");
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
        MyDesignDragIconNode* node = &m_Nodes[i];
        node->Setup(i, &m_Reader);
        nw::gfx::res::ResImageTexture texture = nw::gfx::res::ResImageTexture::CreateDynamic(description, &m_Allocator);
        node->m_Texture = texture;
        designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(i)))->DrawToTextureByPairs(texture.ptr(), true);
        node->UpdatePicture();
        node->SetWearableMarkVisible(designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(i)))->IsWearable());
        g_FormatBuffer.format("%s_%02d", "B_dsgn", i);
        m_Group.AddNode(static_cast<DragIconNode*>(node), m_Layout.FindPane(g_FormatBuffer.getCString()));
    }
}

// 0x002DCD84 (name after the RTTI)
BsMenuMyDesignKeep::BsMenuMyDesignKeep()
    : m_Unknown0x4B0C(0), m_IsBusy(true), m_NameIndex(-1), m_PendingNameIndex(-1), m_Unknown0x5C6C(-1),
      m_IsChanged(false)
{
}

// 0x002DCED8 slot 0x00
// 0x002DCEC8 (deleting dtor)
// 0x00774CD0 (thunk 164)
// 0x00777988 (thunk 40)
// 0x00777974 (deleting thunk 40)
// 0x00774CBC (deleting thunk 164)
BsMenuMyDesignKeep::~BsMenuMyDesignKeep()
{
    // (only the members are destroyed)
}

// 0x00721100 (name is ours)
SvMyDesign* BsMenuMyDesignKeep::GetDesign(s32 index)
{
    if (m_Stock.IsIconIndex(index)) {
        return m_Stock.GetDesign(index);
    }
    if (IsPlayerIndex(index)) {
        SvPlayerDesigns* designs = &g_PlayerWork.own.pPlayer->designs;
        return designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(index)));
    }
    // 0x00993724 (guard 0x00951000)
    static SvMyDesign s_EmptyDesign;
    return &s_EmptyDesign;
}

// 0x007F135C
template oml::framework::Process* oml::framework::Process::Create<BsMenuMyDesignKeep>();
