#include "Ac/dAcPlayer.h"
#include "ftr/dFtrApi.h"

// The beds and chairs of the player: each function passes the request on to the furniture API (the linker put most of
// them directly in front of their target).

// 0x004E2104 (name is ours)
ftr::SeatPermission AcPlayer::GetBedLiedownPermission()
{
    return ftr::GetBedLiedownPermission();
}

// 0x004E2118 (name is ours)
ftr::SeatPermission AcPlayer::GetBedTurnPermission()
{
    return ftr::GetBedTurnPermission();
}

// 0x004E2B58 (name is ours)
ftr::SeatPermission AcPlayer::GetBedStandupPermission()
{
    return ftr::GetBedStandupPermission();
}

// 0x004E3C78 (name is ours)
ftr::SeatPermission AcPlayer::GetChairSitdownPermission()
{
    return ftr::GetChairSitdownPermission();
}

// 0x004E3DF0 (name is ours)
ftr::SeatPermission AcPlayer::GetChairStandupPermission()
{
    return ftr::GetChairStandupPermission();
}

// 0x004E3C8C (name is ours)
void AcPlayer::ReleaseBed()
{
    ftr::ReleaseBed();
}

// 0x004E4714 (name is ours)
void AcPlayer::ReleaseChair()
{
    ftr::ReleaseChair();
}

// 0x004E3CE4 (name is ours)
void AcPlayer::RequestBedTurn(const ssys::ma::Vec3* position)
{
    ftr::RequestBedTurn(position);
}

// 0x004E3F98 (name is ours)
void AcPlayer::RequestBedStandup(const ssys::ma::Vec3* position)
{
    ftr::RequestBedStandup(position);
}

// 0x004E5140 (name is ours)
void AcPlayer::RequestChairStandup(const ssys::ma::Vec3* position)
{
    ftr::RequestChairStandup(position);
}

// 0x007666CC (name is ours)
void AcPlayer::RequestChairSitdown(const ssys::ma::Vec3* position)
{
    ftr::RequestSeat(position);
}

// 0x004E5B2C (name is ours)
s32 AcPlayer::CheckStandupFront(const ssys::ma::Vec3* position, math::Angle16 angle)
{
    return ftr::CheckStandupFront(position, angle);
}
