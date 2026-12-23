#pragma once

#include "decomp.h"
#include "lyt/dTextAreaEx.h"
#include "script/dRenderGarden.h"
#include "script/dWordPtr.h"

struct SvBulletinBoardMessage;
namespace sys {
class LineManager;
} // namespace sys
namespace nw {
namespace lyt {
class TextBox;
} // namespace lyt
} // namespace nw

namespace lyt {
// (game code, not decompiled; names are ours) the text of a message of the bulletin board split into the lines of
// its text boxes
class BoardMessageText
{
public:
    BoardMessageText(); // 0x001AF020
    ~BoardMessageText(); // 0x001AF198
    void Format(void* message, nw::lyt::TextBox** textBoxes, s32 lineNum, s32 lineNum2, bool isEditing); // 0x001AECF4
    // the word of a line (index beyond LINE_NUM: the first line)
    script::IWord* GetLine(s32 index); // 0x0070BCF4

    // the six text lines, the footer, the date and the two page numbers (as in TextAreaBoard::m_Lines; the constructor
    // points each word at its buffer)
    static const u32 LINE_NUM = 10;
    /* 0x000 */ script::WordPtr m_Lines[LINE_NUM];
    /* 0x078 */ char16 m_TextBuffers[6][53];
    /* 0x2F4 */ char16 m_FooterBuffer[72];
    /* 0x384 */ char16 m_SmallBuffers[3][52];
};
ASSERT_SIZE(BoardMessageText, 0x4BC);
// (game code, not decompiled) the number of messages of the board (the text of a message: SvBulletinBoardMessage::GetMessage)
s32 Func118B88(const SvBulletinBoardMessage* messages); // 0x00118B88 (Thumb)

// The text area of the bulletin board (board_paper_B): the edited text in T_edit_00 scrolls line by line (a "page" is
// a line) in N_set, the other lines of the message are shown in the boxes of s_TextBoxNames (only the class name is
// from the RTTI; all other names are ours).
// RTTI N3lyt13TextAreaBoardE @ 0x008D0F28
// vtable 0x00904340 (vptr 0x00904348), offset_to_top 0, 25 entries
class TextAreaBoard : public ::lyt::TextAreaEx
{
public:
    // the boxes: six lines, the footer, the date and the two page numbers
    static const s32 TEXT_BOX_NUM = 10;
    static const s32 LINE_NUM = 6;

    // (inline)
    TextAreaBoard(u32 unknown, s32 priority, sead::Heap* heap)
        : TextAreaEx(unknown, priority, heap), m_LineWidth(0.0f), m_pMessage(NULL), m_LineText0(56),
          m_LineText1(56), m_LineText2(56), m_LineText3(56), m_LineText4(56), m_LineText5(56), m_FooterText(56), m_DateText(11),
          m_PageLeftText(3), m_PageRightText(3)
    {
    }
    virtual ~TextAreaBoard(); // 0x00506BCC slot 0x00
    // 0x00506B48 slot 0x04 (deleting dtor)
    void Calc(bool isAnimate); // 0x00505D50 slot 0x08
    void Setup(ssys::ma::lyt::ArcResAccReader* arcReader, ssys::ma::lyt::ArcResAccReader* decorArcReader); // 0x005059B0 slot 0x10
    bool GetIndexAtPosition(s32* index, const nn::math::VEC2* pos); // 0x0050569C slot 0x14
    const char* GetLayoutName() { return "board_paper_B"; } // 0x007478B8 slot 0x1C
    // the first line at the top / at most the fifth
    void vf_0x44(); // 0x0050526C slot 0x44
    void vf_0x48(); // 0x0050554C slot 0x48
    // isShown: the text is stored in the message and the lines are formatted again; the line boxes are shown or not
    void vf_0x58(bool isShown, bool isEditing); // 0x005055BC slot 0x58

    // the line boxes of the layout
    void SetupTextBoxes(); // 0x005050BC
    // the message into the lines of the boxes
    void FormatLines(bool isEditing); // 0x005052DC
    // the first line follows the cursor and the page follows the first line
    void ScrollToCursorPage(); // 0x00505894
    // the typed text into the message
    void StoreText(); // 0x00506AA8
    // (inline) line feeds are allowed until the last line is reached
    void UpdateNewlineAllowed(sys::LineManager* lines, s32 cursor);

    static const char* s_TextBoxNames[TEXT_BOX_NUM];

    f32 m_LineWidth;                                  // 0x74C the width of the line boxes
    SvBulletinBoardMessage* m_pMessage;               // 0x750
    BoardMessageText m_Text;                          // 0x754
    nw::lyt::TextBox* m_pTextBoxes[TEXT_BOX_NUM];     // 0xC10
    // the texts of the text boxes (single members: the original constructs and destroys each one by itself)
    script::RenderGarden m_LineText0;              // 0xC38 T_Hnbn_00
    script::RenderGarden m_LineText1;              // 0xCFC T_Hnbn_01
    script::RenderGarden m_LineText2;              // 0xDC0 T_Hnbn_02
    script::RenderGarden m_LineText3;              // 0xE84 T_Hnbn_03
    script::RenderGarden m_LineText4;              // 0xF48 T_Hnbn_04
    script::RenderGarden m_LineText5;              // 0x100C T_Hnbn_05
    script::RenderGarden m_FooterText;             // 0x10D0 T_Footer_00
    script::RenderGarden m_DateText;               // 0x1194 T_date_00
    script::RenderGarden m_PageLeftText;           // 0x1258 T_page_L_00
    script::RenderGarden m_PageRightText;          // 0x131C T_page_R_00
};
ASSERT_OFFSET(TextAreaBoard, m_Text, 0x754);
ASSERT_OFFSET(TextAreaBoard, m_pTextBoxes, 0xC10);
ASSERT_SIZE(TextAreaBoard, 0x13E0);
} // namespace lyt
