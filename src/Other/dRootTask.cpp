#include "sead/seadFramework.h"
#include "sead/seadTaskBase_CreateArg.h"
#include "sead/seadTaskClassID.h"
#include "sead/seadTaskMgr.h"
#include "sead/seadUlcdTask.h"
#include "Other/dRootTask.h"
#include "Other/dSystemTask.h"

// ctor address unknown
RootTask::RootTask(const sead::TaskConstructArg& arg, const char* name) : sead::UlcdTask(arg, name)
{
}

// 0x006B26C0 slot 0x00 | slot vf_0x00 of sead::IDisposer
RootTask::~RootTask()
{
}

// 0x006B2660 slot 0x28 | slot vf_0x28 of sead::TaskBase
void RootTask::prepare()
{
    sead::Framework::CreateSystemTaskArg arg;
    m_Parameter.field_0x04 = 0x32000;
    arg.field_0x00 = reinterpret_cast<u32>(&m_Parameter);
    mTaskMgr->mParentFramework->createSystemTasks(this, arg);
    m_IsPrepared = 1;
}

// 0x006B2604 slot 0x30 | slot vf_0x30 of sead::TaskBase
void RootTask::enter()
{
    sead::TaskBase::CreateArg arg((sead::TaskClassID(&sead::TaskFactory<SystemTask>)));
    arg.parent = this;
    arg.createdTask = &m_pSystemTask;
    createTaskSync(arg);
    adjustHeapAll();
    m_IsEntered = 1;
}

// 0x006B2600 slot 0x58 | virtual slot, introduced by sead::DualScreenTask
void RootTask::calc()
{
}
