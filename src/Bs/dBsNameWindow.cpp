#include "Bs/dBsNameWindow.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsNameWindowExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsSkb.h"
#include "netgame/netgame_Api.h"
#include "Other/dProcMgr.h"
#include "script/dSys2DUiLabel.h"
#include "script/dWordCPtrSv.h"
#include "script/dWordPtr.h"
#include "script/dWordPtrSv.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringUtil.h"
#include "sead/seadWFixedSafeString.h"
#include "Other/dRegion.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "sys/dSwkbd.h"

// the kind of SetName: the keyboard of this kind starts with g_NameWindowText (KIND_NUM: no kind)
// 0x00951134 (name is ours)
u8 g_NameWindowKeptKind = BsNameWindow::KIND_NUM;
// 0x00951138
BsNameWindow* BsNameWindow::s_pInstance;
// 0x0095113C (name is ours)
s32 g_NameWindowStopCount;
// the typed name
// 0x00994064 (name is ours)
sead::WFixedSafeString<33> g_NameWindowText;

namespace {

// KeyboardParam::acceptMode of most kinds, the birthday and the dream address
const s32 ACCEPT_MODE_DEFAULT = 2;
const s32 ACCEPT_MODE_BIRTHDAY = 3;
const s32 ACCEPT_MODE_DREAM_ADDRESS = 4;
// the size of the names in the save data
const u32 PLAYER_NAME_SIZE = 9;
const u32 EXHIBIT_NAME_SIZE = 17;
// the exhibition rooms of the museum in the save data (like BsNpcMgr)
const u32 EXHIBIT_OFFSET = 0x6AE38;
// BsMenuMgr::s_Result
const u8 RESULT_CANCEL = 0;
const u8 RESULT_OK = 1;

// the text of the window as a word of the size of the keyboard
DECOMP_ALWAYS_INLINE const char16* GetText()
{
    return reinterpret_cast<const char16*>(g_NameWindowText.getCString());
}

// the window gets the name of an exhibition room of the museum
DECOMP_ALWAYS_INLINE void CopyExhibitName()
{
    const u32 room = g_Unknown94EFB4;
    script::WordPtr word(const_cast<char16*>(GetText()), sys::g_KeyboardParam.maxLength + 1);
    const s8* data = Func76DE58(reinterpret_cast<u8*>(GetGardenData()) + EXHIBIT_OFFSET, static_cast<u8>(room));
    const script::WordCPtrSv name(Func70CCE8(data), EXHIBIT_NAME_SIZE);
    static_cast<script::IWord&>(word).Copy(name);
}

} // namespace

// 0x001FE374 (name is ours)
script::WordCPtr BsNameWindow::GetName()
{
    const s32 size = g_NameWindowText.getLength() + 1;
    return script::WordCPtr(GetText(), size);
}

// 0x001FE400 (name is ours)
bool BsNameWindow::Create(u32 kind)
{
    s_pInstance = static_cast<BsNameWindow*>(ProcMgr::Create(PROC_BS_NAME_WINDOW, kind, PROC_TYPE_BASE));
    return s_pInstance != NULL;
}

// 0x001FE438 (name is ours)
void BsNameWindow::ClearName()
{
    g_NameWindowText.clear();
}

// 0x001FE458 (name is ours)
void BsNameWindow::End()
{
    s_pInstance->StopSelf();
    s_pInstance = NULL;
}

// 0x001FE478 (name is ours)
void BsNameWindow::SetName(u32 kind, const script::IWord* name)
{
    g_NameWindowKeptKind = kind;
    const s32 size = g_NameWindowText.getBufferSize();
    script::WordPtr word(const_cast<char16*>(GetText()), size);
    static_cast<script::IWord&>(word).Copy(*name);
}

// 0x001FE4E0 slot 0x30
oml::framework::Result BsNameWindow::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FE4E8 slot 0x0C
oml::framework::Result BsNameWindow::Initialize()
{
    m_IsDone = false;
    OpenKeyboard();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FE500 (name is ours)
bool BsNameWindow::Close()
{
    if (s_pInstance == NULL) {
        return true;
    }
    if (g_NameWindowStopCount == 0) {
        s_pInstance->StopSelf();
        g_NameWindowStopCount++;
    }
    return false;
}

// 0x001FE544 slot 0x24
oml::framework::Result BsNameWindow::Calc()
{
    (this->*m_UpdateFunc)();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FE574 slot 0x18
oml::framework::Result BsNameWindow::Finalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FE57C (name is ours)
void BsNameWindow::UpdateStart()
{
    m_UpdateFunc = &BsNameWindow::UpdateInput;
}

// 0x001FE594 (name is ours)
void BsNameWindow::OpenKeyboard()
{
    // (the original copies the table from 0x00854D8C)
    const KindInfo infos[KIND_NUM] = {
        {sys::KEYBOARD_KIND_YOUR_NAME, 6, 8, 0},      {sys::KEYBOARD_KIND_TOWN_NAME, 6, 8, 0},
        {sys::KEYBOARD_KIND_NICKNAME, 6, 8, 0},       {sys::KEYBOARD_KIND_CATCHPHRASE, 4, 10, 0},
        {sys::KEYBOARD_KIND_GREETING, 12, 16, 0},     {sys::KEYBOARD_KIND_EXHIBIT_NAME, 12, 16, 1},
        {sys::KEYBOARD_KIND_SONG_REQUEST, 12, 20, 1}, {sys::KEYBOARD_KIND_PLAYER_NAME, 6, 8, 1},
        {sys::KEYBOARD_KIND_TOWN_NAME_2, 6, 8, 1},    {sys::KEYBOARD_KIND_BIRTHDAY, 32, 32, 1},
        {sys::KEYBOARD_KIND_DREAM_ADDRESS, 12, 12, 1},
    };
    const KindInfo* info = &infos[static_cast<u8>(GetArg())];
    sys::KeyboardParam* param = &sys::g_KeyboardParam;
    param->_unknown0x004 = info->keyboardButtons;
    param->_unknown0x115[0x11A - 0x115] = 0;
    param->_unknown0x115[0x11C - 0x115] = 1;
    param->acceptMode = ACCEPT_MODE_DEFAULT;
    param->flags = sys::KeyboardParam::FLAG_CHECK_TEXT;
    param->isNewlineAllowed = false;
    param->isFullWidthMask = false;
    if (GetRegionIndex() == REGION_INDEX_JAPAN || GetRegionIndex() == REGION_INDEX_KOREA) {
        param->maxLength = info->shortLength;
    } else {
        param->maxLength = info->length;
    }
    if (info->keyboardButtons == 1) {
        BsMenuMgr::Func6D32A0();
        g_Unknown98D508[0] = SYS_2D_UI_BUTTON_QUIT;
        g_Unknown98D508[1] = SYS_2D_UI_BUTTON_CONFIRM;
    }
    const u8 keyboardKind = info->keyboardKind;
    switch (keyboardKind) {
    case sys::KEYBOARD_KIND_BIRTHDAY:
        param->acceptMode = ACCEPT_MODE_BIRTHDAY;
        param->flags = 0;
        break;
    case sys::KEYBOARD_KIND_EXHIBIT_NAME:
        param->flags = 0;
        break;
    case sys::KEYBOARD_KIND_YOUR_NAME:
    case sys::KEYBOARD_KIND_TOWN_NAME:
    case sys::KEYBOARD_KIND_NICKNAME:
        param->flags |= sys::KeyboardParam::FLAG_CHECK_NUMBERS;
        break;
    case sys::KEYBOARD_KIND_CATCHPHRASE:
        param->flags |= sys::KeyboardParam::FLAG_CHECK_NUMBERS;
        break;
    case sys::KEYBOARD_KIND_DREAM_ADDRESS:
        param->acceptMode = ACCEPT_MODE_DREAM_ADDRESS;
        param->flags = 0;
        break;
    }
    sys::g_KeyboardKind = keyboardKind;

    // the text the keyboard starts with
    if (static_cast<u8>(GetArg()) != g_NameWindowKeptKind) {
        g_NameWindowText.clear();
        sys::g_pInitialText = NULL;
    }
    g_NameWindowKeptKind = KIND_NUM;
    switch (keyboardKind) {
    case sys::KEYBOARD_KIND_NICKNAME:
    case sys::KEYBOARD_KIND_CATCHPHRASE:
    case sys::KEYBOARD_KIND_GREETING:
        sys::g_pInitialText = const_cast<wchar_t*>(g_NameWindowText.getCString());
        break;
    case sys::KEYBOARD_KIND_EXHIBIT_NAME:
        CopyExhibitName();
        sys::g_pInitialText = const_cast<wchar_t*>(g_NameWindowText.getCString());
        break;
    }
    sys::g_pTextBuffer = const_cast<wchar_t*>(g_NameWindowText.getCString());
    sys::g_IsBufferOwned = false;
    m_pKeyboard = static_cast<BsSkb*>(ProcMgr::Create(PROC_BS_SKB, 0, PROC_TYPE_BASE));
    m_UpdateFunc = &BsNameWindow::UpdateStart;
}

// 0x001FE86C (name is ours)
void BsNameWindow::UpdateEnd()
{
    if (BsSkb::s_pInstance == NULL) {
        m_pKeyboard = NULL;
        m_IsDone = true;
    }
}

// 0x001FE894 (name is ours)
void BsNameWindow::UpdateInput()
{
    if (!sys::g_IsFinished) {
        return;
    }
    switch (static_cast<u8>(GetArg())) {
    case KIND_YOUR_NAME: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO) < 4) {
            const script::WordCPtrSv name(GetText(), PLAYER_NAME_SIZE);
            script::WordPtrSv word(reinterpret_cast<char16*>(player->playerInfo.playerData.playerName), PLAYER_NAME_SIZE);
            static_cast<script::IWord&>(word).Copy(name);
        }
        break;
    }
    case KIND_TOWN_NAME: {
        const s32 region = GetRegion();
        SvTownId town;
        MakeNewTownId(&town, GetText(), region);
        AssignTownId(&GetGardenData()->townData.townData1, &town);
        SvPlayer* player = SvGetCurrentPlayer();
        if (SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO) < 4) {
            AssignTownId(&player->playerInfo.townData, &town);
        }
        break;
    }
    case KIND_EXHIBIT_NAME:
        // (quit: the name before again)
        if (BsMenuMgr::s_Result == RESULT_CANCEL) {
            CopyExhibitName();
        }
        break;
    case KIND_BIRTHDAY:
        if (BsMenuMgr::s_Result == RESULT_OK && g_NameWindowText.isEmpty()) {
            BsMenuMgr::s_Result = RESULT_CANCEL;
        }
        break;
    case KIND_DREAM_ADDRESS:
        if (BsMenuMgr::s_Result == RESULT_OK) {
            sead::FixedSafeString<33> text;
            text.copyFromWideChar(g_NameWindowText);
            u64 address = 0;
            sead::StringUtil::tryParseU64(&address, text, sead::StringUtil::BASE_16);
            BsMenuMgr::s_InputAddress = address;
        }
        break;
    }
    m_pKeyboard->OnClose();
    m_UpdateFunc = &BsNameWindow::UpdateEnd;
}

// 0x001FEC4C
BsNameWindow::BsNameWindow() : m_UpdateFunc(NULL), m_IsDone(false), m_pKeyboard(NULL)
{
}

// 0x001FECB0 slot 0x00
// 0x001FEC80 (deleting dtor)
BsNameWindow::~BsNameWindow()
{
    s_pInstance = NULL;
    g_NameWindowStopCount = 0;
}
