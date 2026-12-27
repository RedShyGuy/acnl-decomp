#include "Other/dCensusBG.h"

#include "ssys/ma/lyt/dArcResAccReader.h"

// 0x002B8030 slot 0x28
void CensusBG::Setup(const InitArg& arg)
{
    InOutWindow::Setup(arg);
    m_InOut.Initialize(reinterpret_cast<const InOutAnimation::Description&>(arg), &m_Layout);
}
