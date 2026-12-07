#include "Bs/dBsObjCheckMgr.h"

// 0x00951308 (name is ours)
BsObjCheckMgr* BsObjCheckMgr::s_pInstance;

// 0x00225B98
oml::framework::Result BsObjCheckMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00225BA0
oml::framework::Result BsObjCheckMgr::Initialize()
{
    m_World.Clear();
    m_World.m_pCallback = CheckBodies;
    s_pInstance = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00225BD4
oml::framework::Result BsObjCheckMgr::Calc()
{
    m_World.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00225BE8
oml::framework::Result BsObjCheckMgr::Finalize()
{
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00225C00
BsObjCheckMgr::BsObjCheckMgr()
{
    // (only the members are constructed)
}

// 0x00225C44
// 0x00225C20 (deleting dtor)
BsObjCheckMgr::~BsObjCheckMgr()
{
    // (only the members are destroyed)
}
