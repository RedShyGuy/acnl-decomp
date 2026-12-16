#include "Ac/dAcSimpleTalk.h"
#include "Ac/dAcArtPlate.h"
#include "Ac/dAcFossilPartsPlate.h"
#include "Ac/dAcFossilSinglePlate.h"
#include "Npc/dNpcHousePlateTalkRecept.h"
#include "Npc/dNpcWanderTalkRecept.h"
#include "Other/dArtPlateTalkRecept.h"
#include "Other/dBoardRecept.h"
#include "Other/dBrochureTalkRecept.h"
#include "Other/dDonationBoxTalkRecept.h"
#include "Other/dFossilPartsPlateTalkRecept.h"
#include "Other/dFossilSinglePlateTalkRecept.h"
#include "Other/dIslandHutPlateTalkRecept.h"
#include "Other/dMuseumListRecept.h"
#include "Other/dPosterTalkRecept.h"
#include "Other/dRecycleSignTalkRecept.h"
#include "Other/dRentalHaniwaTalkRecept.h"
#include "Other/dScreenRecept.h"
#include "Other/dServeTimeRecept.h"
#include "Other/dSignRecept.h"
#include "Other/dVersatileFlowTalkRecept.h"
#include "Other/dVersatilePlateTalkRecept.h"
#include "Photo/dPhotoBoxRecept.h"

// The instances of AcSimpleTalk (one copy of the destructors and of GetActorIndex per talk) and the factories of the
// objects without a class of their own (Process::Create; the talks of the modules come from their inline constructors
// or the import thunks of their constructors).

// 0x001F7BC4 slot 0x00
// 0x001F7BA0 (deleting dtor)
template AcSimpleTalk<SignRecept>::~AcSimpleTalk();
// 0x00826C30 slot 0x90
template u16 AcSimpleTalk<SignRecept>::GetActorIndex();
// 0x007ECE1C
template oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<SignRecept> >();

// 0x001F7C08 slot 0x00
// 0x001F7BE4 (deleting dtor)
template AcSimpleTalk<BoardRecept>::~AcSimpleTalk();
// 0x00826C40 slot 0x90
template u16 AcSimpleTalk<BoardRecept>::GetActorIndex();
// 0x007ECE74
template oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<BoardRecept> >();

// 0x001F7C4C slot 0x00
// 0x001F7C28 (deleting dtor)
template AcSimpleTalk<ScreenRecept>::~AcSimpleTalk();
// 0x00826C50 slot 0x90
template u16 AcSimpleTalk<ScreenRecept>::GetActorIndex();
// 0x007ECEC0
template oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<ScreenRecept> >();

// 0x001F7C90 slot 0x00
// 0x001F7C6C (deleting dtor)
template AcSimpleTalk<PhotoBoxRecept>::~AcSimpleTalk();
// 0x00826C60 slot 0x90
template u16 AcSimpleTalk<PhotoBoxRecept>::GetActorIndex();
// 0x007ECF18
template oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<PhotoBoxRecept> >();

// 0x001F7CD4 slot 0x00
// 0x001F7CB0 (deleting dtor)
template AcSimpleTalk<ServeTimeRecept>::~AcSimpleTalk();
// 0x00826C70 slot 0x90
template u16 AcSimpleTalk<ServeTimeRecept>::GetActorIndex();
// 0x007ECF64
template oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<ServeTimeRecept> >();

// 0x001F7D18 slot 0x00
// 0x001F7CF4 (deleting dtor)
template AcSimpleTalk<MuseumListRecept>::~AcSimpleTalk();
// 0x00826C80 slot 0x90
template u16 AcSimpleTalk<MuseumListRecept>::GetActorIndex();
// 0x007ECFB8
template oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<MuseumListRecept> >();

// 0x001F7D5C slot 0x00
// 0x001F7D38 (deleting dtor)
template AcSimpleTalk<PosterTalkRecept>::~AcSimpleTalk();
// 0x00826C90 slot 0x90
template u16 AcSimpleTalk<PosterTalkRecept>::GetActorIndex();
// 0x007ED004
template oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<PosterTalkRecept> >();

// 0x001F7DA0 slot 0x00
// 0x001F7D7C (deleting dtor)
template AcSimpleTalk<ArtPlateTalkRecept>::~AcSimpleTalk();
// 0x00826CA0 slot 0x90
template u16 AcSimpleTalk<ArtPlateTalkRecept>::GetActorIndex();

// 0x001F7DE4 slot 0x00
// 0x001F7DC0 (deleting dtor)
template AcSimpleTalk<BrochureTalkRecept>::~AcSimpleTalk();
// 0x00826CB0 slot 0x90
template u16 AcSimpleTalk<BrochureTalkRecept>::GetActorIndex();
// 0x007ED040
template oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<BrochureTalkRecept> >();

// 0x001F7E28 slot 0x00
// 0x001F7E04 (deleting dtor)
template AcSimpleTalk<NpcWanderTalkRecept>::~AcSimpleTalk();
// 0x00826CC0 slot 0x90
template u16 AcSimpleTalk<NpcWanderTalkRecept>::GetActorIndex();
// 0x007ED08C
template oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<NpcWanderTalkRecept> >();

// 0x001F7E6C slot 0x00
// 0x001F7E48 (deleting dtor)
template AcSimpleTalk<DonationBoxTalkRecept>::~AcSimpleTalk();
// 0x00826CD0 slot 0x90
template u16 AcSimpleTalk<DonationBoxTalkRecept>::GetActorIndex();
// 0x007ED0D8
template oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<DonationBoxTalkRecept> >();

// 0x001F7EB0 slot 0x00
// 0x001F7E8C (deleting dtor)
template AcSimpleTalk<RecycleSignTalkRecept>::~AcSimpleTalk();
// 0x00826CE0 slot 0x90
template u16 AcSimpleTalk<RecycleSignTalkRecept>::GetActorIndex();
// 0x007ED124
template oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<RecycleSignTalkRecept> >();

// 0x001F7EF4 slot 0x00
// 0x001F7ED0 (deleting dtor)
template AcSimpleTalk<RentalHaniwaTalkRecept>::~AcSimpleTalk();
// 0x00826CF0 slot 0x90
template u16 AcSimpleTalk<RentalHaniwaTalkRecept>::GetActorIndex();
// 0x007ED170
template oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<RentalHaniwaTalkRecept> >();

// 0x001F7F38 slot 0x00
// 0x001F7F14 (deleting dtor)
template AcSimpleTalk<NpcHousePlateTalkRecept>::~AcSimpleTalk();
// 0x00826D00 slot 0x90
template u16 AcSimpleTalk<NpcHousePlateTalkRecept>::GetActorIndex();
// 0x007ED1BC
template oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<NpcHousePlateTalkRecept> >();

// 0x001F7F90 slot 0x00
// 0x001F7F58 (deleting dtor)
template AcSimpleTalk<VersatileFlowTalkRecept>::~AcSimpleTalk();
// 0x00826D10 slot 0x90
template u16 AcSimpleTalk<VersatileFlowTalkRecept>::GetActorIndex();

// 0x001F7FE8 slot 0x00
// 0x001F7FC4 (deleting dtor)
template AcSimpleTalk<IslandHutPlateTalkRecept>::~AcSimpleTalk();
// 0x00826D20 slot 0x90
template u16 AcSimpleTalk<IslandHutPlateTalkRecept>::GetActorIndex();
// 0x007ED208
template oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<IslandHutPlateTalkRecept> >();

// 0x001F8040 slot 0x00
// 0x001F8008 (deleting dtor)
template AcSimpleTalk<VersatilePlateTalkRecept>::~AcSimpleTalk();
// 0x00826D30 slot 0x90
template u16 AcSimpleTalk<VersatilePlateTalkRecept>::GetActorIndex();

// 0x001F8098 slot 0x00
// 0x001F8074 (deleting dtor)
template AcSimpleTalk<FossilPartsPlateTalkRecept>::~AcSimpleTalk();
// 0x00826D40 slot 0x90
template u16 AcSimpleTalk<FossilPartsPlateTalkRecept>::GetActorIndex();

// 0x001F80DC slot 0x00
// 0x001F80B8 (deleting dtor)
template AcSimpleTalk<FossilSinglePlateTalkRecept>::~AcSimpleTalk();
// 0x00826D50 slot 0x90
template u16 AcSimpleTalk<FossilSinglePlateTalkRecept>::GetActorIndex();

// (the classes of the modules: the factories are in the main program)
// 0x007EBC40
template oml::framework::Process* oml::framework::Process::Create<AcArtPlate>();
// 0x007F0CAC
template oml::framework::Process* oml::framework::Process::Create<AcFossilPartsPlate>();
// 0x007F14A8
template oml::framework::Process* oml::framework::Process::Create<AcFossilSinglePlate>();
