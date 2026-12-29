#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvSaveMemory.h"
#include "Sv/dSvNpc.h"

// The functions that update one checksum of the save data. They only branch to the checksum functions: in the
// original they were in a file of their own (armlink moved them in front of their callees and turned the branch
// into a nop, see docs/matching.md).

// 0x00119850 (name is ours)
void SvUpdateNpcDataChecksum()
{
    GetGardenPlus()->data.npcData.UpdateChecksum();
}

// 0x0071015C (name is ours)
void SvUpdateSharedUnk0Checksum()
{
    GetGardenPlus()->sharedData.unk_0x0.UpdateChecksum();
}

// 0x0071CD68 (name is ours)
void SvUpdateCensusChecksum()
{
    SvSharedData* shared = &GetGardenPlus()->sharedData;
    shared->playerStats.UpdateChecksum();
}

// 0x0071E660 (name is ours)
void SvUpdateMinigameDataChecksum()
{
    SvGetSaveMemoryChecked();
    GetGardenData()->minigameData.UpdateChecksum();
}

// 0x00720894 (name is ours)
void SvUpdateSharedUnk24Checksum()
{
    static_cast<SvSharedDataUnk24*>(SvGetSharedUnk24())->UpdateChecksum();
}

// 0x00720AE4 (name is ours)
void SvUpdateUnk52BB0Checksum()
{
    SvGetSaveMemoryChecked();
    GetGardenData()->unk_0x52BB0.UpdateChecksum();
}

// 0x0070FA8C (name is ours)
void SvUpdateSharedDataChecksums()
{
    GetGardenPlus()->sharedData.UpdateChecksums();
}
