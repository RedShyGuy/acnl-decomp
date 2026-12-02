#include "Other/dCensusBG.h"

#include "ssys/ma/lyt/dArcResAccReader.h"

// 0x002B8030 slot 0x28
void CensusBG::Setup(const InitArg& arg)
{
    InOutWindow::Setup(arg);
    m_InOut.Initialize(reinterpret_cast<const InOutAnimation::Description&>(arg), &m_Layout);
}

// 0x006A375C slot 0x00
// 0x006A3738 (deleting dtor)
CensusBG::~CensusBG()
{
    // (only the members are destroyed)
}
