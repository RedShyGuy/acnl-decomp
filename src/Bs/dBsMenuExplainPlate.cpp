#include "Bs/dBsMenuExplainPlate.h"

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "font/dMgr.h"
#include "Item/item_Api.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dCatalogList.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "script/dMgr.h"
#include "script/dNpcObjCommonLabel.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dTalkPhrase.h"
#include "script/dTalkSystem.h"
#include "script/dWordFix.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvMuseum.h"
#include "Sv/dSvPersonalId.h"

namespace {
// the command cache sizes of the layouts
const u32 BASE_CMD_CACHE_SIZE = 0x1500;
const u32 SIDE_CMD_CACHE_SIZE = 0x1000;
const u32 SHADOW_CMD_CACHE_SIZE = 0x1000;
const u32 PLATE_CMD_CACHE_SIZE = 0x1800;
// the frames of the hand cursor of the side buttons and the offset of the cursor
const s32 SCROLL_CURSOR_TIMER = 7;
const f32 CURSOR_OFFSET_Y = -60.0f;
// the position of the close button (ComButton1Lyt::Setup)
const s32 BUTTON_POSITION = 1;
// the mode of TalkSystem::Jump
const u8 JUMP_MODE = 3;

// (inline) the control chooses (or chose) a button
DECOMP_ALWAYS_INLINE bool IsDeciding(const ButtonActionControl& control)
{
    return control.IsSelectOkDone() || control.IsSelectOkOngoing();
}

// (inline) the disabled flag of a control
DECOMP_ALWAYS_INLINE void SetControlDisabled(ButtonActionControl& control, bool isDisabled)
{
    if (isDisabled) {
        control.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        control.m_Flags &= ~ButtonActionControl::DISABLED;
    }
}
} // namespace

// 0x0084B26C
const BsMenuExplainPlate::Info BsMenuExplainPlate::s_StateInfos[15] = {
    {"In", &BsMenuExplainPlate::Trans_In, &BsMenuExplainPlate::State_In},
    {"Neutral", &BsMenuExplainPlate::Trans_Neutral, &BsMenuExplainPlate::State_Neutral},
    {"Out", &BsMenuExplainPlate::Trans_Out, &BsMenuExplainPlate::State_Out},
    {"ScrollLeft", &BsMenuExplainPlate::Trans_ScrollLeft, &BsMenuExplainPlate::State_ScrollLeft},
    {"ScrollRight", &BsMenuExplainPlate::Trans_ScrollRight, &BsMenuExplainPlate::State_ScrollRight},
    {"ButtonLeftIn", &BsMenuExplainPlate::Trans_ButtonLeftIn, &BsMenuExplainPlate::State_ButtonLeftIn},
    {"ButtonRightIn", &BsMenuExplainPlate::Trans_ButtonRightIn, &BsMenuExplainPlate::State_ButtonRightIn},
    {"ButtonLeftOut", &BsMenuExplainPlate::Trans_ButtonLeftOut, &BsMenuExplainPlate::State_ButtonLeftOut},
    {"ButtonRightOut", &BsMenuExplainPlate::Trans_ButtonRightOut, &BsMenuExplainPlate::State_ButtonRightOut},
    {"ButtonLeftInRightOut", &BsMenuExplainPlate::Trans_ButtonLeftInRightOut,
     &BsMenuExplainPlate::State_ButtonLeftInRightOut},
    {"ButtonRightInLeftOut", &BsMenuExplainPlate::Trans_ButtonRightInLeftOut,
     &BsMenuExplainPlate::State_ButtonRightInLeftOut},
    {"Explain", &BsMenuExplainPlate::Trans_Explain, &BsMenuExplainPlate::State_Explain},
    {"CommonButtonIn", &BsMenuExplainPlate::Trans_CommonButtonIn, &BsMenuExplainPlate::State_CommonButtonIn},
    {"CommonButtonOut", &BsMenuExplainPlate::Trans_CommonButtonOut, &BsMenuExplainPlate::State_CommonButtonOut},
    {"Idle", &BsMenuExplainPlate::Trans_Idle, &BsMenuExplainPlate::State_Idle},
};

// 0x007F1068
template oml::framework::Process* oml::framework::Process::Create<BsMenuExplainPlate>();

// 0x002D7764 (name is ours)
void BsMenuExplainPlate::UpdatePlatePositions()
{
    const nn::math::VEC3 base =
        m_BaseLayout.FindPane("N_scrl_00")->m_Translate + m_BaseLayout.FindPane("N_base_00")->m_Translate;
    for (s32 i = 0; i < PLATE_NUM; i++) {
        const nn::math::VEC3 pos = m_pPositions[i]->m_Translate + base;
        m_pPlates[i]->m_pRootPane->SetTranslate(pos);
        m_pPlates[i]->m_Layout.Animate();
    }
}

// 0x002D781C Idle
void BsMenuExplainPlate::State_Idle()
{
    // empty (in the original too)
}

// 0x002D7820 Idle
void BsMenuExplainPlate::Trans_Idle()
{
    // empty (in the original too)
}

// 0x002D7824 slot 0x64
// 0x007777A8 (thunk 40)
void BsMenuExplainPlate::OnPageEnd(u8)
{
    if (m_pOwner->GetMessageNumber() != NPC_OBJ_COMMON_MUSEUM_PLATE_ANONYMOUS &&
        m_pOwner->GetMessageNumber() != NPC_OBJ_COMMON_MUSEUM_PLATE_DONOR) {
        return;
    }
    // the explanation of the item in the file of its kind
    const char* files[3] = {"SYS_Museum_Insect", "SYS_Museum_Fish", "SYS_Museum_Diving"};
    const s32 offsets[3] = {1, 1, 1};
    s32 kind = 0;
    if (m_ItemKind == item::KIND_INSECT) {
        kind = 0;
    } else if (m_ItemKind == item::KIND_FISH) {
        kind = 1;
    } else if (m_ItemKind == item::KIND_DIVE_FISH) {
        kind = 2;
    }
    m_pOwner->Jump(m_ItemIndex + offsets[kind], files[kind], NULL, JUMP_MODE);
}

// 0x002D78E4 Explain
void BsMenuExplainPlate::State_Explain()
{
    if (!m_pOwner->IsFinished()) {
        return;
    }
    script::Mgr::s_pInstance->m_pTalk->ReleaseRecept();
    for (s32 i = 0; i < ROW_NUM; i++) {
        ExplainPlate* plate = &m_ButtonPlates[i];
        if (plate->m_Control.IsSelectOkDone()) {
            plate->m_Control.UnselectCurrent();
            plate->m_Control.Reset();
        }
    }
    Change(&BsMenuExplainPlate::State_Neutral);
}

// 0x002D7978 Neutral
void BsMenuExplainPlate::State_Neutral()
{
    bool isPlateDeciding = IsDeciding(m_ButtonPlates[0].m_Control) || IsDeciding(m_ButtonPlates[1].m_Control) ||
                           IsDeciding(m_ButtonPlates[2].m_Control);
    // the buttons of the plates
    for (s32 i = 0; i < ROW_NUM; i++) {
        ExplainPlate* plate = &m_ButtonPlates[i];
        SetControlDisabled(plate->m_Control, (isPlateDeciding && plate->m_Control.m_pCurrent == NULL) ||
                                                 IsDeciding(m_Button.m_Control) || IsDeciding(m_ScrollControl));
        plate->Update();
        if (plate->m_Control.IsSelectOkDone()) {
            m_SelectedIndex = plate->m_Index;
            ChangeInline(&BsMenuExplainPlate::State_Explain);
            return;
        }
        if (IsDeciding(plate->m_Control)) {
            isPlateDeciding = true;
        }
    }
    // the close button
    SetControlDisabled(m_Button.m_Control, isPlateDeciding || IsDeciding(m_ScrollControl));
    m_Button.Update();
    if (m_Button.m_Control.IsSelectOkDone()) {
        BsMenuMgr::s_Result = m_Button.m_Control.GetDecidedIndex();
        Change(&BsMenuExplainPlate::State_CommonButtonOut);
        return;
    }
    // the side buttons
    SetControlDisabled(m_ScrollControl, isPlateDeciding || IsDeciding(m_Button.m_Control));
    m_ScrollControl.Update();
    if (m_ScrollControl.IsSelectOkDone()) {
        const s32 index = m_ScrollControl.GetPressedIndex();
        if (index == 0) {
            Change(&BsMenuExplainPlate::State_ScrollLeft);
        } else if (index == 1) {
            Change(&BsMenuExplainPlate::State_ScrollRight);
        }
        m_ScrollControl.Reset();
        m_ScrollControl.UnselectActive();
    }
    if (m_ScrollControl.m_pCurrent != NULL) {
        m_SideLayout.Animate();
    }
}

// 0x002D7DF8 Explain
void BsMenuExplainPlate::Trans_Explain()
{
    script::Mgr::s_pInstance->m_pTalk->SetRecept(this);
    SvMuseum* museum = &GetGardenPlus()->data.townData.museum;
    const SvFgName item = AcInsectFishPlate::GetItem(m_SelectedIndex);
    const u32 date = museum->GetDonationDate(item);
    m_ItemKind = item.GetKind();
    m_ItemIndex = item::GetIndex(item);
    SvPersonalId donor;
    const bool hasDonor = Func76D974(museum, &donor, &item);
    SetFile("NPC_Obj_Common");
    if (hasDonor && donor.playerData.IsValid()) {
        SetNumberText(NPC_OBJ_COMMON_MUSEUM_PLATE_DONOR);
    } else {
        SetNumberText(NPC_OBJ_COMMON_MUSEUM_PLATE_ANONYMOUS);
    }
    {
        const script::WordFix<33> name = item.GetName(NULL);
        m_pOwner->GetPhrase()->SetWord2C0(name, 0);
    }
    // the date of the donation: year in the low half, then the month and the day
    m_pOwner->GetPhrase()->SetTag4_13(static_cast<u16>(date), 0);
    m_pOwner->GetPhrase()->SetMonth(static_cast<u8>(date >> 16), 0);
    m_pOwner->GetPhrase()->SetDay(date >> 24, 0);
    {
        script::WordFix<9> donorName;
        MakePlayerName(&donorName, donor.playerData.playerName, donor.playerData.gender & 1);
        m_pOwner->GetPhrase()->SetWord2B4(donorName, 0);
    }
    m_pOwner->Next(true);
    m_IsHandCursorDisabled = false;
    BsHandCursor* cursor = BsMenuMgr::Get()->m_pBsHandCursor;
    if (cursor->m_IsEnabled == true) {
        cursor->Disable();
        m_IsHandCursorDisabled = true;
    }
}

// 0x002D809C Neutral
void BsMenuExplainPlate::Trans_Neutral()
{
    // empty (in the original too)
}

// 0x002D80A0 (name is ours)
void BsMenuExplainPlate::UpdatePlates()
{
    for (s32 i = 0; i < PLATE_NUM; i++) {
        SetFlagVisible(m_pPlates[i]->m_pRootPane, false);
        m_pPlates[i]->m_Layout.Animate();
    }
    s32 index = 0;
    s32 slot;
    s32 shown;
    if (m_Scroll == 0) {
        // the first row stays empty on the first page
        slot = ROW_NUM;
        shown = 0;
    } else {
        // the items before the row above the scroll position are skipped
        const s32 skip = m_Scroll - ROW_NUM;
        shown = 0;
        while (shown < skip) {
            if (!AcInsectFishPlate::GetItem(index).IsEmpty()) {
                shown++;
            }
            index++;
        }
        slot = 0;
        shown = m_Scroll - ROW_NUM;
    }
    while (static_cast<u32>(shown) < m_ItemNum) {
        const SvFgName item = AcInsectFishPlate::GetItem(index);
        if (!item.IsEmpty()) {
            const script::WordFix<33> name = item.GetName(NULL);
            ExplainPlateBase* plate = m_pPlates[slot];
            plate->m_Name.SetText(&name);
            plate->m_Name.CommitText();
            plate->m_Layout.Animate();
            plate->m_Index = index;
            plate->SetIcon(&m_IconReader, &item, m_IsFish);
            SetFlagVisible(plate->m_pRootPane, true);
            plate->m_Layout.Animate();
            slot++;
            shown++;
        }
        index++;
        if (slot >= PLATE_NUM) {
            break;
        }
    }
}

// 0x002D8348 (name is ours)
void BsMenuExplainPlate::SetupScrollButtons()
{
    ButtonActionControl::Description desc = {
        NULL,
        NULL,
        NULL,
        "plt_side_btn_touch.bclan",
        "plt_side_btn_select.bclan",
        "plt_side_btn_touch_ok.bclan",
        "plt_side_btn_select_ok.bclan",
        SCROLL_CURSOR_TIMER,
        NULL,
    };
    desc.resAcc = &m_Reader;
    desc.layout = &m_SideLayout;
    m_ScrollControl.Initialize(desc, NULL);
    m_ScrollControl.m_Flags |= ButtonActionControl::ENABLE_BUTTON_SHORTCUT;
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, CURSOR_OFFSET_Y), 0, 0, NULL};
    const char* panes[2] = {"B_btnL_00", "B_btnR_00"};
    const char* groups[2] = {"G_btnL_00", "G_btnR_00"};
    for (s32 i = 0; i < 2; i++) {
        info.pane = m_SideLayout.FindPane(panes[i]);
        info.group = m_SideLayout.FindGroup(groups[i]);
        info.index = i;
        info.input = 0;
        m_ScrollButtons[i].Initialize(info);
        m_ScrollControl.AddNode(&m_ScrollButtons[i], true);
    }
    m_ScrollButtons[0].m_SeOk = SE_SYS_PLATE_PAGE_BTN_DEC;
    m_ScrollButtons[0].m_OkSoundEnabled = true;
    m_ScrollButtons[0].m_Se = SE_SYS_PLATE_PAGE_BTN_ACTIVE;
    m_ScrollButtons[0].m_SoundEnabled = true;
    m_ScrollButtons[0].m_SoundMode = true;
    m_ScrollButtons[1].m_SeOk = SE_SYS_PLATE_PAGE_BTN_INC;
    m_ScrollButtons[1].m_OkSoundEnabled = true;
    m_ScrollButtons[1].m_Se = SE_SYS_PLATE_PAGE_BTN_ACTIVE;
    m_ScrollButtons[1].m_SoundEnabled = true;
    m_ScrollButtons[1].m_SoundMode = true;
    m_ScrollControl.SetCursor(false);
    m_ScrollControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_ScrollControl.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
}

// 0x002D84F8 In
void BsMenuExplainPlate::State_In()
{
    if (m_BaseInAnim.IsDone() && m_ShadowInAnim.IsDone() && m_SideInAnim.IsDone()) {
        m_BaseLayout.UnbindAnimation(&m_BaseInAnim, m_BaseLayout.FindGroup("G_inout_00"), false);
        m_ShadowLayout.UnbindAnimation(&m_ShadowInAnim, m_ShadowLayout.FindGroup("G_inout_00"), false);
        Change(&BsMenuExplainPlate::State_CommonButtonIn);
        return;
    }
    m_BaseInAnim.IncreaseFrame();
    m_BaseLayout.Animate();
    m_ShadowInAnim.IncreaseFrame();
    m_ShadowLayout.Animate();
    m_SideInAnim.IncreaseFrame();
    m_SideLayout.Animate();
    UpdatePlatePositions();
}

// 0x002D8614 In
void BsMenuExplainPlate::Trans_In()
{
    m_BaseLayout.BindAnimation(&m_BaseInAnim, m_BaseLayout.FindGroup("G_inout_00"), false);
    m_BaseInAnim.SetFrame(0.0f);
    m_ShadowLayout.BindAnimation(&m_ShadowInAnim, m_ShadowLayout.FindGroup("G_inout_00"), false);
    m_ShadowInAnim.SetFrame(0.0f);
    // the side buttons start hidden
    m_SideLayout.BindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutL_00"), false);
    m_SideLayout.BindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutR_00"), false);
    m_SideOutAnim.SetLastFrame();
    m_SideLayout.Animate();
    m_SideLayout.UnbindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutL_00"), false);
    m_SideLayout.UnbindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutR_00"), false);
    SetFlagVisible(m_pLeftButtonPane, false);
    SetFlagVisible(m_pRightButtonPane, false);
    UpdatePlates();
    m_ScrollButtons[0].m_IsActive = false;
}

// 0x002D87BC Out
void BsMenuExplainPlate::State_Out()
{
    if (m_BaseOutAnim.IsDone() && m_ShadowOutAnim.IsDone() && m_SideOutAnim.IsDone()) {
        m_BaseLayout.UnbindAnimation(&m_BaseOutAnim, m_BaseLayout.FindGroup("G_inout_00"), false);
        m_ShadowLayout.UnbindAnimation(&m_ShadowOutAnim, m_ShadowLayout.FindGroup("G_inout_00"), false);
        m_SideLayout.UnbindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutL_00"), false);
        m_SideLayout.UnbindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutR_00"), false);
        StopSelf();
        BsMenuMgr::s_Unknown950D2C = 1;
        Change(&BsMenuExplainPlate::State_Idle);
        return;
    }
    m_BaseOutAnim.IncreaseFrame();
    m_BaseLayout.Animate();
    m_ShadowOutAnim.IncreaseFrame();
    m_ShadowLayout.Animate();
    m_SideOutAnim.IncreaseFrame();
    m_SideLayout.Animate();
    UpdatePlatePositions();
}

// 0x002D8950 Out
void BsMenuExplainPlate::Trans_Out()
{
    m_BaseLayout.BindAnimation(&m_BaseOutAnim, m_BaseLayout.FindGroup("G_inout_00"), false);
    m_BaseOutAnim.SetFrame(0.0f);
    m_ShadowLayout.BindAnimation(&m_ShadowOutAnim, m_ShadowLayout.FindGroup("G_inout_00"), false);
    m_ShadowOutAnim.SetFrame(0.0f);
    m_SideLayout.BindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutL_00"), false);
    m_SideLayout.BindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutR_00"), false);
    m_SideOutAnim.SetFrame(0.0f);
    ButtonActionControl::DisableHandCursor();
}

// 0x002D8A70 ScrollLeft
void BsMenuExplainPlate::State_ScrollLeft()
{
    if (m_ScrollRightAnim.IsDone()) {
        m_ScrollRightAnim.SetFrame(0.0f);
        m_BaseLayout.Animate();
        m_BaseLayout.UnbindAnimation(&m_ScrollRightAnim, m_BaseLayout.FindGroup("G_scrl_00"), false);
        m_Scroll -= ROW_NUM;
        UpdatePlates();
        // the side buttons of the new position
        const bool isRightShown = m_pRightButtonPane->IsVisible();
        if (m_Scroll != 0) {
            if (isRightShown) {
                Change(&BsMenuExplainPlate::State_Neutral);
            } else {
                Change(&BsMenuExplainPlate::State_ButtonRightIn);
            }
        } else {
            if (isRightShown) {
                Change(&BsMenuExplainPlate::State_ButtonLeftOut);
            } else {
                Change(&BsMenuExplainPlate::State_ButtonRightInLeftOut);
            }
        }
    } else {
        m_ScrollRightAnim.IncreaseFrame();
    }
    UpdatePlatePositions();
}

// 0x002D8BA8 ScrollLeft
void BsMenuExplainPlate::Trans_ScrollLeft()
{
    m_BaseLayout.BindAnimation(&m_ScrollRightAnim, m_BaseLayout.FindGroup("G_scrl_00"), false);
    m_ScrollRightAnim.SetFrame(0.0f);
    SoundMgr::PlaySound(SE_SYS_PLATE_PAGE_CHANGE, 0.0f);
}

// 0x002D8C20 ScrollRight
void BsMenuExplainPlate::State_ScrollRight()
{
    if (m_ScrollLeftAnim.IsDone()) {
        m_ScrollLeftAnim.SetFrame(0.0f);
        m_BaseLayout.Animate();
        m_BaseLayout.UnbindAnimation(&m_ScrollLeftAnim, m_BaseLayout.FindGroup("G_scrl_00"), false);
        m_Scroll += ROW_NUM;
        UpdatePlates();
        // the side buttons of the new position
        const bool isLeftShown = m_pLeftButtonPane->IsVisible();
        if (static_cast<u32>(m_Scroll + ROW_NUM) > m_ItemNum - 1) {
            if (isLeftShown) {
                Change(&BsMenuExplainPlate::State_ButtonRightOut);
            } else {
                Change(&BsMenuExplainPlate::State_ButtonLeftInRightOut);
            }
        } else {
            if (isLeftShown) {
                Change(&BsMenuExplainPlate::State_Neutral);
            } else {
                Change(&BsMenuExplainPlate::State_ButtonLeftIn);
            }
        }
    } else {
        m_ScrollLeftAnim.IncreaseFrame();
    }
    UpdatePlatePositions();
}

// 0x002D8D64 ScrollRight
void BsMenuExplainPlate::Trans_ScrollRight()
{
    m_BaseLayout.BindAnimation(&m_ScrollLeftAnim, m_BaseLayout.FindGroup("G_scrl_00"), false);
    m_ScrollLeftAnim.SetFrame(0.0f);
    SoundMgr::PlaySound(SE_SYS_PLATE_PAGE_CHANGE, 0.0f);
}

// 0x002D8DDC CommonButtonIn
void BsMenuExplainPlate::State_CommonButtonIn()
{
    if (!m_Button.m_Control.IsBusy()) {
        if (m_ItemNum > ROW_NUM) {
            Change(&BsMenuExplainPlate::State_ButtonRightIn);
        } else {
            Change(&BsMenuExplainPlate::State_Neutral);
        }
    }
    m_Button.Update();
}

// 0x002D8E40 CommonButtonIn
void BsMenuExplainPlate::Trans_CommonButtonIn()
{
    m_Button.m_Control.StartIn();
}

// 0x002D8E4C CommonButtonOut
void BsMenuExplainPlate::State_CommonButtonOut()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuExplainPlate::State_Out);
    }
    m_Button.Update();
}

// 0x002D8E8C CommonButtonOut
void BsMenuExplainPlate::Trans_CommonButtonOut()
{
    m_Button.m_Control.StartOut();
}

// 0x002D8E98 ButtonLeftIn
void BsMenuExplainPlate::State_ButtonLeftIn()
{
    if (m_SideInAnim.IsDone()) {
        m_SideLayout.UnbindAnimation(&m_SideInAnim, m_SideLayout.FindGroup("G_inoutL_00"), false);
        Change(&BsMenuExplainPlate::State_Neutral);
        return;
    }
    m_SideInAnim.IncreaseFrame();
    m_SideLayout.Animate();
}

// 0x002D8F1C ButtonLeftIn
void BsMenuExplainPlate::Trans_ButtonLeftIn()
{
    m_SideLayout.BindAnimation(&m_SideInAnim, m_SideLayout.FindGroup("G_inoutL_00"), false);
    m_SideInAnim.SetFrame(0.0f);
    SetFlagVisible(m_pLeftButtonPane, true);
    m_ScrollButtons[0].m_IsActive = true;
}

// 0x002D8F9C ButtonLeftOut
void BsMenuExplainPlate::State_ButtonLeftOut()
{
    if (m_SideOutAnim.IsDone()) {
        m_SideLayout.UnbindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutL_00"), false);
        SetFlagVisible(m_pLeftButtonPane, false);
        Change(&BsMenuExplainPlate::State_Neutral);
        return;
    }
    m_SideOutAnim.IncreaseFrame();
    m_SideLayout.Animate();
}

// 0x002D9030 ButtonRightIn
void BsMenuExplainPlate::State_ButtonRightIn()
{
    if (m_SideInAnim.IsDone()) {
        m_SideLayout.UnbindAnimation(&m_SideInAnim, m_SideLayout.FindGroup("G_inoutR_00"), false);
        Change(&BsMenuExplainPlate::State_Neutral);
        return;
    }
    m_SideInAnim.IncreaseFrame();
    m_SideLayout.Animate();
}

// 0x002D90B4 ButtonLeftOut
void BsMenuExplainPlate::Trans_ButtonLeftOut()
{
    m_SideLayout.BindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutL_00"), false);
    m_SideOutAnim.SetFrame(0.0f);
    m_ScrollButtons[0].m_IsActive = false;
}

// 0x002D9120 ButtonRightIn
void BsMenuExplainPlate::Trans_ButtonRightIn()
{
    m_SideLayout.BindAnimation(&m_SideInAnim, m_SideLayout.FindGroup("G_inoutR_00"), false);
    m_SideInAnim.SetFrame(0.0f);
    SetFlagVisible(m_pRightButtonPane, true);
    m_ScrollButtons[1].m_IsActive = true;
}

// 0x002D91A0 ButtonRightOut
void BsMenuExplainPlate::State_ButtonRightOut()
{
    if (m_SideOutAnim.IsDone()) {
        m_SideLayout.UnbindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutR_00"), false);
        SetFlagVisible(m_pRightButtonPane, false);
        Change(&BsMenuExplainPlate::State_Neutral);
        return;
    }
    m_SideOutAnim.IncreaseFrame();
    m_SideLayout.Animate();
}

// 0x002D9234 ButtonRightOut
void BsMenuExplainPlate::Trans_ButtonRightOut()
{
    m_SideLayout.BindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutR_00"), false);
    m_SideOutAnim.SetFrame(0.0f);
    m_ScrollButtons[1].m_IsActive = false;
}

// 0x002D92A0 ButtonLeftInRightOut
void BsMenuExplainPlate::State_ButtonLeftInRightOut()
{
    if (m_SideInAnim.IsDone() && m_SideOutAnim.IsDone()) {
        m_SideLayout.UnbindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutR_00"), false);
        m_SideLayout.UnbindAnimation(&m_SideInAnim, m_SideLayout.FindGroup("G_inoutL_00"), false);
        SetFlagVisible(m_pRightButtonPane, false);
        Change(&BsMenuExplainPlate::State_Neutral);
        return;
    }
    m_SideInAnim.IncreaseFrame();
    m_SideOutAnim.IncreaseFrame();
    m_SideLayout.Animate();
}

// 0x002D9388 ButtonRightInLeftOut
void BsMenuExplainPlate::State_ButtonRightInLeftOut()
{
    if (m_SideInAnim.IsDone() && m_SideOutAnim.IsDone()) {
        m_SideLayout.UnbindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutL_00"), false);
        m_SideLayout.UnbindAnimation(&m_SideInAnim, m_SideLayout.FindGroup("G_inoutR_00"), false);
        SetFlagVisible(m_pLeftButtonPane, false);
        Change(&BsMenuExplainPlate::State_Neutral);
        return;
    }
    m_SideInAnim.IncreaseFrame();
    m_SideOutAnim.IncreaseFrame();
    m_SideLayout.Animate();
}

// 0x002D9470 ButtonLeftInRightOut
void BsMenuExplainPlate::Trans_ButtonLeftInRightOut()
{
    m_SideLayout.BindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutR_00"), false);
    m_SideOutAnim.SetFrame(0.0f);
    m_SideLayout.BindAnimation(&m_SideInAnim, m_SideLayout.FindGroup("G_inoutL_00"), false);
    m_SideInAnim.SetFrame(0.0f);
    SetFlagVisible(m_pLeftButtonPane, true);
    m_ScrollButtons[0].m_IsActive = true;
    m_ScrollButtons[1].m_IsActive = false;
}

// 0x002D9550 ButtonRightInLeftOut
void BsMenuExplainPlate::Trans_ButtonRightInLeftOut()
{
    m_SideLayout.BindAnimation(&m_SideOutAnim, m_SideLayout.FindGroup("G_inoutL_00"), false);
    m_SideOutAnim.SetFrame(0.0f);
    m_SideLayout.BindAnimation(&m_SideInAnim, m_SideLayout.FindGroup("G_inoutR_00"), false);
    m_SideInAnim.SetFrame(0.0f);
    SetFlagVisible(m_pRightButtonPane, true);
    m_ScrollButtons[0].m_IsActive = false;
    m_ScrollButtons[1].m_IsActive = true;
}

// 0x002D9630 slot 0x30
oml::framework::Result BsMenuExplainPlate::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_BaseLayout, true);
    for (s32 i = 0; i < PLATE_NUM; i++) {
        ExplainPlateBase* plate = m_pPlates[i];
        if (plate->m_pRootPane->IsVisible()) {
            ssys::ma::lyt::LayoutMgr::Get()->Register(&plate->m_Layout, true);
        }
    }
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_ShadowLayout, true);
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_SideLayout, true);
    m_Button.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002D96C8 slot 0x0C
oml::framework::Result BsMenuExplainPlate::Initialize()
{
    if (!m_Reader.ReadArc("Layout/plate/plate.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    if (!m_Button.ReadArchive()) {
        return oml::framework::RESULT_RETRY;
    }
    if (!m_IconReader.ReadArc("Layout/ItemWin/item_icon_tex.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                    fonts->GetFont(font::GARDEN_MSG_16));
    m_BaseLayout.m_pArcReader = &m_Reader;
    m_SideLayout.m_pArcReader = &m_Reader;
    m_ShadowLayout.m_pArcReader = &m_Reader;
    m_BaseLayout.Build("plt_base.bclyt", NULL, BASE_CMD_CACHE_SIZE);
    m_SideLayout.Build("plt_side_btn.bclyt", NULL, SIDE_CMD_CACHE_SIZE);
    m_ShadowLayout.Build("plt_sh.bclyt", NULL, SHADOW_CMD_CACHE_SIZE);
    m_BaseInAnim.Initialize("plt_base_in.bclan", &m_Reader);
    m_BaseOutAnim.Initialize("plt_base_out.bclan", &m_Reader);
    m_ScrollRightAnim.Initialize("plt_base_scrlR.bclan", &m_Reader);
    m_ScrollLeftAnim.Initialize("plt_base_scrlL.bclan", &m_Reader);
    m_LoopAnim.Initialize("plt_base_loop.bclan", &m_Reader);
    m_SideInAnim.Initialize("plt_side_btn_in.bclan", &m_Reader);
    m_SideOutAnim.Initialize("plt_side_btn_out.bclan", &m_Reader);
    m_ShadowInAnim.Initialize("plt_sh_in.bclan", &m_Reader);
    m_ShadowOutAnim.Initialize("plt_sh_out.bclan", &m_Reader);
    m_Button.Setup(BUTTON_POSITION);
    m_Button.m_Control.SetDecide(false);
    m_Button.m_Control.SetText(SYS_2D_UI_BUTTON_CLOSE, "SYS_2D_UI");
    // the items of the list
    m_Scroll = 0;
    m_ItemNum = 0;
    const s32 num = AcInsectFishPlate::GetItemNum();
    if (num != -1) {
        for (s32 i = 0; i < num; i++) {
            if (!AcInsectFishPlate::GetItem(i).IsEmpty()) {
                m_ItemNum++;
            }
        }
    }
    for (s32 i = 0; i < PLATE_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", "N_pos", i);
        m_pPositions[i] = m_BaseLayout.FindPane(g_FormatBuffer.getCString());
    }
    m_pLeftButtonPane = m_SideLayout.FindPane("N_btnL_00");
    m_pRightButtonPane = m_SideLayout.FindPane("N_btnR_00");
    // the plates by position: the middle row has the buttons
    m_pPlates[0] = &m_Plates[0];
    m_pPlates[1] = &m_Plates[1];
    m_pPlates[2] = &m_Plates[2];
    m_pPlates[3] = &m_ButtonPlates[0];
    m_pPlates[4] = &m_ButtonPlates[1];
    m_pPlates[5] = &m_ButtonPlates[2];
    m_pPlates[6] = &m_Plates[3];
    m_pPlates[7] = &m_Plates[4];
    m_pPlates[8] = &m_Plates[5];
    SetupScrollButtons();
    switch (m_Kind) {
    case BsMenuMgr::MENU_EXPLAIN_PLATE_FISH:
        m_IsFish = true;
        SetFlagVisible(m_BaseLayout.FindPane("P_insct_00"), false);
        break;
    case BsMenuMgr::MENU_EXPLAIN_PLATE_INSECT:
        m_IsFish = false;
        SetFlagVisible(m_BaseLayout.FindPane("P_fish_00"), false);
        break;
    }
    for (s32 i = 0; i < PLATE_NUM; i++) {
        const bool isFish = m_IsFish;
        ExplainPlateBase* plate = m_pPlates[i];
        plate->m_Layout.m_pArcReader = &m_Reader;
        plate->m_Layout.Build("plt_btn.bclyt", NULL, PLATE_CMD_CACHE_SIZE);
        plate->m_pRootPane = plate->m_Layout.FindPane("N_all_00");
        SetFlagVisible(plate->m_Layout.FindPane("N_fish_00"), isFish);
        SetFlagVisible(plate->m_Layout.FindPane("N_insct_00"), !isFish);
        plate->SetupButton(&m_Reader, isFish);
        plate->SetupName(isFish);
    }
    m_BaseLayout.BindAnimation(&m_LoopAnim, m_BaseLayout.FindGroup("G_wave_00"), false);
    m_BaseLayout.BindAnimation(&m_LoopAnim, m_BaseLayout.FindGroup("G_grs_00"), false);
    m_LoopAnim.SetFrame(0.0f);
    Start("BsMenuExplainPlate", s_StateInfos, 15);
    return oml::framework::RESULT_SUCCESS;
}

// 0x002D9D84 slot 0x24
oml::framework::Result BsMenuExplainPlate::Calc()
{
    m_LoopAnim.IncreaseFrame();
    m_BaseLayout.Animate();
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002D9E30 slot 0x18
oml::framework::Result BsMenuExplainPlate::Finalize()
{
    m_Reader.Clear();
    m_BaseLayout.UnbindAllAnimation();
    m_ShadowLayout.UnbindAllAnimation();
    m_SideLayout.UnbindAllAnimation();
    for (s32 i = 0; i < PLATE_NUM; i++) {
        m_pPlates[i]->m_Layout.UnbindAllAnimation();
    }
    m_Button.Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002D9E98
BsMenuExplainPlate::BsMenuExplainPlate()
    : m_pLeftButtonPane(NULL), m_pRightButtonPane(NULL), m_ItemNum(0), m_Scroll(0), m_SelectedIndex(0),
      m_ItemKind(item::KIND_END), m_ItemIndex(0), m_IsFish(false), m_IsHandCursorDisabled(false)
{
}

// 0x002DA06C slot 0x00
// 0x002DA05C (deleting dtor)
// 0x00777878 (thunk 40)
// 0x00777864 (deleting thunk 40)
// 0x00774CAC (thunk 164)
// 0x00774C98 (deleting thunk 164)
BsMenuExplainPlate::~BsMenuExplainPlate()
{
    // (only the members are destroyed)
}
