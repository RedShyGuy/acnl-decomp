#include "Ac/dAcPlayer_ToolFunctor.h"

// 0x0064D9A4 slot 0x00
// 0x0064D9A0 (deleting dtor)
AcPlayer::ToolFunctor::~ToolFunctor()
{
    // empty (in the original too)
}

// 0x0064D900 slot 0x08
void AcPlayer::ToolFunctor::Invoke(ObjcBody* body)
{
    if (m_HitGroup != 0)
    {
        return;
    }
    u32 value = body->m_Unknown34;
    u32 group = body->m_Group;
    u32 unknown3C = body->m_Unknown3C;
    if ((group & GROUP_1) != 0)
    {
        if (m_PlayerNo != value)
        {
            m_HitGroup = GROUP_1;
            m_HitValue = value;
        }
    }
    else if ((group & GROUP_2) != 0)
    {
        m_HitGroup = GROUP_2;
        m_HitValue = value;
    }
    else if ((group & GROUP_400) != 0)
    {
        m_HitGroup = GROUP_400;
        m_HitValue = value;
    }
    else if (unknown3C != 0)
    {
        m_HitGroup = group;
        m_HitValue = value;
    }
}
