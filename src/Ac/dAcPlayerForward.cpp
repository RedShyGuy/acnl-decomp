#include "Ac/dAcPlayer.h"

#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsShowMgr.h"
#include "fgobj/dPlace.h"

// The methods of the player that only pass on to the model, the field objects or a manager. armlink put each of them in
// front of its target (--tailreorder: the tail call became a nop), so their addresses say nothing about this file; the
// original calls them from the other files of AcPlayer and never inlines them.

// 0x001AC014 (name is ours)
void AcPlayer::ClearRootTranslation()
{
    m_Model.ClearRootTranslation();
}

// 0x001AC134 (name is ours)
void AcPlayer::ClearRootRotation()
{
    m_Model.ClearRootRotation();
}

// 0x00597744 (name is ours)
s32 AcPlayer::RequestThrow(const SvFgName* item)
{
    return fgobj::RequestThrow(item);
}

// 0x005980B0 (name is ours)
void AcPlayer::PlaceHole(s32 x, s32 z)
{
    fgobj::PlaceHole(x, z);
}

// 0x0059826C (name is ours)
void AcPlayer::StartPlaceActionAt(s32 x, s32 z)
{
    fgobj::StartPlaceActionAt(x, z);
}

// 0x0059A888 (name is ours)
void AcPlayer::StartBuryAction(s32 x, s32 z)
{
    fgobj::StartBuryAction(x, z);
}

// 0x006D51A8 (name is ours)
bool AcPlayer::IsMenuIdle()
{
    return BsMenuMgr::IsIdle();
}

// 0x006DA544 (name is ours)
void AcPlayer::HideShow()
{
    BsShowMgr::Hide(m_PlayerNo);
}

// 0x006DA5C8 (name is ours)
bool AcPlayer::IsShowState3()
{
    return BsShowMgr::IsShowState3(m_PlayerNo);
}

// 0x001CF470 (name is ours, after the function it falls into)
// (in the original only `add r0, r0, #0x1B4` followed by a nop that falls into PlayerModel::PlayToolBankAnim)
bool AcPlayer::PlayToolBankAnim(u16 id, s32 playMode, f32 frame, f32 speed, f32 morphFrames)
{
    return m_Model.PlayToolBankAnim(id, playMode, frame, speed, morphFrames);
}
