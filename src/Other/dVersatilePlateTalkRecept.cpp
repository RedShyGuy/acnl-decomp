#include "Other/dVersatilePlateTalkRecept.h"

// 0x0033EF4C
VersatilePlateTalkRecept::VersatilePlateTalkRecept(DemoActor* actor) : ObjTalkRecept(actor), m_Number(0)
{
}

// 0x0033EEE8 slot 0x104
void VersatilePlateTalkRecept::SetupTalk()
{
    if (!m_File.isEmpty()) {
        SetFile(m_File.getCString());
        if (m_pActor != NULL) {
            SetNumberText(m_Number);
        }
    }
}
