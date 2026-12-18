#pragma once

#include "decomp.h"
#include "forward.h"
#include "Bs/dBsPartsSaveMgr.h"
#include "oml/framework/dProcess.h"

// The factories of the process classes of the game (oml::framework::Process::Create<T>, in the table
// s_ProcessFactories of Other/dProcessTables.cpp): declared here so that the table holds pointers to them. Most
// classes are in the CRO modules (the factory calls their constructor through an import thunk); the class names are
// from the RTTI of code.bin and of the modules. The factories without an address comment here are defined (with
// their address) in the source of their class. (Declarations of explicit specializations: an extern template would
// still instantiate the inline factory, which needs the complete class. Only this table includes the header.)

template <>
oml::framework::Process* oml::framework::Process::Create<BsRoot>();
template <>
oml::framework::Process* oml::framework::Process::Create<ScStage>(); // 0x007F31BC
template <>
oml::framework::Process* oml::framework::Process::Create<ScStageMiniGame0>(); // 0x007F03F0
template <>
oml::framework::Process* oml::framework::Process::Create<ScStageMiniGame1>(); // 0x007F042C
template <>
oml::framework::Process* oml::framework::Process::Create<minigame0::BsMiniGame0Bg>(); // 0x007F4B94
template <>
oml::framework::Process* oml::framework::Process::Create<BsMiniGame0Mgr>(); // 0x007EECCC
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscPauseManager>(); // 0x007F3F08
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeTitleMgr>(); // 0x007F3EE4
template <>
oml::framework::Process* oml::framework::Process::Create<esctitle::BsEscapeTitleModel>(); // 0x007F4918
template <>
oml::framework::Process* oml::framework::Process::Create<esctitle::BsEscapeTitleModelBoat>(); // 0x007F494C
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeGameMgr>(); // 0x007F3E2C
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeRouletteTotalManager>(); // 0x007F4884
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeBgmManager>(); // 0x007F40A0
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeBulletManager>(); // 0x007F436C
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeNetManager>(); // 0x007F4130
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeFishingManager>(); // 0x007F4524
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeScoreManager>(); // 0x007F434C
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsPosMoverAsist>(); // 0x007F3E90
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsPlayerManager>(); // 0x007F3E6C
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsPlayerBase>(); // 0x007F3D44
template <>
oml::framework::Process* oml::framework::Process::Create<esc::AcNpcEscape>(); // 0x007F3BAC
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsBoatModel>(); // 0x007F3C98
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeModelBoatShadow>(); // 0x007F45E0
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeModelPriorityPlayer>(); // 0x007F4850
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeModelPickup>(); // 0x007F4210
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeModelPickupKeyItem>(); // 0x007F4794
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeModelPickupFlyingItem>(); // 0x007F48A4
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeMap>(); // 0x007F3CBC
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeStage>(); // 0x007F3D68
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsCharaHexSelector>(); // 0x007F405C
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeModelCursor>(); // 0x007F41DC
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEnemyModel>(); // 0x007F3D00
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsBeeEffTask>(); // 0x007F3CE0
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsPitfallModel>(); // 0x007F3DEC
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeModelEvent>(); // 0x007F40F4
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeModelPickupEvent>(); // 0x007F46B8
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeStageFishEvent>(); // 0x007F4544
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsCameraManager>(); // 0x007F3E0C
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscLayoutManager>(); // 0x007F407C
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventManager>(); // 0x007F42C4
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeWindowWorldManager>(); // 0x007F47DC
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsFreeHexSelector>(); // 0x007F403C
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsFreeHexCursor>(); // 0x007F3E4C
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEventWorld>(); // 0x007F3D20
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsActionChainManeger>(); // 0x007F4250
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsBuildRaftModel>(); // 0x007F3EB0
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsCombineScene>(); // 0x007F3DAC
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsGamepadMenu>(); // 0x007F3D8C
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventCheck>(); // 0x007F40C0
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventBeforeMove>(); // 0x007F4578
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventSelectMoveDir>(); // 0x007F4774
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventMove>(); // 0x007F3F60
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventMoveWait>(); // 0x007F4448
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventTurnStart>(); // 0x007F44F0
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventTurnEnd>(); // 0x007F4318
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventEncountEnemy>(); // 0x007F470C
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventBattleStart>(); // 0x007F461C
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventBattle>(); // 0x007F4154
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventBattleEnd>(); // 0x007F4468
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventDayStart>(); // 0x007F43C0
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventDayEnd>(); // 0x007F4188
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventMakeTool>(); // 0x007F4414
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventCombineTime>(); // 0x007F4650
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventGetItem>(); // 0x007F42A4
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventGameOver>(); // 0x007F43E0
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventGameClear>(); // 0x007F44BC
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventDispConditions>(); // 0x007F47FC
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventWait>(); // 0x007F3FE8
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventFishing>(); // 0x007F4270
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventTrap>(); // 0x007F3FC8
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventCampMenu>(); // 0x007F438C
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventUseMedecine2>(); // 0x007F4740
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventRest>(); // 0x007F3F94
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventCure>(); // 0x007F3F2C
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventOpening>(); // 0x007F42E4
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventSettingTrap>(); // 0x007F4684
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventMoveDrawAttack>(); // 0x007F4830
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventFishShadow>(); // 0x007F45AC
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventForceMove>(); // 0x007F4488
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeBullet>(); // 0x007F3DCC
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeStageFish>(); // 0x007F401C
template <>
oml::framework::Process* oml::framework::Process::Create<esc::BsEscUkiModel>(); // 0x007F3BD0
template <>
oml::framework::Process* oml::framework::Process::Create<esc::BsEscUkiFishShadowModel>(); // 0x007F3BF0
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeEventWindow>(); // 0x007F41BC
template <>
oml::framework::Process* oml::framework::Process::Create<BsMiniGame1Mgr>(); // 0x007EECF0
template <>
oml::framework::Process* oml::framework::Process::Create<BsAudioLoadSignal>(); // 0x007F0888
template <>
oml::framework::Process* oml::framework::Process::Create<BsWaveMgr>(); // 0x007F3B8C
template <>
oml::framework::Process* oml::framework::Process::Create<BsOutdoorViewMgr>(); // 0x007F03A8
template <>
oml::framework::Process* oml::framework::Process::Create<BsBuoyMgr>(); // 0x007F37B4
template <>
oml::framework::Process* oml::framework::Process::Create<BsIndoorViewMgr>(); // 0x007EF5E8
template <>
oml::framework::Process* oml::framework::Process::Create<BsTourFieldResMgr>(); // 0x007F0C88
template <>
oml::framework::Process* oml::framework::Process::Create<BsIndoorPlateMgr>(); // 0x007F0138
template <>
oml::framework::Process* oml::framework::Process::Create<BsArtPlateMgr>(); // 0x007EDFA0
template <>
oml::framework::Process* oml::framework::Process::Create<BsFossilPlateMgr>(); // 0x007F0118
template <>
oml::framework::Process* oml::framework::Process::Create<AcArtPlate>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcFossilSinglePlate>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcFossilPartsPlate>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsFortuneViewMgr>(); // 0x007F00F4
template <>
oml::framework::Process* oml::framework::Process::Create<BsClub444ViewMgr>(); // 0x007F00D4
template <>
oml::framework::Process* oml::framework::Process::Create<BsFish0AquariumMgr>(); // 0x007F0F60
template <>
oml::framework::Process* oml::framework::Process::Create<BsAquariumMgr>(); // 0x007EDF80
template <>
oml::framework::Process* oml::framework::Process::Create<BsCharRoomViewMgr>(); // 0x007F08C8
template <>
oml::framework::Process* oml::framework::Process::Create<BsTourMgr>(); // 0x007F3B6C
template <>
oml::framework::Process* oml::framework::Process::Create<BsBgSeMgr>(); // 0x007F3794
template <>
oml::framework::Process* oml::framework::Process::Create<BsEventMgr>(); // 0x007EC158
template <>
oml::framework::Process* oml::framework::Process::Create<AcPlayer>(); // 0x007F33E0
template <>
oml::framework::Process* oml::framework::Process::Create<BsPlayerMgr>(); // 0x007EC7D4
template <>
oml::framework::Process* oml::framework::Process::Create<BsIndoorDoorSE>(); // 0x007EE96C
template <>
oml::framework::Process* oml::framework::Process::Create<BsStrcMgr>(); // 0x007F3B48
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcPlayerHouse>(); // 0x007F0840
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcPost>(); // 0x007EC134
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcNpcHouse>(); // 0x007EE818
template <>
oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<NpcHousePlateTalkRecept> >();
template <>
oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<NpcWanderTalkRecept> >();
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcFacility>(); // 0x007EE7D4
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcOffice>(); // 0x007ED294
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcTrain>(); // 0x007EC6F4
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcBbs>(); // 0x007F3774
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcBbsBird>(); // 0x007EDF3C
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcReset>(); // 0x007EC6D4
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcSymboltree>(); // 0x007F0040
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcTableHarvest>(); // 0x007F0F40
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcCarnivalStage>(); // 0x007F1728
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcDemoPier>(); // 0x007EE7B4
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcPier>(); // 0x007EC114
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcCountDownBBS>(); // 0x007F0EC0
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcCoolerBox>(); // 0x007EF510
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcBoat>(); // 0x007EC0F0
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcFieldObj>(); // 0x007EE7F8
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcDowntownAtt>(); // 0x007F07F8
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcDowntownObj>(); // 0x007F081C
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcPhotoBox>(); // 0x007EE83C
template <>
oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<PhotoBoxRecept> >();
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcDowntownLamp>(); // 0x007F0EE0
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcDowntownBench>(); // 0x007F1748
template <>
oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<MuseumListRecept> >();
template <>
oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<ServeTimeRecept> >();
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcModelHouse>(); // 0x007F001C
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcModelHousePlate>(); // 0x007F21A4
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcRecycleShop>(); // 0x007F0864
template <>
oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<RecycleSignTalkRecept> >();
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcBridge>(); // 0x007ED254
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcLightHouse>(); // 0x007EFFFC
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcTrashBox>(); // 0x007EE860
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcMyDesignSign>(); // 0x007F0F00
template <>
oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<SignRecept> >();
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcGeyser>(); // 0x007ED274
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcScreen>(); // 0x007ED2B8
template <>
oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<ScreenRecept> >();
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcDonationBox>(); // 0x007F07D8
template <>
oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<DonationBoxTalkRecept> >();
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcIslandHut>(); // 0x007EF534
template <>
oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<IslandHutPlateTalkRecept> >();
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcRentalHaniwa>(); // 0x007F0F20
template <>
oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<RentalHaniwaTalkRecept> >();
template <>
oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<BoardRecept> >();
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcCrossing>(); // 0x007EE790
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcCampingCar>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcHomeTicketMachine>(); // 0x007F1570
template <>
oml::framework::Process* oml::framework::Process::Create<BsMyDesignEditModel>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsStrcCatalog>(); // 0x007EE148
template <>
oml::framework::Process* oml::framework::Process::Create<BsFlag>(); // 0x007F2F18
template <>
oml::framework::Process* oml::framework::Process::Create<BsBuoyString>(); // 0x007ED2D8
template <>
oml::framework::Process* oml::framework::Process::Create<BsObjControl>(); // 0x007EDA38
template <>
oml::framework::Process* oml::framework::Process::Create<AcVersatilePlate>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcVersatileFlow>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjTrain>(); // 0x007EC6B4
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjCoolerBox>(); // 0x007EF4AC
template <>
oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<BrochureTalkRecept> >();
template <>
oml::framework::Process* oml::framework::Process::Create<AcBrochure>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjHaniwa>(); // 0x007ECDDC
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjPinLight>(); // 0x007EE770
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjProjector>(); // 0x007EF4F0
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjRailway>(); // 0x007EDED8
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjGate>(); // 0x007EC0AC
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjSewingMachine>(); // 0x007F1708
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjHighTech>(); // 0x007EE750
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjSpeaker>(); // 0x007EDF1C
template <>
oml::framework::Process* oml::framework::Process::Create<AcSimpleTalk<PosterTalkRecept> >();
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjPoster>(); // 0x007ECDFC
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjCatalogMachine>(); // 0x007F1B80
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjPermaMachine>(); // 0x007F0E58
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjResetChair>(); // 0x007EFFB8
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjResetTV>(); // 0x007EDEFC
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjResetMachine>(); // 0x007F0EA0
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjLiveChair>(); // 0x007EF4D0
template <>
oml::framework::Process* oml::framework::Process::Create<AcRobjPlayerSelect>(); // 0x007F0E7C
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtr>(); // 0x007F2EB0
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrLoop>(); // 0x007F3658
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrTrigger>(); // 0x007ECAC8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrLoopTrigger>(); // 0x007EFCE4
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrSwitch>(); // 0x007EC4B8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrSwitch2>(); // 0x007ECA58
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrFlip>(); // 0x007F3600
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtr2Way>(); // 0x007F35A8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrFlipSwitch>(); // 0x007EEEC8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrFireWater>(); // 0x007EE290
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrChair>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrBed>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrChest>(); // 0x007EBDE0
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrAudio>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrTV>(); // 0x007F2FC0
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrTVFlip>(); // 0x007EC528
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrHaniwa>(); // 0x007EC3A0
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrKiller>(); // 0x007EC418
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrCloth>(); // 0x007EBEF0
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrMyDesignObject>(); // 0x007F14F8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrInstrument>(); // 0x007EEF88
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrUmbrella>(); // 0x007EDC3C
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrOnlyCatalog>(); // 0x007EFE10
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrStand>(); // 0x007EBF48
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrPigBank>(); // 0x007ECA04
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrClock>(); // 0x007EBE98
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrClockDigital>(); // 0x007F0484
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrPushcart>(); // 0x007EDB3C
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrCompass>(); // 0x007EC890
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrMetronome>(); // 0x007EE584
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrMonitor>(); // 0x007EC994
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrChirp>(); // 0x007EBE40
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrTelephone>(); // 0x007EE5D8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrATM>(); // 0x007F3314
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrBarley>(); // 0x007EC348
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrRoller>(); // 0x007EC464
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrRemakeOrgel>(); // 0x007EFE70
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrTheremin>(); // 0x007EDB90
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrBromide>(); // 0x007EC838
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrMusicJacket>(); // 0x007EFDB8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrTrashBox>(); // 0x007EDBE4
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrHouseParts>(); // 0x007EEF20
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrMannequin>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrMiniGame3DS>(); // 0x007EFD3C
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrMiniGameWiiU>(); // 0x007F04DC
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrManualBook>(); // 0x007EEFDC
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrYutaroLamp>(); // 0x007EF05C
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrTrophy>(); // 0x007EC5D8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFtrGossipStone>(); // 0x007EFC68
template <>
oml::framework::Process* oml::framework::Process::Create<AcObjWallHangBack>(); // 0x007F07B8
template <>
oml::framework::Process* oml::framework::Process::Create<AcObjWallHangUnitCursor>(); // 0x007F2658
template <>
oml::framework::Process* oml::framework::Process::Create<BsFtrMgr>(); // 0x007F3444
template <>
oml::framework::Process* oml::framework::Process::Create<BsTourBalloonMgr>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsVillageBalloonMgr>(); // 0x007F196C
template <>
oml::framework::Process* oml::framework::Process::Create<AcBalloon>(); // 0x007F3548
template <>
oml::framework::Process* oml::framework::Process::Create<AcTourBalloon>(); // 0x007EDF60
template <>
oml::framework::Process* oml::framework::Process::Create<BsFogMgr>(); // 0x007F3424
template <>
oml::framework::Process* oml::framework::Process::Create<BsEscapeFogMgr>(); // 0x007EE928
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightMgr>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightAmbient>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightAmbientFix>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightAmbientFixDemo>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightDiffuseInObj>(); // 0x007F1768
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightDiffuseInBg>(); // 0x007F1034
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightDiffuseOutObj>(); // 0x007F1BA0
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightDiffuseOutBg>(); // 0x007F179C
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightFixDemo>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightFixParam>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightSpot>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightHemiSphereFix>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightHemiSphereFixDemo>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightHemiSphereIn>(); // 0x007F17D0
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightHemiSphereOut>(); // 0x007F1BFC
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightPointFix>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightDiffuseCatalog>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightAmbientCatalog>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightHemiSphereCatalog>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightDiffuseClub>(); // 0x007F0FD4
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightAmbientClub>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightHemiSphereClub>(); // 0x007F229C
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightDiffuseShowroom>(); // 0x007F23FC
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightHemiSphereShowroom>(); // 0x007F2B30
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightDiffuseDarkroom>(); // 0x007F23C8
template <>
oml::framework::Process* oml::framework::Process::Create<BsLightHemiSphereDarkroom>(); // 0x007F2B08
template <>
oml::framework::Process* oml::framework::Process::Create<BsAmiiboCamera>(); // 0x007EE880
template <>
oml::framework::Process* oml::framework::Process::Create<BsAmiiboPhotoMgr>(); // 0x007F00B4
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuAmiiboShutter>(); // 0x007F17F8
template <>
oml::framework::Process* oml::framework::Process::Create<BsVrboxSky>(); // 0x007EC288
template <>
oml::framework::Process* oml::framework::Process::Create<BsVrboxRainbow>(); // 0x007EEDE4
template <>
oml::framework::Process* oml::framework::Process::Create<BsVrboxAurora>(); // 0x007EE16C
template <>
oml::framework::Process* oml::framework::Process::Create<BsVrboxCumulonimbus>(); // 0x007F1990
template <>
oml::framework::Process* oml::framework::Process::Create<BsVrboxCloud>(); // 0x007EDA7C
template <>
oml::framework::Process* oml::framework::Process::Create<BsVrboxForest>(); // 0x007EE18C
template <>
oml::framework::Process* oml::framework::Process::Create<BsFireworkMgr>(); // 0x007EDFE4
template <>
oml::framework::Process* oml::framework::Process::Create<BsShootingStarMgr>(); // 0x007F0C68
template <>
oml::framework::Process* oml::framework::Process::Create<BsThunderMgr>(); // 0x007EDA5C
template <>
oml::framework::Process* oml::framework::Process::Create<BsWeatherRain>(); // 0x007EE1AC
template <>
oml::framework::Process* oml::framework::Process::Create<BsWeatherSnow>(); // 0x007EE1D0
template <>
oml::framework::Process* oml::framework::Process::Create<BsWeatherSakura>(); // 0x007EFBA4
template <>
oml::framework::Process* oml::framework::Process::Create<BsWeatherPaper>(); // 0x007EEE04
template <>
oml::framework::Process* oml::framework::Process::Create<BsInsectFieldMgr>(); // 0x007F0158
template <>
oml::framework::Process* oml::framework::Process::Create<BsInsectMuseumMgr>(); // 0x007F08EC
template <>
oml::framework::Process* oml::framework::Process::Create<BsFishFieldMgr>(); // 0x007EE948
template <>
oml::framework::Process* oml::framework::Process::Create<BsFishMuseumMgr>(); // 0x007EF5C8
template <>
oml::framework::Process* oml::framework::Process::Create<BsSealifeMuseumMgr>(); // 0x007F1450
template <>
oml::framework::Process* oml::framework::Process::Create<BsShowMgr>(); // 0x007F3B28
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdAnt>(); // 0x007F36AC
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdBeetle>(); // 0x007ECB20
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdButterfly>(); // 0x007EF0D4
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdCastOffSkin>(); // 0x007F05A0
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdCicada>(); // 0x007ECB40
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdDragonfly>(); // 0x007EF0F4
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdFeather>(); // 0x007EDC90
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdFirefly>(); // 0x007EDCB0
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdFlea>(); // 0x007EBFA4
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdFlower>(); // 0x007ECB60
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdFly>(); // 0x007F36CC
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdHermitCrab>(); // 0x007EFEC8
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdHoneyBee>(); // 0x007EE624
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdHornet>(); // 0x007ECB80
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdLeaf>(); // 0x007EBFC4
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdLocust>(); // 0x007ECBA0
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdMoleCricket>(); // 0x007F05C0
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdMosquito>(); // 0x007EE644
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdMoth>(); // 0x007EBFE4
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdPillBug>(); // 0x007EDCD0
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdScorpion>(); // 0x007EE664
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdSeaSlater>(); // 0x007EF114
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdSnowCrystal>(); // 0x007F05E0
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdSpider>(); // 0x007ECBC0
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdStump>(); // 0x007EC62C
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdTigerBeetle>(); // 0x007F0600
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdTumblebug>(); // 0x007EF134
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdWaterBeetle>(); // 0x007F0620
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsFdWaterStrider>(); // 0x007F0D1C
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuAnt>(); // 0x007F36EC
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuBeetle>(); // 0x007ECBE0
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuButterfly>(); // 0x007EF154
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuCastOffSkin>(); // 0x007F0640
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuCicada>(); // 0x007ECC00
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuDragonfly>(); // 0x007EF174
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuFeather>(); // 0x007EDCF0
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuFirefly>(); // 0x007EDD10
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuFlea>(); // 0x007EC004
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuFlower>(); // 0x007ECC20
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuFly>(); // 0x007F370C
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuHermitCrab>(); // 0x007EFEE8
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuHoneyBee>(); // 0x007EE684
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuHornet>(); // 0x007ECC40
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuLeaf>(); // 0x007EC024
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuLocust>(); // 0x007ECC60
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuMoleCricket>(); // 0x007F0660
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuMosquito>(); // 0x007EE6A4
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuMoth>(); // 0x007EC044
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuPillBug>(); // 0x007EDD30
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuScorpion>(); // 0x007EE6C4
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuSeaSlater>(); // 0x007EF194
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuSnowCrystal>(); // 0x007F0680
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuSpider>(); // 0x007ECC80
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuStump>(); // 0x007EC64C
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuTigerBeetle>(); // 0x007F06A0
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuTumblebug>(); // 0x007EF1B4
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuWaterBeetle>(); // 0x007F06C0
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuWaterStrider>(); // 0x007F0D3C
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsFdShadow>(); // 0x007EC7F8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuObjColBase>(); // 0x007EFBC8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuDefault>(); // 0x007EDA9C
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuBaseMove>(); // 0x007EE210
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuBaseMoveSea>(); // 0x007F0464
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuPiranha>(); // 0x007EDADC
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuFast>(); // 0x007EBCD8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuFlatfish>(); // 0x007EE250
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuCarp>(); // 0x007EBCB8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuEel>(); // 0x007F3568
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuFloat>(); // 0x007EC2C8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuKeepSwimming>(); // 0x007F0CFC
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuRay>(); // 0x007F3588
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuPufferfish>(); // 0x007EFBE8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuShark>(); // 0x007EC308
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuSoftShelledTurtle>(); // 0x007F2478
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuSunfish>(); // 0x007EDB1C
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuSquid>(); // 0x007EC328
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuWander>(); // 0x007EC818
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuMoray>(); // 0x007EC2E8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuOarfish>(); // 0x007EDABC
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuObjLotus>(); // 0x007EE270
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuFrog>(); // 0x007EBCF8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuCylinder>(); // 0x007EE230
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuSeaCrab>(); // 0x007EDAFC
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuSeaCrabSp>(); // 0x007EEE68
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuSeaLobster>(); // 0x007EFC08
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuSeaShrimp>(); // 0x007EEE88
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuSeaScallop>(); // 0x007EFC48
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuSeaMollusc>(); // 0x007EFC28
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuSeaConger>(); // 0x007EEE48
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuSeaSimple>(); // 0x007EEEA8
template <>
oml::framework::Process* oml::framework::Process::Create<AcFsMuObjSimple>(); // 0x007EEE28
template <>
oml::framework::Process* oml::framework::Process::Create<AcObjectShow>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsCockroachMgr>(); // 0x007EE8A0
template <>
oml::framework::Process* oml::framework::Process::Create<AcCockroach>(); // 0x007EC2A8
template <>
oml::framework::Process* oml::framework::Process::Create<BsPikoHanObjMgr>(); // 0x007EFB1C
template <>
oml::framework::Process* oml::framework::Process::Create<AcPikoHanObj>(); // 0x007ECDBC
template <>
oml::framework::Process* oml::framework::Process::Create<AcInsectFishPlate>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsNpcMgr>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcDemoDoll>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcDemoDollSp>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcDemoDollPlayer>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcTopsChangeDemoDollSp>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcKotobukiDemoDollSp>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcBoardingDemoDollSp>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcBoardingDemoDollPlayer>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcDemoDollAmiiboCamera>(); // 0x007F2964
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcDemoDollAmiiboCameraSp>(); // 0x007F2C90
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcDemoDollAmiiboCameraPlayer>(); // 0x007F2E0C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcIn>(); // 0x007F3054
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcOut>(); // 0x007F33BC
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcPlayerGhost>(); // 0x007EFF2C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcDt>(); // 0x007F3030
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcApril>(); // 0x007EC064
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpAsami>(); // 0x007ECCA0
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpBerlina>(); // 0x007EE6E4
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpCafeTalk>(); // 0x007EF248
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpCleaning>(); // 0x007EF26C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpCleaningVisit>(); // 0x007F19B0
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpDJKK>(); // 0x007EC66C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpDream>(); // 0x007ECCC4
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpExhibitionIn>(); // 0x007F15E8
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpExhibitionOut>(); // 0x007F19F8
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpFortuneteller>(); // 0x007F1A1C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpFrankrin>(); // 0x007EF290
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpFuta>(); // 0x007EC690
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpGraceOut>(); // 0x007EF2B4
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpHonma>(); // 0x007ECCE8
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKappeisKidOne>(); // 0x007F1A40
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpJingle>(); // 0x007EDDDC
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpJonny>(); // 0x007ECD0C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpRacketsanIn>(); // 0x007F0DA4
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpRakosuke>(); // 0x007EF38C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpResetsan>(); // 0x007EF3B0
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpResetsanIn>(); // 0x007F0728
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpRollan>(); // 0x007EDE90
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpPalloncino>(); // 0x007F0704
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKaburiba>(); // 0x007EF2D8
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKappei>(); // 0x007EDE00
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKameyama>(); // 0x007EF2FC
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiAnnounce>(); // 0x007F25C8
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiHideAndSeek>(); // 0x007F2B78
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiFlower>(); // 0x007F20F0
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiFish>(); // 0x007F160C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiInsect>(); // 0x007F2114
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiBalloon>(); // 0x007F2360
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiBorrowingRace>(); // 0x007F2DC4
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiDiving>(); // 0x007F20CC
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiFossilDig>(); // 0x007F283C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiMaze>(); // 0x007F1630
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiMining>(); // 0x007F2138
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiPikoHan>(); // 0x007F2384
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiTreasureHunt>(); // 0x007F2D38
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpMaiko>(); // 0x007ECD30
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpMaster>(); // 0x007EDE24
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpMysteryCat>(); // 0x007F06E0
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpPreSisyo>(); // 0x007EF344
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpPlSelect>(); // 0x007EF320
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpPrologueTanukichi>(); // 0x007F2860
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSecretaryEvent>(); // 0x007F215C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSecretaryGpEvent>(); // 0x007F2610
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSecretaryIn>(); // 0x007F0DC8
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSecretaryOut>(); // 0x007F16C0
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSecretaryPlantTree>(); // 0x007F2A1C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSecretaryPWorks>(); // 0x007F23A8
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSecretaryCeremony>(); // 0x007F2884
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSecretaryAnniversary>(); // 0x007F2D5C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSecretaryTutorial>(); // 0x007F28A8
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSecretaryTutorialWP>(); // 0x007F2B9C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSecretaryCompass>(); // 0x007F25EC
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSeiichi>(); // 0x007EE708
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSisyo>(); // 0x007ECD54
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpStationMaster>(); // 0x007F1B5C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpTotakeke>(); // 0x007EF440
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpTrain>(); // 0x007ECD78
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpPerioNormal>(); // 0x007F0D5C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpPerioSpecial>(); // 0x007F1678
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpPerioTutorial>(); // 0x007F1A64
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpPerioWarning>(); // 0x007F169C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpPeriko>(); // 0x007EDE48
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpPerimi>(); // 0x007EDE6C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpPumpking>(); // 0x007EF368
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpPumpkingPre>(); // 0x007F0D80
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpPyontarou>(); // 0x007EFF50
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpUomasa>(); // 0x007EDEB4
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopCatherine>(); // 0x007F1A88
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopCamp>(); // 0x007EF3D4
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopFuko>(); // 0x007EF3F8
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopGrace>(); // 0x007EFF74
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopIsland>(); // 0x007F074C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopKinuyo>(); // 0x007F0770
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopKate>(); // 0x007EF41C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopGardening>(); // 0x007F1AAC
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopPoliceA>(); // 0x007F0DEC
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopPoliceB>(); // 0x007F0E10
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopRecycle>(); // 0x007F0E34
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopRemake>(); // 0x007F0794
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopShoes>(); // 0x007EFF94
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopTanukichi>(); // 0x007F1AF0
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopTubukichi>(); // 0x007F1B14
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopMamekichi>(); // 0x007F1ACC
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpShopTunekichi>(); // 0x007F1B38
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpTunekichiEvent>(); // 0x007F2180
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpTourDesk>(); // 0x007EF464
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpYutarou>(); // 0x007EE72C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpYutarouVisit>(); // 0x007F16E4
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpTakumiRealEstate>(); // 0x007F2634
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpManualImport>(); // 0x007F1654
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSecretaryTakumiImport>(); // 0x007F2DE8
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSeniorTakumiImport>(); // 0x007F2A40
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpSecretaryUpdateTrain>(); // 0x007F2D80
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpTakumiChipTutorial>(); // 0x007F2A64
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpExchangeMaster>(); // 0x007F20AC
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpExchangeReset>(); // 0x007F19D4
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcTour>(); // 0x007F3750
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcCamp>(); // 0x007F372C
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcAutoCamp>(); // 0x007EDD50
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcAutoCampOut>(); // 0x007EFF08
template <>
oml::framework::Process* oml::framework::Process::Create<BsAutoCampBirdMgr>(); // 0x007F08A8
template <>
oml::framework::Process* oml::framework::Process::Create<AcAutoCampBird>(); // 0x007EE1F0
template <>
oml::framework::Process* oml::framework::Process::Create<AcAutoCampEntrySignboard>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsSnowBallMgr>(); // 0x007EE128
template <>
oml::framework::Process* oml::framework::Process::Create<AcSnowBall>(); // 0x007EC0D0
template <>
oml::framework::Process* oml::framework::Process::Create<BsGeneralObj>(); // 0x007ED478
template <>
oml::framework::Process* oml::framework::Process::Create<BsCafeCupIn>(); // 0x007EC714
template <>
oml::framework::Process* oml::framework::Process::Create<AcPhotoMgr>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsGrowUp>(); // 0x007F3464
template <>
oml::framework::Process* oml::framework::Process::Create<BsCfl>(); // 0x007F2ED4
template <>
oml::framework::Process* oml::framework::Process::Create<ScBoot>(); // 0x007F2F7C
template <>
oml::framework::Process* oml::framework::Process::Create<script::Base>(); // 0x007F48F8
template <>
oml::framework::Process* oml::framework::Process::Create<font::Base>(); // 0x007F3C30
template <>
oml::framework::Process* oml::framework::Process::Create<photo::BsInvoke>(); // 0x007F3C74
template <>
oml::framework::Process* oml::framework::Process::Create<BsCamera>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsShadowViewMgr>(); // 0x007EFB60
template <>
oml::framework::Process* oml::framework::Process::Create<BsShadowMapMgr>(); // 0x007EEDA4
template <>
oml::framework::Process* oml::framework::Process::Create<BsObjCheckMgr>(); // 0x007EE108
template <>
oml::framework::Process* oml::framework::Process::Create<BsTitle>(); // 0x007F3198
template <>
oml::framework::Process* oml::framework::Process::Create<BsNameWindow>(); // 0x007EDA18
template <>
oml::framework::Process* oml::framework::Process::Create<BsSvMgr>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMgr>(); // 0x007F3AE4
template <>
oml::framework::Process* oml::framework::Process::Create<BsHandCursor>(); // 0x007ED4B8
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMain>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuTab>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMap>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMapVillage>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMapSelect>(); // 0x007EF978
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMapIsland>(); // 0x007EF8D8
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMapLobby>(); // 0x007EEA64
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMapShoppingStreet>(); // 0x007F2698
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMapModelHome>(); // 0x007F11CC
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuItem>(); // 0x007EC220
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuBook>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMyDesign>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMyDesignSelect>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMyDesignKeep>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuPassport>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuPassportForFriend>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuPassportForGhost>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuPassportForPhoto>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsTimeBelWindow>(); // 0x007EFB80
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuItemChange>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuItemSelect>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuItemMannequin>(); // 0x007F1860
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuSetupTime>(); // 0x007EFAFC
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuAtm>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuNumberInput>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuChest>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuCoolbox>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuRentalHaniwa>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuSendMailLand>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuSendMailMe>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMailbox>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMailSelect>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuLetter>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuLetterEditer>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuLetterStock>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuLetterMgr>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuBbsEditer>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuBbsMgr>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuBulletinBoard>(); // 0x007F1818
template <>
oml::framework::Process* oml::framework::Process::Create<BsSkb>(); // 0x007F2EF4
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuChat>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsBalloonChat>(); // 0x007EDFC0
template <>
oml::framework::Process* oml::framework::Process::Create<BsTelop>(); // 0x007F3174
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuAudioPlayerMgr>(); // 0x007F1C24
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuAudioPlayer>(); // 0x007F0984
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuBestFriendRegister>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuSantaBagView>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuSantaBagSelect>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuBingoCard>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuExplainPlate>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuInputComment>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuBorrowThingList>(); // 0x007F231C
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuSignList>(); // 0x007EECA8
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuCredit>(); // 0x007ED80C
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuWhatTreeIsThisTree>(); // 0x007F2940
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuBestFriendListMgr>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuBestFriendList>(); // 0x007F1C44
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuFriendChat>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuFriendChatLog>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuRoomLightSwitch>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsTripList>(); // 0x007EC264
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMiiSelect>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMelody>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuEdit>(); // 0x007EC1FC
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuQRReader>(); // 0x007EEB38
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuCatalog>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuReaction>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuTourSelect>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuAreaSelect>(); // 0x007F019C
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuAreaResult>(); // 0x007F017C
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuQREncoder>(); // 0x007EFADC
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuModelHomeBoard>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuMyDesignDreamPresent>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuBg>(); // 0x007F3484
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuRoomMgr>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuNfcReader>(); // 0x007EFAB8
template <>
oml::framework::Process* oml::framework::Process::Create<BsCommonDialog>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuCamper>(); // 0x007ED668
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuInteriorEditor>(); // 0x007F1C68
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuRandomHeadsUp>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuTicketExchange>(); // 0x007F2068
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuAmiiboPhoto>(); // 0x007F0960
template <>
oml::framework::Process* oml::framework::Process::Create<BsMenuAppraiser>(); // 0x007EF6A0
template <>
oml::framework::Process* oml::framework::Process::Create<BsPartsSaveMgr<svholder::MyDesign> >();
template <>
oml::framework::Process* oml::framework::Process::Create<BsPartsSaveMgr<svholder::Mail> >();
template <>
oml::framework::Process* oml::framework::Process::Create<BsPartsSaveMgr<SvBestFriendList> >();
template <>
oml::framework::Process* oml::framework::Process::Create<BsSvDemo>();
template <>
oml::framework::Process* oml::framework::Process::Create<BsHandItem>(); // 0x007EC178
template <>
oml::framework::Process* oml::framework::Process::Create<fgobj::Proc>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcObjUnitCursor>(); // 0x007EF488
template <>
oml::framework::Process* oml::framework::Process::Create<BsGrRenderer>(); // 0x007ED498
template <>
oml::framework::Process* oml::framework::Process::Create<BsReturnSaveMgr>(); // 0x007EFB3C
template <>
oml::framework::Process* oml::framework::Process::Create<demo::Proc>(); // 0x007F3C10
template <>
oml::framework::Process* oml::framework::Process::Create<BsDemoCancelMgr>(); // 0x007EF5A8
template <>
oml::framework::Process* oml::framework::Process::Create<BsIncludeSave>(); // 0x007EE008
template <>
oml::framework::Process* oml::framework::Process::Create<BsUpdateSelect>(); // 0x007EEDC4
template <>
oml::framework::Process* oml::framework::Process::Create<BsTakumiFlowLoader>(); // 0x007F1470
template <>
oml::framework::Process* oml::framework::Process::Create<BsSeadParticleMgr>(); // 0x007F0C48
template <>
oml::framework::Process* oml::framework::Process::Create<BsSeadParticleDrawDefault>(); // 0x007F2B58
template <>
oml::framework::Process* oml::framework::Process::Create<BsSeadParticleDrawFootmark>(); // 0x007F2BE4
template <>
oml::framework::Process* oml::framework::Process::Create<BsSeadParticleDrawFireworks>(); // 0x007F2DA4
template <>
oml::framework::Process* oml::framework::Process::Create<BsSeadParticleDrawMinigame>(); // 0x007F2C04
template <>
oml::framework::Process* oml::framework::Process::Create<BsSeadParticleDraw2D>(); // 0x007F208C
template <>
oml::framework::Process* oml::framework::Process::Create<BsModelEffectMgr>();
