#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "lyt/dTextAreaMail.h"
#include "Other/dExplainWindow.h"
#include "script/dRenderGarden.h"
#include "script/dWordFix.h"

namespace script {
class IWord;
} // namespace script

// The window of the comment of the passport (key16_cmnt of Layout/Key/key16.arc): the comment text with a button. The
// comment of another player is shown only after the check of its words (lyt::TextCheck). Defined in the file of Passport.
// Class name from the RTTI, all other names are ours.
// RTTI 19SimpleCommentWindow @ 0x008CCA74
// vtable 0x008F5334 (vptr 0x008F533C), offset_to_top 0, 13 entries
class SimpleCommentWindow : public ::ExplainWindow
{
public:
    // (inline in Passport)
    SimpleCommentWindow() : m_Render(33), m_IsTextChecked(true) {}
    // 0x002FECA0 (deleting dtor)
    ~SimpleCommentWindow() override; // 0x002FEE30 slot 0x00
    void Update() override; // 0x002FEC4C slot 0x10
    bool Finalize() override; // 0x002FEC78 slot 0x18
    void Setup(const InitArg& arg) override; // 0x002FE984 slot 0x28
    void SetupExtra(const InitArg& arg) override; // 0x002FE530 slot 0x2C

    // the comment (isOwn: shown at once, an empty one as SYS_2D_UI_PASSPORT_NO_COMMENT, and the button is active; else
    // only after the check of its words; false: there is no comment to show)
    bool SetComment(const script::IWord* comment, bool isOwn); // 0x002FE2C4

    // the name of the layout (Passport)
    static const char* s_pLayoutName; // 0x00954F08

    ButtonActionNode m_Node;                   // 0x204 B_cmnt_00
    ButtonActionControl m_Control;             // 0x2E4
    script::RenderGarden m_Render;             // 0x3C8 T_cmnt_00?
    lyt::TextCheck m_TextCheck;                // 0x48C
    script::WordFix<33> m_Comment;             // 0x49C
    bool m_IsTextChecked;                      // 0x4F8 the text is shown
};
ASSERT_OFFSET(SimpleCommentWindow, m_Node, 0x204);
ASSERT_OFFSET(SimpleCommentWindow, m_Control, 0x2E4);
ASSERT_OFFSET(SimpleCommentWindow, m_Render, 0x3C8);
ASSERT_OFFSET(SimpleCommentWindow, m_TextCheck, 0x48C);
ASSERT_OFFSET(SimpleCommentWindow, m_Comment, 0x49C);
ASSERT_OFFSET(SimpleCommentWindow, m_IsTextChecked, 0x4F8);
ASSERT_SIZE(SimpleCommentWindow, 0x4FC);
