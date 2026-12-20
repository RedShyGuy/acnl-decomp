// The parameter files of the game (names are ours).

#include "Ac/dAcFtr.h"
#include "Other/dDayHelpers2.h"
#include "env/dEnvironment.h"
#include "sead/seadFileDevice.h"
#include "sead/seadMainFileDevice.h"
#include "sead/seadNew.h"
#include "stage/stage_Api.h"

// 0x009535EC
ParameterFiles g_ParameterFiles;

// 0x00953C88
sead::Heap* g_pParameterFileHeap;

namespace {
// (inline) a file is loaded when it has neither data nor a device
DECOMP_ALWAYS_INLINE void LoadParameterFile(ParameterFiles::Index index, const char* path, s32 alignment)
{
    if (g_ParameterFiles.devices[index] != NULL || g_ParameterFiles.data[index] != NULL) {
        return;
    }
    g_ParameterFiles.devices[index] = new (g_pParameterFileHeap, 32) sead::MainFileDevice(g_pParameterFileHeap);
    if (g_ParameterFiles.devices[index] == NULL) {
        return;
    }
    sead::FileDevice::LoadArg arg;
    arg.heap = g_pParameterFileHeap;
    arg.bufferSizeAlignment = alignment;
    arg.path = path;
    g_ParameterFiles.data[index] = g_ParameterFiles.devices[index]->tryLoad(arg);
}
} // namespace

// 0x0061602C (name is ours)
void LoadParameterFiles()
{
    LoadParameterFile(ParameterFiles::FILE_ENVIRONMENT, "Environment/EnvironmentParameter.bin", 128);
    LoadParameterFile(ParameterFiles::FILE_LAMP_COLOR, "Environment/LampColor.bin", 4);
    LoadParameterFile(ParameterFiles::FILE_FIREWORKS_COLOR, "Environment/FireworksColor.bin", 4);
    LoadParameterFile(ParameterFiles::FILE_BADGE, "Badge/BadgeParameter.bin", 4);
    LoadParameterFile(ParameterFiles::FILE_TOUR_MEDAL, "Tour/TourMedalTbl.bin", 4);
    LoadParameterFile(ParameterFiles::FILE_TOUR_DETAIL, "Tour/TourDetailTbl.bin", 4);
    LoadParameterFile(ParameterFiles::FILE_SPOT_LIGHT_COLOR, "Club444/SpotLightColorTbl.bin", 4);
    LoadParameterFile(ParameterFiles::FILE_SPOT_LIGHT_PATTERN, "Club444/SpotLightColorPaternTbl.bin", 4);
}

// 0x0061638C (name is ours)
const TourMedalFile* GetTourMedalFile()
{
    return reinterpret_cast<const TourMedalFile*>(g_ParameterFiles.data[ParameterFiles::FILE_TOUR_MEDAL]);
}

// 0x0061639C (name is ours)
const TourDetailFile* GetTourDetailFile()
{
    return reinterpret_cast<const TourDetailFile*>(g_ParameterFiles.data[ParameterFiles::FILE_TOUR_DETAIL]);
}

// 0x006163AC (name is ours)
const BadgeParameterFile* GetBadgeParameterFile()
{
    return reinterpret_cast<const BadgeParameterFile*>(g_ParameterFiles.data[ParameterFiles::FILE_BADGE]);
}

// 0x006163BC (name is ours)
const void* GetSpotLightColorFile()
{
    return g_ParameterFiles.data[ParameterFiles::FILE_SPOT_LIGHT_COLOR];
}

// 0x006163CC (name is ours)
const env::LampColorFile* GetLampColorFile()
{
    return reinterpret_cast<const env::LampColorFile*>(g_ParameterFiles.data[ParameterFiles::FILE_LAMP_COLOR]);
}

// 0x006163DC (name is ours)
const env::ParameterFile* GetParameterFile()
{
    return reinterpret_cast<const env::ParameterFile*>(g_ParameterFiles.data[ParameterFiles::FILE_ENVIRONMENT]);
}

// 0x006163EC (name is ours)
const void* GetSpotLightPatternFile()
{
    return g_ParameterFiles.data[ParameterFiles::FILE_SPOT_LIGHT_PATTERN];
}

// 0x006163FC (name is ours)
const env::FlashColorFile* GetFlashColorFile()
{
    return reinterpret_cast<const env::FlashColorFile*>(g_ParameterFiles.data[ParameterFiles::FILE_FIREWORKS_COLOR]);
}
