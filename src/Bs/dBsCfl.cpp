#include "Bs/dBsCfl.h"
#include "cfl/dCfl.h"

// 0x0057C8AC slot 0x30
oml::framework::Result BsCfl::Draw()
{
    cfl::AddToScene();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0057C8BC slot 0x0C
oml::framework::Result BsCfl::Initialize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x0057C8C4 slot 0x24
oml::framework::Result BsCfl::Calc()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x0057C8CC slot 0x18
oml::framework::Result BsCfl::Finalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x0057C8D4
BsCfl::BsCfl()
{
    // (only the base is constructed)
}

// 0x0057C8FC slot 0x00
// 0x0057C8EC (deleting dtor)
BsCfl::~BsCfl()
{
    // (only the base is destroyed)
}
