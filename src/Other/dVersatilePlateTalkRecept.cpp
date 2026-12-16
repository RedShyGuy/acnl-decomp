#include "Other/dVersatilePlateTalkRecept.h"

// 0x0033EF4C
VersatilePlateTalkRecept::VersatilePlateTalkRecept(DemoActor* actor) : ObjTalkRecept(actor), m_Number(0)
{
}

// 0x0033EFF4 slot 0x00
// 0x0033EFD0 (deleting dtor)
// 0x00773DC8 (thunk)
// 0x00773DA4 (deleting thunk)
VersatilePlateTalkRecept::~VersatilePlateTalkRecept()
{
    // (only the members are destroyed)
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
