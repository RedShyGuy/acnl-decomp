#include "Other/dSimpleCommentWindow.h"

#include "Other/dFormatBuffer.h"
#include "script/dIWord.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "sead/seadSafeStringBase.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "Sound/dSoundLabel.h"

// (in the original these functions are in the file of Passport: they use its literal pool)

namespace {
// the layer of the layout
const u8 COMMENT_LAYER = 134;
} // namespace

// 0x00954F08
const char* SimpleCommentWindow::s_pLayoutName = "key16_cmnt";

// 0x002FE2C4 (name is ours)
bool SimpleCommentWindow::SetComment(const script::IWord* comment, bool isOwn)
{
    script::IWord* text = &m_Comment;
    text->Copy(*comment);
    if (isOwn) {
        m_Node.m_IsActive = true;
        m_IsTextChecked = true;
        if (text->IsEmpty()) {
            script::WordFix<33> word;
            script::UiMgr::s_pInstance->Begin(NULL);
            script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_PASSPORT_INSERT_COMMENT, 0);
            script::UiMgr::s_pInstance->End();
            m_Render.SetText(&word);
            m_Render.CommitText();
        } else {
            m_Render.SetText(text);
            m_Render.CommitText();
            return true;
        }
    } else {
        m_Node.m_IsActive = false;
        if (text->IsEmpty()) {
            return false;
        }
        m_IsTextChecked = false;
        m_TextCheck.Start(text);
    }
    return true;
}

// 0x002FE530 slot 0x2C
void SimpleCommentWindow::SetupExtra(const InitArg& arg)
{
    ButtonActionControl::PrefixedDescription desc = {{NULL, NULL, NULL, NULL, NULL, NULL, NULL, 11, NULL}, NULL};
    desc.desc.resAcc = arg.reader;
    desc.desc.layout = &m_Layout;
    desc.animNamePrefix = s_pLayoutName;
    m_Control.Initialize(desc);
    m_Control.SetCursor(false);
    m_Control.m_Flags |= ButtonActionControl::DISABLED;
    m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, 0.0f), 0, 0, NULL};
    info.pane = m_Layout.FindPane("B_cmnt_00");
    info.group = m_Layout.FindGroup("G_btn_00");
    info.index = 0;
    info.cursorCallback = NULL;
    m_Node.Initialize(info);
    m_Node.m_SeOk = SE_SYS_DECIDE_S;
    m_Node.m_OkSoundEnabled = true;
    m_Node.m_Se = SE_SYS_PRF_COMMENT_ACTIVE;
    m_Node.m_SoundEnabled = true;
    m_Node.m_SoundMode = true;
    m_Control.AddNode(&m_Node, true);
}

// 0x002FE984 slot 0x28
void SimpleCommentWindow::Setup(const InitArg& arg)
{
    InOutWindow::Setup(arg);
    m_Layout.SetLayer(COMMENT_LAYER);
    g_FormatBuffer.format("%s_%s.bclan", arg.name, "fade_in");
    m_FadeInAnim.Initialize(g_FormatBuffer.getCString(), arg.reader);
    g_FormatBuffer.format("%s_%s.bclan", arg.name, "fade_out");
    m_FadeOutAnim.Initialize(g_FormatBuffer.getCString(), arg.reader);
    m_pFadeGroup = m_Layout.FindGroup("G_fade_00");
    m_Render.SetTextBoxes(m_Layout.FindTextBox("T_msg_00"), NULL);
    m_Node.m_IsActive = false;
}

// 0x002FEC4C slot 0x10
void SimpleCommentWindow::Update()
{
    m_Control.ButtonActionControl::Update();
    if (m_Control.m_pCurrent != NULL) {
        m_Layout.Animate();
    }
}

// 0x002FEC78 slot 0x18
bool SimpleCommentWindow::Finalize()
{
    const bool result = InOutWindow::Finalize();
    m_Control.ssys::st::List::Clear();
    m_Render.Clear();
    return result;
}

// 0x002FEE30 slot 0x00
// 0x002FECA0 (deleting dtor)
SimpleCommentWindow::~SimpleCommentWindow()
{
    // (only the members are destroyed)
}
