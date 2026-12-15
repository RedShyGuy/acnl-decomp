#include "Ac/dAcInsectCommon.h"
#include "Ac/dAcInsectFieldBase.h"
#include "Bs/dBsShowMgr.h"
#include "netgame/netgame_Api.h"

// ctor address unknown
AcInsectFieldBase::AcInsectFieldBase()
{
}

// 0x002C41A8 slot 0x00 | slot vf_0x00 of oml::framework::Process
AcInsectFieldBase::~AcInsectFieldBase()
{
}

// 0x002C2E7C slot 0x20 | slot vf_0x20 of oml::framework::Process
bool AcInsectFieldBase::CanCalc() const
{
}

// 0x002C335C slot 0x28 | slot vf_0x28 of oml::framework::Process
void AcInsectFieldBase::HandleCalcResult(oml::framework::Result)
{
}

// 0x002C40EC slot 0x2C | slot vf_0x2C of oml::framework::Process
bool AcInsectFieldBase::CanDraw() const
{
}

// 0x002D5EF0 slot 0x4C | virtual slot, introduced by AcObjectBase
void AcInsectFieldBase::vf_0x4C()
{
}

// 0x002C3F48 slot 0x64 | virtual slot, introduced by AcObjectBase
void AcInsectFieldBase::vf_0x64()
{
}

// 0x002AC8E8 slot 0x68 | virtual slot, introduced by AcObjectBase
void AcInsectFieldBase::vf_0x68()
{
}

// 0x002C4118 slot 0x78 | virtual slot, introduced by AcObjectBase
void AcInsectFieldBase::vf_0x78()
{
}

// 0x002C341C slot 0x7C | virtual slot, introduced by AcObjectBase
void AcInsectFieldBase::vf_0x7C()
{
}

// 0x002C3E4C slot 0x80 | virtual slot, introduced by AcObjectBase
void AcInsectFieldBase::vf_0x80()
{
}

// 0x0071F89C slot 0x84 | virtual slot, introduced by AcObjectBase
void AcInsectFieldBase::vf_0x84()
{
}

// 0x002C3CE4 slot 0x88 | virtual slot, introduced by AcObjectBase
void AcInsectFieldBase::vf_0x88()
{
}

// 0x0071F7CC slot 0x90 | virtual slot, introduced by AcInsectCommon
void AcInsectFieldBase::vf_0x90()
{
}

// 0x002C3070 slot 0x98 | virtual slot, introduced by AcInsectCommon
void AcInsectFieldBase::vf_0x98()
{
}

// 0x002C3284 slot 0x9C | virtual slot, introduced by AcInsectCommon
void AcInsectFieldBase::vf_0x9C()
{
}

// 0x002C4114 slot 0xA0 | virtual slot, introduced by AcInsectFieldBase
void AcInsectFieldBase::vf_0xA0()
{
}

// 0x00521750 slot 0xA4 | virtual slot, introduced by AcInsectFieldBase
void AcInsectFieldBase::vf_0xA4()
{
}

// 0x002C2F3C slot 0xA8 | virtual slot, introduced by AcInsectFieldBase
void AcInsectFieldBase::vf_0xA8()
{
}

// 0x002C3DE4 slot 0xAC | virtual slot, introduced by AcInsectFieldBase
void AcInsectFieldBase::vf_0xAC()
{
}

// 0x002C3F44 slot 0xB0 | virtual slot, introduced by AcInsectFieldBase
void AcInsectFieldBase::vf_0xB0(const nn::math::VEC3*, u8)
{
}

// 0x002C3A8C slot 0xB4 | virtual slot, introduced by AcInsectFieldBase
u32 AcInsectFieldBase::vf_0xB4()
{
}

// 0x002C3B1C slot 0xB8 | virtual slot, introduced by AcInsectFieldBase
bool AcInsectFieldBase::vf_0xB8()
{
}

// 0x002C3F14 slot 0xBC | virtual slot, introduced by AcInsectFieldBase
void AcInsectFieldBase::vf_0xBC()
{
}

// 0x002C3340 slot 0xC0 | virtual slot, introduced by AcInsectFieldBase
void AcInsectFieldBase::vf_0xC0()
{
}

// 0x002C3C10 slot 0xC4 | virtual slot, introduced by AcInsectFieldBase
void AcInsectFieldBase::vf_0xC4()
{
}

// 0x002C3758 slot 0xC8 | virtual slot, introduced by AcInsectFieldBase
void AcInsectFieldBase::vf_0xC8()
{
}

// 0x002C3F3C slot 0xCC | virtual slot, introduced by AcInsectFieldBase
void AcInsectFieldBase::vf_0xCC()
{
}

// 0x002C3280 slot 0xD0 | virtual slot, introduced by AcInsectFieldBase
void AcInsectFieldBase::vf_0xD0()
{
}

// 0x002C3320 slot 0xD4 | virtual slot, introduced by AcInsectFieldBase
void AcInsectFieldBase::vf_0xD4()
{
}

// 0x002C3A98 slot 0xD8 | virtual slot, introduced by AcInsectFieldBase
void AcInsectFieldBase::vf_0xD8()
{
}

// 0x002C3A94 slot 0xDC | virtual slot, introduced by AcInsectFieldBase
void AcInsectFieldBase::vf_0xDC()
{
}

// 0x002C2F40 (name is ours)
SvFgName InsectCatcher::GetItem() const
{
    if (pInsect != NULL) {
        return pInsect->GetItem();
    }
    return SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY));
}

// 0x002C2F64 (name is ours)
void InsectCatcher::Catch(AcInsectFieldBase* insect, bool checkState)
{
    if (insect == NULL) {
        return;
    }
    if (checkState) {
        const u32 state = insect->vf_0x8C();
        if (state == 1 || state == 3 || state == 4) {
            return;
        }
    }
    if (pInsect != NULL || insect->m_pCatcher != NULL) {
        return;
    }
    insect->m_pCatcher = this;
    pInsect = insect;
    if (insect->m_ShowState == 0) {
        insect->m_ShowState = 1;
        insect->m_Unknown1C9 = 0;
        insect->vf_0xAC();
    }
    if (!netgame::IsMultiPlayer()) {
        insect->m_ShowState = 2;
        insect->m_Unknown1C9 = 0;
        insect->vf_0xAC();
    }
    BsShowMgr::RequestInsect(1, insect->m_Serial);
}

// 0x002C3030 (name is ours)
u8 InsectCatcher::GetShowStep() const
{
    if (pInsect == NULL || pInsect->m_IsStopped) {
        return BsShowMgr::InsectPacket::STEP_REFUSE;
    }
    return BsShowMgr::GetInsectStep(1, pInsect->m_Serial);
}

// 0x002C40CC (name is ours)
AcInsectFieldBase::Link::~Link()
{
    if (pInsect != NULL) {
        pInsect->LeaveLink(this);
    }
}
