#include "Audio/bgm/dStageOpusTour.h"
#include "Audio/bgm/dBgmMgr.h"
#include "Audio/bgm/dBgmTrackMixer.h"

// 0x005867DC
void audio::bgm::StageOpusTour::Leave(stage::Name)
{
    GetFieldMusic()->StopIslandGame();
    GetTrackMixer()->RemoveMix(TrackMixer::MIX_UNKNOWN_37);
}

// 0x005867F8
void audio::bgm::StageOpusTour::SetupKeep(stage::Name stage)
{
    if (stage::IsKind(stage::KIND_INDOOR, stage)) {
        GetTrackMixer()->AddMix(TrackMixer::MIX_UNKNOWN_37);
    }
}

// 0x00586820
void audio::bgm::StageOpusTour::EnterKeep()
{
    GetTrackMixer()->RemoveMix(TrackMixer::MIX_UNKNOWN_37);
}

// 0x00586834
void audio::bgm::StageOpusTour::Update()
{
    if (GetTrackMixer()->IsMixActive(TrackMixer::MIX_UNKNOWN_21) &&
        !GetTrackMixer()->IsMixActive(TrackMixer::MIX_UNKNOWN_34)) {
        GetTrackMixer()->RemoveMix(TrackMixer::MIX_UNKNOWN_21);
    }
}

// 0x00586878
// 0x00586874 (deleting dtor)
audio::bgm::StageOpusTour::~StageOpusTour()
{
    // empty (in the original too)
}

// 0x0058B390
void audio::bgm::StageOpusTour::Setup(stage::Name)
{
    GetFieldMusic()->AddMix25();
}
