#include "Sv/dSvStep.h"
#include "Bs/dBsPartsSaveMgr.h"
#include "Sv/dSvBestFriendList.h"
#include "sead/seadNew.h"

// 0x001E5DA4 (name is ours)
void PrepareNetSaveRequest(SvStepInner* request)
{
    request->Reset();
    request->m_Flags = SvStepInner::FLAG_SAVE_FRIENDS | (3 << 11);
}

// 0x001E5DCC (name is ours)
bool OnSaveAllLoaded()
{
    Func5D05BC();
    return true;
}

// 0x001E5DDC (name is ours)
void DiscardBestFriendData(SvStepInner* request)
{
    (void)request;
    if (BsPartsSaveMgr<SvBestFriendList>::s_HasData) {
        delete BsPartsSaveMgr<SvBestFriendList>::s_pData;
        BsPartsSaveMgr<SvBestFriendList>::s_pData = NULL;
        BsPartsSaveMgr<SvBestFriendList>::s_SaveNo = 4;
        BsPartsSaveMgr<SvBestFriendList>::s_HasData = false;
    }
}
