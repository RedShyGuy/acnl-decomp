// The tables of all process classes of the game (oml::framework::ProcessManager::SetTables; the names are those of the
// process table of the binary). The factories Process::Create<T> are instantiated here, through their addresses in the
// table (in the template area of the original; they call the constructors of the classes, which are defined in the
// sources of the classes or in the CRO modules, out of line, and inline the constructors that the headers define).

#include "Other/dProcessTables.h"

#include "Ac/dAcArtPlate.h"
#include "Ac/dAcAutoCampBird.h"
#include "Ac/dAcAutoCampEntrySignboard.h"
#include "Ac/dAcBalloon.h"
#include "Ac/dAcBrochure.h"
#include "Ac/dAcCockroach.h"
#include "Ac/dAcFossilPartsPlate.h"
#include "Ac/dAcFossilSinglePlate.h"
#include "Ac/dAcFsFdShadow.h"
#include "Ac/dAcFsMuBaseMove.h"
#include "Ac/dAcFsMuBaseMoveSea.h"
#include "Ac/dAcFsMuCarp.h"
#include "Ac/dAcFsMuCylinder.h"
#include "Ac/dAcFsMuDefault.h"
#include "Ac/dAcFsMuEel.h"
#include "Ac/dAcFsMuFast.h"
#include "Ac/dAcFsMuFlatfish.h"
#include "Ac/dAcFsMuFloat.h"
#include "Ac/dAcFsMuFrog.h"
#include "Ac/dAcFsMuKeepSwimming.h"
#include "Ac/dAcFsMuMoray.h"
#include "Ac/dAcFsMuOarfish.h"
#include "Ac/dAcFsMuObjColBase.h"
#include "Ac/dAcFsMuObjLotus.h"
#include "Ac/dAcFsMuObjSimple.h"
#include "Ac/dAcFsMuPiranha.h"
#include "Ac/dAcFsMuPufferfish.h"
#include "Ac/dAcFsMuRay.h"
#include "Ac/dAcFsMuSeaConger.h"
#include "Ac/dAcFsMuSeaCrab.h"
#include "Ac/dAcFsMuSeaCrabSp.h"
#include "Ac/dAcFsMuSeaLobster.h"
#include "Ac/dAcFsMuSeaMollusc.h"
#include "Ac/dAcFsMuSeaScallop.h"
#include "Ac/dAcFsMuSeaShrimp.h"
#include "Ac/dAcFsMuSeaSimple.h"
#include "Ac/dAcFsMuShark.h"
#include "Ac/dAcFsMuSoftShelledTurtle.h"
#include "Ac/dAcFsMuSquid.h"
#include "Ac/dAcFsMuSunfish.h"
#include "Ac/dAcFsMuWander.h"
#include "Ac/dAcFtr.h"
#include "Ac/dAcFtr2Way.h"
#include "Ac/dAcFtrATM.h"
#include "Ac/dAcFtrAudio.h"
#include "Ac/dAcFtrBarley.h"
#include "Ac/dAcFtrBed.h"
#include "Ac/dAcFtrBromide.h"
#include "Ac/dAcFtrChair.h"
#include "Ac/dAcFtrChest.h"
#include "Ac/dAcFtrChirp.h"
#include "Ac/dAcFtrClock.h"
#include "Ac/dAcFtrClockDigital.h"
#include "Ac/dAcFtrCloth.h"
#include "Ac/dAcFtrCompass.h"
#include "Ac/dAcFtrFireWater.h"
#include "Ac/dAcFtrFlip.h"
#include "Ac/dAcFtrFlipSwitch.h"
#include "Ac/dAcFtrGossipStone.h"
#include "Ac/dAcFtrHaniwa.h"
#include "Ac/dAcFtrHouseParts.h"
#include "Ac/dAcFtrInstrument.h"
#include "Ac/dAcFtrKiller.h"
#include "Ac/dAcFtrLoop.h"
#include "Ac/dAcFtrLoopTrigger.h"
#include "Ac/dAcFtrMannequin.h"
#include "Ac/dAcFtrManualBook.h"
#include "Ac/dAcFtrMetronome.h"
#include "Ac/dAcFtrMiniGame3DS.h"
#include "Ac/dAcFtrMiniGameWiiU.h"
#include "Ac/dAcFtrMonitor.h"
#include "Ac/dAcFtrMusicJacket.h"
#include "Ac/dAcFtrMyDesignObject.h"
#include "Ac/dAcFtrOnlyCatalog.h"
#include "Ac/dAcFtrPigBank.h"
#include "Ac/dAcFtrPushcart.h"
#include "Ac/dAcFtrRemakeOrgel.h"
#include "Ac/dAcFtrRoller.h"
#include "Ac/dAcFtrStand.h"
#include "Ac/dAcFtrSwitch.h"
#include "Ac/dAcFtrSwitch2.h"
#include "Ac/dAcFtrTV.h"
#include "Ac/dAcFtrTVFlip.h"
#include "Ac/dAcFtrTelephone.h"
#include "Ac/dAcFtrTheremin.h"
#include "Ac/dAcFtrTrashBox.h"
#include "Ac/dAcFtrTrigger.h"
#include "Ac/dAcFtrTrophy.h"
#include "Ac/dAcFtrUmbrella.h"
#include "Ac/dAcFtrYutaroLamp.h"
#include "Ac/dAcHomeTicketMachine.h"
#include "Ac/dAcInsectFishPlate.h"
#include "Ac/dAcIsFdAnt.h"
#include "Ac/dAcIsFdBeetle.h"
#include "Ac/dAcIsFdButterfly.h"
#include "Ac/dAcIsFdCastOffSkin.h"
#include "Ac/dAcIsFdCicada.h"
#include "Ac/dAcIsFdDragonfly.h"
#include "Ac/dAcIsFdFeather.h"
#include "Ac/dAcIsFdFirefly.h"
#include "Ac/dAcIsFdFlea.h"
#include "Ac/dAcIsFdFlower.h"
#include "Ac/dAcIsFdFly.h"
#include "Ac/dAcIsFdHermitCrab.h"
#include "Ac/dAcIsFdHoneyBee.h"
#include "Ac/dAcIsFdHornet.h"
#include "Ac/dAcIsFdLeaf.h"
#include "Ac/dAcIsFdLocust.h"
#include "Ac/dAcIsFdMoleCricket.h"
#include "Ac/dAcIsFdMosquito.h"
#include "Ac/dAcIsFdMoth.h"
#include "Ac/dAcIsFdPillBug.h"
#include "Ac/dAcIsFdScorpion.h"
#include "Ac/dAcIsFdSeaSlater.h"
#include "Ac/dAcIsFdSnowCrystal.h"
#include "Ac/dAcIsFdSpider.h"
#include "Ac/dAcIsFdStump.h"
#include "Ac/dAcIsFdTigerBeetle.h"
#include "Ac/dAcIsFdTumblebug.h"
#include "Ac/dAcIsFdWaterBeetle.h"
#include "Ac/dAcIsFdWaterStrider.h"
#include "Ac/dAcIsMuAnt.h"
#include "Ac/dAcIsMuBeetle.h"
#include "Ac/dAcIsMuButterfly.h"
#include "Ac/dAcIsMuCastOffSkin.h"
#include "Ac/dAcIsMuCicada.h"
#include "Ac/dAcIsMuDragonfly.h"
#include "Ac/dAcIsMuFeather.h"
#include "Ac/dAcIsMuFirefly.h"
#include "Ac/dAcIsMuFlea.h"
#include "Ac/dAcIsMuFlower.h"
#include "Ac/dAcIsMuFly.h"
#include "Ac/dAcIsMuHermitCrab.h"
#include "Ac/dAcIsMuHoneyBee.h"
#include "Ac/dAcIsMuHornet.h"
#include "Ac/dAcIsMuLeaf.h"
#include "Ac/dAcIsMuLocust.h"
#include "Ac/dAcIsMuMoleCricket.h"
#include "Ac/dAcIsMuMosquito.h"
#include "Ac/dAcIsMuMoth.h"
#include "Ac/dAcIsMuPillBug.h"
#include "Ac/dAcIsMuScorpion.h"
#include "Ac/dAcIsMuSeaSlater.h"
#include "Ac/dAcIsMuSnowCrystal.h"
#include "Ac/dAcIsMuSpider.h"
#include "Ac/dAcIsMuStump.h"
#include "Ac/dAcIsMuTigerBeetle.h"
#include "Ac/dAcIsMuTumblebug.h"
#include "Ac/dAcIsMuWaterBeetle.h"
#include "Ac/dAcIsMuWaterStrider.h"
#include "Ac/dAcNpcApril.h"
#include "Ac/dAcNpcAutoCamp.h"
#include "Ac/dAcNpcAutoCampOut.h"
#include "Ac/dAcNpcBoardingDemoDollPlayer.h"
#include "Ac/dAcNpcBoardingDemoDollSp.h"
#include "Ac/dAcNpcCamp.h"
#include "Ac/dAcNpcDemoDoll.h"
#include "Ac/dAcNpcDemoDollAmiiboCamera.h"
#include "Ac/dAcNpcDemoDollAmiiboCameraPlayer.h"
#include "Ac/dAcNpcDemoDollAmiiboCameraSp.h"
#include "Ac/dAcNpcDemoDollPlayer.h"
#include "Ac/dAcNpcDemoDollSp.h"
#include "Ac/dAcNpcDt.h"
#include "Ac/dAcNpcIn.h"
#include "Ac/dAcNpcKotobukiDemoDollSp.h"
#include "Ac/dAcNpcOut.h"
#include "Ac/dAcNpcPlayerGhost.h"
#include "Ac/dAcNpcSpAsami.h"
#include "Ac/dAcNpcSpBerlina.h"
#include "Ac/dAcNpcSpCafeTalk.h"
#include "Ac/dAcNpcSpCleaning.h"
#include "Ac/dAcNpcSpCleaningVisit.h"
#include "Ac/dAcNpcSpDJKK.h"
#include "Ac/dAcNpcSpDream.h"
#include "Ac/dAcNpcSpExchangeMaster.h"
#include "Ac/dAcNpcSpExchangeReset.h"
#include "Ac/dAcNpcSpExhibitionIn.h"
#include "Ac/dAcNpcSpExhibitionOut.h"
#include "Ac/dAcNpcSpFortuneteller.h"
#include "Ac/dAcNpcSpFrankrin.h"
#include "Ac/dAcNpcSpFuta.h"
#include "Ac/dAcNpcSpGraceOut.h"
#include "Ac/dAcNpcSpHonma.h"
#include "Ac/dAcNpcSpJingle.h"
#include "Ac/dAcNpcSpJonny.h"
#include "Ac/dAcNpcSpKaburiba.h"
#include "Ac/dAcNpcSpKameyama.h"
#include "Ac/dAcNpcSpKappei.h"
#include "Ac/dAcNpcSpKappeisKidOne.h"
#include "Ac/dAcNpcSpKotobukiAnnounce.h"
#include "Ac/dAcNpcSpKotobukiBalloon.h"
#include "Ac/dAcNpcSpKotobukiBorrowingRace.h"
#include "Ac/dAcNpcSpKotobukiDiving.h"
#include "Ac/dAcNpcSpKotobukiFish.h"
#include "Ac/dAcNpcSpKotobukiFlower.h"
#include "Ac/dAcNpcSpKotobukiFossilDig.h"
#include "Ac/dAcNpcSpKotobukiHideAndSeek.h"
#include "Ac/dAcNpcSpKotobukiInsect.h"
#include "Ac/dAcNpcSpKotobukiMaze.h"
#include "Ac/dAcNpcSpKotobukiMining.h"
#include "Ac/dAcNpcSpKotobukiPikoHan.h"
#include "Ac/dAcNpcSpKotobukiTreasureHunt.h"
#include "Ac/dAcNpcSpMaiko.h"
#include "Ac/dAcNpcSpManualImport.h"
#include "Ac/dAcNpcSpMaster.h"
#include "Ac/dAcNpcSpMysteryCat.h"
#include "Ac/dAcNpcSpPalloncino.h"
#include "Ac/dAcNpcSpPeriko.h"
#include "Ac/dAcNpcSpPerimi.h"
#include "Ac/dAcNpcSpPerioNormal.h"
#include "Ac/dAcNpcSpPerioSpecial.h"
#include "Ac/dAcNpcSpPerioTutorial.h"
#include "Ac/dAcNpcSpPerioWarning.h"
#include "Ac/dAcNpcSpPlSelect.h"
#include "Ac/dAcNpcSpPreSisyo.h"
#include "Ac/dAcNpcSpPrologueTanukichi.h"
#include "Ac/dAcNpcSpPumpking.h"
#include "Ac/dAcNpcSpPumpkingPre.h"
#include "Ac/dAcNpcSpPyontarou.h"
#include "Ac/dAcNpcSpRacketsanIn.h"
#include "Ac/dAcNpcSpRakosuke.h"
#include "Ac/dAcNpcSpResetsan.h"
#include "Ac/dAcNpcSpResetsanIn.h"
#include "Ac/dAcNpcSpRollan.h"
#include "Ac/dAcNpcSpSecretaryAnniversary.h"
#include "Ac/dAcNpcSpSecretaryCeremony.h"
#include "Ac/dAcNpcSpSecretaryCompass.h"
#include "Ac/dAcNpcSpSecretaryEvent.h"
#include "Ac/dAcNpcSpSecretaryGpEvent.h"
#include "Ac/dAcNpcSpSecretaryIn.h"
#include "Ac/dAcNpcSpSecretaryOut.h"
#include "Ac/dAcNpcSpSecretaryPWorks.h"
#include "Ac/dAcNpcSpSecretaryPlantTree.h"
#include "Ac/dAcNpcSpSecretaryTakumiImport.h"
#include "Ac/dAcNpcSpSecretaryTutorial.h"
#include "Ac/dAcNpcSpSecretaryTutorialWP.h"
#include "Ac/dAcNpcSpSecretaryUpdateTrain.h"
#include "Ac/dAcNpcSpSeiichi.h"
#include "Ac/dAcNpcSpSeniorTakumiImport.h"
#include "Ac/dAcNpcSpShopCamp.h"
#include "Ac/dAcNpcSpShopCatherine.h"
#include "Ac/dAcNpcSpShopFuko.h"
#include "Ac/dAcNpcSpShopGardening.h"
#include "Ac/dAcNpcSpShopGrace.h"
#include "Ac/dAcNpcSpShopIsland.h"
#include "Ac/dAcNpcSpShopKate.h"
#include "Ac/dAcNpcSpShopKinuyo.h"
#include "Ac/dAcNpcSpShopMamekichi.h"
#include "Ac/dAcNpcSpShopPoliceA.h"
#include "Ac/dAcNpcSpShopPoliceB.h"
#include "Ac/dAcNpcSpShopRecycle.h"
#include "Ac/dAcNpcSpShopRemake.h"
#include "Ac/dAcNpcSpShopShoes.h"
#include "Ac/dAcNpcSpShopTanukichi.h"
#include "Ac/dAcNpcSpShopTubukichi.h"
#include "Ac/dAcNpcSpShopTunekichi.h"
#include "Ac/dAcNpcSpSisyo.h"
#include "Ac/dAcNpcSpStationMaster.h"
#include "Ac/dAcNpcSpTakumiChipTutorial.h"
#include "Ac/dAcNpcSpTakumiRealEstate.h"
#include "Ac/dAcNpcSpTotakeke.h"
#include "Ac/dAcNpcSpTourDesk.h"
#include "Ac/dAcNpcSpTrain.h"
#include "Ac/dAcNpcSpTunekichiEvent.h"
#include "Ac/dAcNpcSpUomasa.h"
#include "Ac/dAcNpcSpYutarou.h"
#include "Ac/dAcNpcSpYutarouVisit.h"
#include "Ac/dAcNpcTopsChangeDemoDollSp.h"
#include "Ac/dAcNpcTour.h"
#include "Ac/dAcObjUnitCursor.h"
#include "Ac/dAcObjWallHangBack.h"
#include "Ac/dAcObjWallHangUnitCursor.h"
#include "Ac/dAcObjectShow.h"
#include "Ac/dAcPhotoMgr.h"
#include "Ac/dAcPikoHanObj.h"
#include "Ac/dAcPlayer.h"
#include "Ac/dAcRobjCatalogMachine.h"
#include "Ac/dAcRobjCoolerBox.h"
#include "Ac/dAcRobjGate.h"
#include "Ac/dAcRobjHaniwa.h"
#include "Ac/dAcRobjHighTech.h"
#include "Ac/dAcRobjLiveChair.h"
#include "Ac/dAcRobjPermaMachine.h"
#include "Ac/dAcRobjPinLight.h"
#include "Ac/dAcRobjPlayerSelect.h"
#include "Ac/dAcRobjPoster.h"
#include "Ac/dAcRobjProjector.h"
#include "Ac/dAcRobjRailway.h"
#include "Ac/dAcRobjResetChair.h"
#include "Ac/dAcRobjResetMachine.h"
#include "Ac/dAcRobjResetTV.h"
#include "Ac/dAcRobjSewingMachine.h"
#include "Ac/dAcRobjSpeaker.h"
#include "Ac/dAcRobjTrain.h"
#include "Ac/dAcSimpleTalk.h"
#include "Ac/dAcSnowBall.h"
#include "Ac/dAcStrcBbs.h"
#include "Ac/dAcStrcBbsBird.h"
#include "Ac/dAcStrcBoat.h"
#include "Ac/dAcStrcBridge.h"
#include "Ac/dAcStrcCampingCar.h"
#include "Ac/dAcStrcCarnivalStage.h"
#include "Ac/dAcStrcCoolerBox.h"
#include "Ac/dAcStrcCountDownBBS.h"
#include "Ac/dAcStrcCrossing.h"
#include "Ac/dAcStrcDemoPier.h"
#include "Ac/dAcStrcDonationBox.h"
#include "Ac/dAcStrcDowntownAtt.h"
#include "Ac/dAcStrcDowntownBench.h"
#include "Ac/dAcStrcDowntownLamp.h"
#include "Ac/dAcStrcDowntownObj.h"
#include "Ac/dAcStrcFacility.h"
#include "Ac/dAcStrcFieldObj.h"
#include "Ac/dAcStrcGeyser.h"
#include "Ac/dAcStrcIslandHut.h"
#include "Ac/dAcStrcLightHouse.h"
#include "Ac/dAcStrcModelHouse.h"
#include "Ac/dAcStrcModelHousePlate.h"
#include "Ac/dAcStrcMyDesignSign.h"
#include "Ac/dAcStrcNpcHouse.h"
#include "Ac/dAcStrcOffice.h"
#include "Ac/dAcStrcPhotoBox.h"
#include "Ac/dAcStrcPier.h"
#include "Ac/dAcStrcPlayerHouse.h"
#include "Ac/dAcStrcPost.h"
#include "Ac/dAcStrcRecycleShop.h"
#include "Ac/dAcStrcRentalHaniwa.h"
#include "Ac/dAcStrcReset.h"
#include "Ac/dAcStrcScreen.h"
#include "Ac/dAcStrcSymboltree.h"
#include "Ac/dAcStrcTableHarvest.h"
#include "Ac/dAcStrcTrain.h"
#include "Ac/dAcStrcTrashBox.h"
#include "Ac/dAcTourBalloon.h"
#include "Ac/dAcVersatileFlow.h"
#include "Ac/dAcVersatilePlate.h"
// (the order of these headers is that of the original: ARMCC puts the member function pointer constants of the
// state::Mode constructors into .constdata in the order it reads the classes, and the factories address them relative
// to the start of the section, 0x00887F80)
#include "Bs/dBsMenuMapVillage.h"
#include "Bs/dBsMenuMapIsland.h"
#include "Bs/dBsMenuMapSelect.h"
#include "Bs/dBsMenuMapLobby.h"
#include "Bs/dBsMenuMapModelHome.h"
#include "Bs/dBsMenuMapShoppingStreet.h"
#include "Bs/dBsMenuMap.h"
#include "Bs/dBsMenuModelHomeBoard.h"
#include "Bs/dBsMenuCamper.h"
#include "Bs/dBsMenuRoomMgr.h"
#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuRandomHeadsUp.h"
#include "Bs/dBsCommonDialog.h"
#include "Bs/dBsSvMgr.h"
#include "Other/dComTitle.h"
#include "Bs/dBsMenuAtm.h"
#include "Bs/dBsMenuNumberInput.h"
#include "Bs/dBsMenuLetter.h"
#include "Bs/dBsMenuLetterEditer.h"
#include "Bs/dBsMenuLetterMgr.h"
#include "Bs/dBsMenuBbsEditer.h"
#include "Bs/dBsMenuBbsMgr.h"
#include "Bs/dBsMenuSantaBagSelect.h"
#include "Bs/dBsMenuQRReader.h"
#include "Bs/dBsSvDemo.h"

#include "Bs/dBsAmiiboCamera.h"
#include "Bs/dBsAmiiboPhotoMgr.h"
#include "Bs/dBsAquariumMgr.h"
#include "Bs/dBsArtPlateMgr.h"
#include "Bs/dBsAudioLoadSignal.h"
#include "Bs/dBsAutoCampBirdMgr.h"
#include "Bs/dBsBalloonChat.h"
#include "Bs/dBsBgSeMgr.h"
#include "Bs/dBsBuoyMgr.h"
#include "Bs/dBsBuoyString.h"
#include "Bs/dBsCafeCupIn.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsCfl.h"
#include "Bs/dBsCharRoomViewMgr.h"
#include "Bs/dBsClub444ViewMgr.h"
#include "Bs/dBsCockroachMgr.h"
#include "Bs/dBsDemoCancelMgr.h"
#include "Bs/dBsEscapeFogMgr.h"
#include "Bs/dBsEventMgr.h"
#include "Bs/dBsFireworkMgr.h"
#include "Bs/dBsFish0AquariumMgr.h"
#include "Bs/dBsFishFieldMgr.h"
#include "Bs/dBsFishMuseumMgr.h"
#include "Bs/dBsFlag.h"
#include "Bs/dBsFogMgr.h"
#include "Bs/dBsFortuneViewMgr.h"
#include "Bs/dBsFossilPlateMgr.h"
#include "Bs/dBsFtrMgr.h"
#include "Bs/dBsGeneralObj.h"
#include "Bs/dBsGrRenderer.h"
#include "Bs/dBsGrowUp.h"
#include "Bs/dBsHandItem.h"
#include "Bs/dBsIncludeSave.h"
#include "Bs/dBsIndoorDoorSE.h"
#include "Bs/dBsIndoorPlateMgr.h"
#include "Bs/dBsIndoorViewMgr.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Bs/dBsInsectMuseumMgr.h"
#include "Bs/dBsLightAmbient.h"
#include "Bs/dBsLightAmbientCatalog.h"
#include "Bs/dBsLightAmbientClub.h"
#include "Bs/dBsLightAmbientFix.h"
#include "Bs/dBsLightAmbientFixDemo.h"
#include "Bs/dBsLightDiffuseCatalog.h"
#include "Bs/dBsLightDiffuseClub.h"
#include "Bs/dBsLightDiffuseDarkroom.h"
#include "Bs/dBsLightDiffuseInBg.h"
#include "Bs/dBsLightDiffuseInObj.h"
#include "Bs/dBsLightDiffuseOutBg.h"
#include "Bs/dBsLightDiffuseOutObj.h"
#include "Bs/dBsLightDiffuseShowroom.h"
#include "Bs/dBsLightFixDemo.h"
#include "Bs/dBsLightFixParam.h"
#include "Bs/dBsLightHemiSphereCatalog.h"
#include "Bs/dBsLightHemiSphereClub.h"
#include "Bs/dBsLightHemiSphereDarkroom.h"
#include "Bs/dBsLightHemiSphereFix.h"
#include "Bs/dBsLightHemiSphereFixDemo.h"
#include "Bs/dBsLightHemiSphereIn.h"
#include "Bs/dBsLightHemiSphereOut.h"
#include "Bs/dBsLightHemiSphereShowroom.h"
#include "Bs/dBsLightMgr.h"
#include "Bs/dBsLightPointFix.h"
#include "Bs/dBsLightSpot.h"
#include "Bs/dBsMenuAmiiboPhoto.h"
#include "Bs/dBsMenuAmiiboShutter.h"
#include "Bs/dBsMenuAppraiser.h"
#include "Bs/dBsMenuAreaResult.h"
#include "Bs/dBsMenuAreaSelect.h"
#include "Bs/dBsMenuAudioPlayer.h"
#include "Bs/dBsMenuAudioPlayerMgr.h"
#include "Bs/dBsMenuBestFriendList.h"
#include "Bs/dBsMenuBestFriendListMgr.h"
#include "Bs/dBsMenuBestFriendRegister.h"
#include "Bs/dBsMenuBg.h"
#include "Bs/dBsMenuBingoCard.h"
#include "Bs/dBsMenuBook.h"
#include "Bs/dBsMenuBorrowThingList.h"
#include "Bs/dBsMenuBulletinBoard.h"
#include "Bs/dBsMenuCatalog.h"
#include "Bs/dBsMenuChat.h"
#include "Bs/dBsMenuChest.h"
#include "Bs/dBsMenuCoolbox.h"
#include "Bs/dBsMenuCredit.h"
#include "Bs/dBsMenuEdit.h"
#include "Bs/dBsMenuExplainPlate.h"
#include "Bs/dBsMenuFriendChat.h"
#include "Bs/dBsMenuFriendChatLog.h"
#include "Bs/dBsMenuInputComment.h"
#include "Bs/dBsMenuInteriorEditor.h"
#include "Bs/dBsMenuItem.h"
#include "Bs/dBsMenuItemChange.h"
#include "Bs/dBsMenuItemMannequin.h"
#include "Bs/dBsMenuItemSelect.h"
#include "Bs/dBsMenuLetterStock.h"
#include "Bs/dBsMenuMailSelect.h"
#include "Bs/dBsMenuMailbox.h"
#include "Bs/dBsMenuMain.h"
#include "Bs/dBsMenuMelody.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMiiSelect.h"
#include "Bs/dBsMenuMyDesign.h"
#include "Bs/dBsMenuMyDesignDreamPresent.h"
#include "Bs/dBsMenuMyDesignKeep.h"
#include "Bs/dBsMenuMyDesignSelect.h"
#include "Bs/dBsMenuNfcReader.h"
#include "Bs/dBsMenuPassport.h"
#include "Bs/dBsMenuPassportForFriend.h"
#include "Bs/dBsMenuPassportForGhost.h"
#include "Bs/dBsMenuPassportForPhoto.h"
#include "Bs/dBsMenuQREncoder.h"
#include "Bs/dBsMenuReaction.h"
#include "Bs/dBsMenuRentalHaniwa.h"
#include "Bs/dBsMenuRoomLightSwitch.h"
#include "Bs/dBsMenuSantaBagView.h"
#include "Bs/dBsMenuSendMailLand.h"
#include "Bs/dBsMenuSendMailMe.h"
#include "Bs/dBsMenuSetupTime.h"
#include "Bs/dBsMenuSignList.h"
#include "Bs/dBsMenuTab.h"
#include "Bs/dBsMenuTicketExchange.h"
#include "Bs/dBsMenuTourSelect.h"
#include "Bs/dBsMenuWhatTreeIsThisTree.h"
#include "Bs/dBsMiniGame0Mgr.h"
#include "Bs/dBsMiniGame1Mgr.h"
#include "Bs/dBsModelEffectMgr.h"
#include "Bs/dBsMyDesignEditModel.h"
#include "Bs/dBsNameWindow.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsObjCheckMgr.h"
#include "Bs/dBsObjControl.h"
#include "Bs/dBsOutdoorViewMgr.h"
#include "Bs/dBsPartsSaveMgr.h"
#include "Bs/dBsPikoHanObjMgr.h"
#include "Bs/dBsPlayerMgr.h"
#include "Bs/dBsReturnSaveMgr.h"
#include "Bs/dBsRoot.h"
#include "Bs/dBsSeadParticleDraw2D.h"
#include "Bs/dBsSeadParticleDrawDefault.h"
#include "Bs/dBsSeadParticleDrawFireworks.h"
#include "Bs/dBsSeadParticleDrawFootmark.h"
#include "Bs/dBsSeadParticleDrawMinigame.h"
#include "Bs/dBsSeadParticleMgr.h"
#include "Bs/dBsSealifeMuseumMgr.h"
#include "Bs/dBsShadowMapMgr.h"
#include "Bs/dBsShadowViewMgr.h"
#include "Bs/dBsShootingStarMgr.h"
#include "Bs/dBsShowMgr.h"
#include "Bs/dBsSkb.h"
#include "Bs/dBsSnowBallMgr.h"
#include "Bs/dBsStrcCatalog.h"
#include "Bs/dBsStrcMgr.h"
#include "Bs/dBsTakumiFlowLoader.h"
#include "Bs/dBsTelop.h"
#include "Bs/dBsThunderMgr.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Bs/dBsTitle.h"
#include "Bs/dBsTourBalloonMgr.h"
#include "Bs/dBsTourFieldResMgr.h"
#include "Bs/dBsTourMgr.h"
#include "Bs/dBsTripList.h"
#include "Bs/dBsUpdateSelect.h"
#include "Bs/dBsVillageBalloonMgr.h"
#include "Bs/dBsVrboxAurora.h"
#include "Bs/dBsVrboxCloud.h"
#include "Bs/dBsVrboxCumulonimbus.h"
#include "Bs/dBsVrboxForest.h"
#include "Bs/dBsVrboxRainbow.h"
#include "Bs/dBsVrboxSky.h"
#include "Bs/dBsWaveMgr.h"
#include "Bs/dBsWeatherPaper.h"
#include "Bs/dBsWeatherRain.h"
#include "Bs/dBsWeatherSakura.h"
#include "Bs/dBsWeatherSnow.h"
#include "Npc/dNpcHousePlateTalkRecept.h"
#include "Npc/dNpcWanderTalkRecept.h"
#include "Other/dBoardRecept.h"
#include "Other/dBrochureTalkRecept.h"
#include "Other/dDonationBoxTalkRecept.h"
#include "Other/dIslandHutPlateTalkRecept.h"
#include "Other/dMuseumListRecept.h"
#include "Other/dPosterTalkRecept.h"
#include "Other/dRecycleSignTalkRecept.h"
#include "Other/dRentalHaniwaTalkRecept.h"
#include "Other/dScreenRecept.h"
#include "Other/dServeTimeRecept.h"
#include "Other/dSignRecept.h"
#include "Photo/dBsInvoke.h"
#include "Photo/dPhotoBoxRecept.h"
#include "Sc/dScBoot.h"
#include "Sc/dScStage.h"
#include "Sc/dScStageMiniGame0.h"
#include "Sc/dScStageMiniGame1.h"
#include "Sv/dSvBestFriendList.h"
#include "Sv/dSvHolder.h"
#include "demo/dProc.h"
#include "esc/dAcNpcEscape.h"
#include "esc/dBsEscUkiFishShadowModel.h"
#include "esc/dBsEscUkiModel.h"
#include "escape/dBsActionChainManeger.h"
#include "escape/dBsBeeEffTask.h"
#include "escape/dBsBoatModel.h"
#include "escape/dBsBuildRaftModel.h"
#include "escape/dBsCameraManager.h"
#include "escape/dBsCharaHexSelector.h"
#include "escape/dBsCombineScene.h"
#include "escape/dBsEnemyModel.h"
#include "escape/dBsEscLayoutManager.h"
#include "escape/dBsEscPauseManager.h"
#include "escape/dBsEscapeBgmManager.h"
#include "escape/dBsEscapeBullet.h"
#include "escape/dBsEscapeBulletManager.h"
#include "escape/dBsEscapeEventBattle.h"
#include "escape/dBsEscapeEventBattleEnd.h"
#include "escape/dBsEscapeEventBattleStart.h"
#include "escape/dBsEscapeEventBeforeMove.h"
#include "escape/dBsEscapeEventCampMenu.h"
#include "escape/dBsEscapeEventCheck.h"
#include "escape/dBsEscapeEventCombineTime.h"
#include "escape/dBsEscapeEventCure.h"
#include "escape/dBsEscapeEventDayEnd.h"
#include "escape/dBsEscapeEventDayStart.h"
#include "escape/dBsEscapeEventDispConditions.h"
#include "escape/dBsEscapeEventEncountEnemy.h"
#include "escape/dBsEscapeEventFishShadow.h"
#include "escape/dBsEscapeEventFishing.h"
#include "escape/dBsEscapeEventForceMove.h"
#include "escape/dBsEscapeEventGameClear.h"
#include "escape/dBsEscapeEventGameOver.h"
#include "escape/dBsEscapeEventGetItem.h"
#include "escape/dBsEscapeEventMakeTool.h"
#include "escape/dBsEscapeEventManager.h"
#include "escape/dBsEscapeEventMove.h"
#include "escape/dBsEscapeEventMoveDrawAttack.h"
#include "escape/dBsEscapeEventMoveWait.h"
#include "escape/dBsEscapeEventOpening.h"
#include "escape/dBsEscapeEventRest.h"
#include "escape/dBsEscapeEventSelectMoveDir.h"
#include "escape/dBsEscapeEventSettingTrap.h"
#include "escape/dBsEscapeEventTrap.h"
#include "escape/dBsEscapeEventTurnEnd.h"
#include "escape/dBsEscapeEventTurnStart.h"
#include "escape/dBsEscapeEventUseMedecine2.h"
#include "escape/dBsEscapeEventWait.h"
#include "escape/dBsEscapeEventWindow.h"
#include "escape/dBsEscapeFishingManager.h"
#include "escape/dBsEscapeGameMgr.h"
#include "escape/dBsEscapeMap.h"
#include "escape/dBsEscapeModelBoatShadow.h"
#include "escape/dBsEscapeModelCursor.h"
#include "escape/dBsEscapeModelEvent.h"
#include "escape/dBsEscapeModelPickup.h"
#include "escape/dBsEscapeModelPickupEvent.h"
#include "escape/dBsEscapeModelPickupFlyingItem.h"
#include "escape/dBsEscapeModelPickupKeyItem.h"
#include "escape/dBsEscapeModelPriorityPlayer.h"
#include "escape/dBsEscapeNetManager.h"
#include "escape/dBsEscapeRouletteTotalManager.h"
#include "escape/dBsEscapeScoreManager.h"
#include "escape/dBsEscapeStage.h"
#include "escape/dBsEscapeStageFish.h"
#include "escape/dBsEscapeStageFishEvent.h"
#include "escape/dBsEscapeTitleMgr.h"
#include "escape/dBsEscapeWindowWorldManager.h"
#include "escape/dBsEventWorld.h"
#include "escape/dBsFreeHexCursor.h"
#include "escape/dBsFreeHexSelector.h"
#include "escape/dBsGamepadMenu.h"
#include "escape/dBsPitfallModel.h"
#include "escape/dBsPlayerBase.h"
#include "escape/dBsPlayerManager.h"
#include "escape/dBsPosMoverAsist.h"
#include "esctitle/dBsEscapeTitleModel.h"
#include "esctitle/dBsEscapeTitleModelBoat.h"
#include "fgobj/dProc.h"
#include "font/dBase.h"
#include "minigame0/dBsMiniGame0Bg.h"
#include "script/dBase.h"
#include "oml/framework/dProcessManager.h"

// inline in the factories of the original (RenderGardenFit in the one of BsMenuCamper, its copy 0x0068F584 is in
// script/dRenderGardenItem.cpp; WordFix<21> in the one of BsMenuMapShoppingStreet)
inline script::RenderGardenFit::RenderGardenFit() : RenderGarden(41), m_FontSize(0.0f, 0.0f) {}

namespace script
{
template <>
inline WordFix<21>::WordFix() : WordPtr(m_Buffer, 21)
{
    std::memset(m_Buffer, 0, sizeof(m_Buffer));
    char16* p = m_Buffer;
    u32 i = 21;
    do
    {
        *p++ = WORD_NULL_CHAR;
    } while (--i != 0);
}
} // namespace script

// the constructors of the classes of the CRO modules (inline in the factories of the original; the module sources define
// them too)
inline BsMenuMapIsland::BsMenuMapIsland() : m_Step(0) {}

inline BsMenuMapSelect::BsMenuMapSelect()
    : m_Unknown0xC699(0), m_IsReady(0), m_Unknown0xC69B(0), m_Unknown0xC69C(0), m_Unknown0xC6A0(0), m_Unknown0xC6A4(0)
{
}

inline BsMenuMapLobby::BsMenuMapLobby() : m_Unknown0xB7BB(0), m_Step(0) {}

inline BsMenuMapModelHome::BsMenuMapModelHome()
    : m_Unknown0xEFD5(0), m_Unknown0xEFD6(0), m_Unknown0xEFD7(1), m_Unknown0xEFD8(0), m_Unknown0xEFD9(0),
      m_Unknown0xEFDB(0), m_Unknown0xEFDC(0), m_Unknown0xEFDD(0), m_Unknown0xEFDE(0), m_Unknown0xEFE4(0)
{
}

inline BsMenuMapShoppingStreet::BsMenuMapShoppingStreet()
    : m_Unknown0xCF19(0), m_IsReady(0), m_Unknown0xCF1B(0), m_Unknown0xCF2C(0)
{
    // (no code: always false here, but it decides the registers of the factory)
    m_IsReady = m_Unknown0xCF19 != 0;
    m_Unknown0xCF2D = 0;
    m_Unknown0xCF30 = 0;
}

inline BsMenuCamper::BsMenuCamper()
    : m_Unknown0x480(0), m_Unknown0x484(0), m_Text1(350, 90), m_Unknown0x12AC(0), m_IsCloseRequested(0),
      m_IsMenuBlocked(false), m_Unknown0x12AF(0), m_Unknown0x12B0(0), m_Unknown0x12B1(0), m_Unknown0x12B4(0)
{
    // (no code: always false here, but it decides the code of the members above in the factory)
    m_IsMenuBlocked = m_Unknown0x12AC;
}

inline BsMenuQRReader::BsMenuQRReader()
    : m_NameText(33), m_Unknown0x1308(0), m_Unknown0x1309(0), m_Unknown0x130A(0), m_Unknown0x130B(0),
      m_Unknown0x130C(0), m_Unknown0x130D(0), m_Unknown0x130E(0), m_Unknown0x130F(0), m_Unknown0x1310(0),
      m_Unknown0x1314(0), m_Unknown0x1318(0), m_Unknown0x131C(0), m_Unknown0x1320(0), m_Unknown0x1324(0),
      m_Unknown0x1328(0), m_Unknown0x132C(0)
{
}

// the factories of the classes that are not written yet: their headers cannot construct them (the factories inline
// constructors that are still unknown), so they are only declared here
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeModelPickupKeyItem>();
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeModelPickupFlyingItem>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiPikoHan>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiTreasureHunt>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpExhibitionIn>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpExhibitionOut>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiBalloon>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiBorrowingRace>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiDiving>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiFish>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiFlower>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiFossilDig>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiHideAndSeek>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiInsect>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiMaze>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcNpcSpKotobukiMining>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuAnt>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuFirefly>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcIsMuPillBug>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcCockroach>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcPikoHanObj>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcDowntownAtt>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcDowntownBench>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcDowntownObj>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcPhotoBox>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcDowntownLamp>();
template <>
oml::framework::Process* oml::framework::Process::Create<AcStrcModelHouse>();
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeModelPickupEvent>();
template <>
oml::framework::Process* oml::framework::Process::Create<escape::BsEscapeStageFishEvent>();

namespace {
// the number of entries passed to the ProcessManager (more than the 639 entries of the tables, as in the original)
const s32 PROCESS_TABLE_COUNT = 0x29D;

// PROC_AC_BROCHURE_MSG, the first constant of the .constdata section of this file (0x00887F80). The original defines
// the PROC_ constants here (ours are in Other/dProcName.cpp); ARMCC only puts one of them into the section of the member
// function pointers when a function of the file takes its address.
const ProcName BROCHURE_MSG_NAME = static_cast<ProcName>(168);

// (that function is not known, armlink removed it or it is not identified yet; this one is ours and stands for it)
__attribute__((used)) const ProcName* GetBrochureMsgName()
{
    return &BROCHURE_MSG_NAME;
}
} // namespace

// the class index, the name and the calc / draw priorities of each process class
// 0x00954FD0
oml::framework::ProcessInfo s_ProcessInfos[] = {
    {0, "BsRoot", 0, 639},
    {1, "ScStage", 1, 548},
    {2, "ScStageMiniGame0", 2, 549},
    {3, "ScStageMiniGame1", 3, 550},
    {4, "BsMiniGame0Bg", 4, 615},
    {5, "BsMiniGame0Mgr", 5, 633},
    {6, "BsEscPauseManager", 6, 635},
    {7, "BsEscapeTitleMgr", 7, 634},
    {8, "BsEscapeTitleModel", 8, 424},
    {9, "BsEscapeTitleModelBoat", 9, 425},
    {10, "BsEscapeGameMgr", 10, 636},
    {11, "BsEscapeRouletteTotalManager", 11, 539},
    {12, "BsEscapeBgmManager", 12, 632},
    {13, "BsEscapeBulletManager", 13, 631},
    {14, "BsEscapeNetManager", 14, 630},
    {15, "BsEscapeFishingManager", 15, 629},
    {16, "BsEscapeScoreManager", 16, 628},
    {17, "BsPosMoverAsist", 17, 627},
    {18, "BsPlayerManager", 18, 625},
    {19, "BsPlayerBase", 19, 624},
    {20, "AcNpcEscape", 20, 426},
    {21, "BsBoatModel", 21, 435},
    {22, "BsEscapeModelBoatShadow", 22, 434},
    {23, "BsEscapeModelPriorityPlayer", 23, 436},
    {24, "BsEscapeModelPickup", 24, 427},
    {25, "BsEscapeModelPickupKeyItem", 25, 613},
    {26, "BsEscapeModelPickupFlyingItem", 26, 614},
    {27, "BsEscapeMap", 27, 610},
    {28, "BsEscapeStage", 28, 612},
    {29, "BsCharaHexSelector", 29, 609},
    {30, "BsEscapeModelCursor", 30, 433},
    {31, "BsEnemyModel", 31, 429},
    {32, "BsBeeEffTask", 32, 430},
    {33, "BsPitfallModel", 33, 431},
    {34, "BsEscapeModelEvent", 34, 428},
    {35, "BsEscapeModelPickupEvent", 35, 432},
    {36, "BsEscapeStageFishEvent", 36, 439},
    {37, "BsCameraManager", 37, 626},
    {38, "BsEscLayoutManager", 38, 608},
    {39, "BsEscapeEventManager", 39, 607},
    {40, "BsEscapeWindowWorldManager", 40, 605},
    {41, "BsFreeHexSelector", 41, 604},
    {42, "BsFreeHexCursor", 42, 603},
    {43, "BsEventWorld", 43, 602},
    {44, "BsActionChainManeger", 44, 600},
    {45, "BsBuildRaftModel", 45, 601},
    {46, "BsCombineScene", 46, 599},
    {47, "BsGamepadMenu", 47, 598},
    {48, "BsEscapeEventCheck", 48, 567},
    {49, "BsEscapeEventBeforeMove", 49, 568},
    {50, "BsEscapeEventSelectMoveDir", 50, 569},
    {51, "BsEscapeEventMove", 51, 570},
    {52, "BsEscapeEventMoveWait", 52, 571},
    {53, "BsEscapeEventTurnStart", 53, 572},
    {54, "BsEscapeEventTurnEnd", 54, 573},
    {55, "BsEscapeEventEncountEnemy", 55, 574},
    {56, "BsEscapeEventBattleStart", 56, 575},
    {57, "BsEscapeEventBattle", 57, 576},
    {58, "BsEscapeEventBattleEnd", 58, 577},
    {59, "BsEscapeEventDayStart", 59, 578},
    {60, "BsEscapeEventDayEnd", 60, 579},
    {61, "BsEscapeEventMakeTool", 61, 580},
    {62, "BsEscapeEventCombineTime", 62, 581},
    {63, "BsEscapeEventGetItem", 63, 582},
    {64, "BsEscapeEventGameOver", 64, 583},
    {65, "BsEscapeEventGameClear", 65, 584},
    {66, "BsEscapeEventDispConditions", 66, 585},
    {67, "BsEscapeEventWait", 67, 586},
    {68, "BsEscapeEventFishing", 68, 587},
    {69, "BsEscapeEventTrap", 69, 588},
    {70, "BsEscapeEventCampMenu", 70, 589},
    {71, "BsEscapeEventUseMedecine2", 71, 590},
    {72, "BsEscapeEventRest", 72, 591},
    {73, "BsEscapeEventCure", 73, 592},
    {74, "BsEscapeEventOpening", 74, 593},
    {75, "BsEscapeEventSettingTrap", 75, 594},
    {76, "BsEscapeEventMoveDrawAttack", 76, 595},
    {77, "BsEscapeEventFishShadow", 77, 596},
    {78, "BsEscapeEventForceMove", 78, 597},
    {79, "BsEscapeBullet", 79, 566},
    {80, "BsEscapeStageFish", 80, 611},
    {81, "BsEscUkiModel", 81, 437},
    {82, "BsEscUkiFishShadowModel", 82, 438},
    {83, "BsEscapeEventWindow", 83, 606},
    {84, "BsMiniGame1Mgr", 84, 637},
    {85, "BsAudioLoadSignal", 85, 559},
    {86, "BsWaveMgr", 86, 43},
    {87, "BsOutdoorViewMgr", 87, 42},
    {88, "BsBuoyMgr", 88, 45},
    {89, "BsIndoorViewMgr", 89, 51},
    {90, "BsTourFieldResMgr", 90, 53},
    {91, "BsIndoorPlateMgr", 91, 54},
    {92, "BsArtPlateMgr", 92, 55},
    {93, "BsFossilPlateMgr", 93, 56},
    {94, "AcArtPlate", 94, 57},
    {95, "AcFossilSinglePlate", 95, 58},
    {96, "AcFossilPartsPlate", 96, 59},
    {97, "BsFortuneViewMgr", 97, 47},
    {98, "BsClub444ViewMgr", 98, 60},
    {99, "BsFish0AquariumMgr", 99, 52},
    {100, "BsAquariumMgr", 100, 50},
    {101, "BsCharRoomViewMgr", 101, 61},
    {102, "BsTourMgr", 102, 554},
    {103, "BsBgSeMgr", 103, 62},
    {104, "BsEventMgr", 104, 63},
    {105, "AcPlayer", 105, 297},
    {106, "BsPlayerMgr", 106, 541},
    {107, "BsIndoorDoorSE", 107, 542},
    {108, "BsStrcMgr", 108, 214},
    {109, "AcStrcPlayerHouse", 109, 64},
    {110, "AcStrcPost", 110, 65},
    {111, "AcStrcNpcHouse", 111, 66},
    {112, "AcStrcNpcHousePlate", 112, 67},
    {113, "AcStrcWanderTime", 113, 68},
    {114, "AcStrcFacility", 114, 69},
    {115, "AcStrcOffice", 115, 70},
    {116, "AcStrcTrain", 116, 71},
    {117, "AcStrcBbs", 117, 72},
    {118, "AcStrcBbsBird", 118, 73},
    {119, "AcStrcReset", 119, 74},
    {120, "AcStrcSymboltree", 120, 80},
    {121, "AcStrcTableHarvest", 121, 75},
    {122, "AcStrcCarnivalStage", 122, 76},
    {123, "AcStrcDemoPier", 123, 78},
    {124, "AcStrcPier", 124, 79},
    {125, "AcStrcCountDownBBS", 125, 77},
    {126, "AcStrcCoolerBox", 126, 81},
    {127, "AcStrcBoat", 127, 82},
    {128, "AcStrcFieldObj", 128, 83},
    {129, "AcStrcDowntownAtt", 129, 84},
    {130, "AcStrcDowntownObj", 130, 85},
    {131, "AcStrcPhotoBox", 131, 86},
    {132, "AcStrcPhotoBoxMsg", 132, 87},
    {133, "AcStrcDowntownLamp", 133, 88},
    {134, "AcStrcDowntownBench", 134, 89},
    {135, "AcStrcMuseumListMsg", 135, 90},
    {136, "AcStrcServeTime", 136, 91},
    {137, "AcStrcModelHouse", 137, 92},
    {138, "AcStrcModelHousePlate", 138, 93},
    {139, "AcStrcRecycleShop", 139, 94},
    {140, "AcStrcRecycleShopSign", 140, 95},
    {141, "AcStrcBridge", 141, 96},
    {142, "AcStrcLightHouse", 142, 97},
    {143, "AcStrcTrashBox", 143, 98},
    {144, "AcStrcMyDesignSign", 144, 99},
    {145, "AcStrcSignFlow", 145, 100},
    {146, "AcStrcGeyser", 146, 101},
    {147, "AcStrcScreen", 147, 102},
    {148, "AcStrcScreenFlow", 148, 103},
    {149, "AcStrcDonationBox", 149, 104},
    {150, "AcDonationBoxMsg", 150, 105},
    {151, "AcStrcIslandHut", 151, 106},
    {152, "AcStrcIslandHutPlate", 152, 107},
    {153, "AcStrcRentalHaniwa", 153, 108},
    {154, "AcStrcRentalHaniwaMsg", 154, 109},
    {155, "AcStrcBoard", 155, 110},
    {156, "AcStrcCrossing", 156, 215},
    {157, "AcStrcCampingCar", 157, 216},
    {158, "AcHomeTicketMachine", 158, 217},
    {159, "BsMyDesignEditModel", 159, 111},
    {160, "BsStrcCatalog", 160, 112},
    {161, "BsFlag", 161, 113},
    {162, "BsBuoyString", 162, 44},
    {163, "BsObjControl", 163, 124},
    {164, "AcVersatilePlate", 164, 218},
    {165, "AcVersatileFlow", 165, 219},
    {166, "AcRobjTrain", 166, 220},
    {167, "AcRobjCoolerBox", 167, 221},
    {168, "AcBrochureMsg", 168, 222},
    {169, "AcBrochure", 169, 223},
    {170, "AcRobjHaniwa", 170, 224},
    {171, "AcRobjPinLight", 171, 234},
    {172, "AcRobjProjector", 172, 235},
    {173, "AcRobjRailway", 173, 225},
    {174, "AcRobjGate", 174, 226},
    {175, "AcRobjSewingMachine", 175, 227},
    {176, "AcRobjHighTech", 176, 228},
    {177, "AcRobjSpeaker", 177, 229},
    {178, "AcPosterFlowMsg", 178, 230},
    {179, "AcRobjPoster", 179, 231},
    {180, "AcRobjCatalogMachine", 180, 232},
    {181, "AcRobjPermaMachine", 181, 233},
    {182, "AcRobjResetChair", 182, 236},
    {183, "AcRobjResetTV", 183, 237},
    {184, "AcRobjResetMachine", 184, 238},
    {185, "AcRobjLiveChair", 185, 239},
    {186, "AcRobjPlayerSelect", 186, 240},
    {187, "AcFtr", 187, 244},
    {188, "AcFtrLoop", 188, 245},
    {189, "AcFtrTrigger", 189, 246},
    {190, "AcFtrLoopTrigger", 190, 247},
    {191, "AcFtrSwitch", 191, 248},
    {192, "AcFtrSwitch2", 192, 249},
    {193, "AcFtrFlip", 193, 250},
    {194, "AcFtr2Way", 194, 251},
    {195, "AcFtrFlipSwitch", 195, 252},
    {196, "AcFtrFireWater", 196, 253},
    {197, "AcFtrChair", 197, 254},
    {198, "AcFtrBed", 198, 255},
    {199, "AcFtrChest", 199, 256},
    {200, "AcFtrAudio", 200, 257},
    {201, "AcFtrTV", 201, 258},
    {202, "AcFtrTVFlip", 202, 259},
    {203, "AcFtrHaniwa", 203, 260},
    {204, "AcFtrKiller", 204, 261},
    {205, "AcFtrCloth", 205, 262},
    {206, "AcFtrMyDesignObject", 206, 263},
    {207, "AcFtrInstrument", 207, 264},
    {208, "AcFtrUmbrella", 208, 265},
    {209, "AcFtrOnlyCatalog", 209, 266},
    {210, "AcFtrStand", 210, 267},
    {211, "AcFtrPigBank", 211, 268},
    {212, "AcFtrClock", 212, 269},
    {213, "AcFtrClockDigital", 213, 270},
    {214, "AcFtrPushcart", 214, 271},
    {215, "AcFtrCompass", 215, 272},
    {216, "AcFtrMetronome", 216, 273},
    {217, "AcFtrMonitor", 217, 274},
    {218, "AcFtrChirp", 218, 275},
    {219, "AcFtrTelephone", 219, 276},
    {220, "AcFtrATM", 220, 277},
    {221, "AcFtrBarley", 221, 278},
    {222, "AcFtrRoller", 222, 279},
    {223, "AcFtrRemakeOrgel", 223, 280},
    {224, "AcFtrTheremin", 224, 281},
    {225, "AcFtrBromide", 225, 282},
    {226, "AcFtrMusicJacket", 226, 283},
    {227, "AcFtrTrashBox", 227, 284},
    {228, "AcFtrHouseParts", 228, 285},
    {229, "AcFtrMannequin", 229, 286},
    {230, "AcFtrMiniGame3DS", 230, 287},
    {231, "AcFtrMiniGameWiiU", 231, 288},
    {232, "AcFtrManualBook", 232, 289},
    {233, "AcFtrYutaroLamp", 233, 290},
    {234, "AcFtrTrophy", 234, 291},
    {235, "AcFtrGossipStone", 235, 292},
    {236, "AcObjWallHangBack", 236, 242},
    {237, "AcObjWallHangUnitCursor", 237, 243},
    {238, "BsFtrMgr", 238, 241},
    {239, "BsTourBalloonMgr", 239, 293},
    {240, "BsVillageBalloonMgr", 240, 294},
    {241, "AcBalloon", 241, 560},
    {242, "AcTourBalloon", 242, 561},
    {243, "BsFogMgr", 243, 30},
    {244, "BsEscapeFogMgr", 244, 31},
    {245, "BsLightMgr", 245, 1},
    {246, "BsLightAmbient", 246, 2},
    {247, "BsLightAmbientFix", 247, 3},
    {248, "BsLightAmbientFixDemo", 248, 4},
    {249, "BsLightDiffuseInObj", 249, 5},
    {250, "BsLightDiffuseInBg", 250, 6},
    {251, "BsLightDiffuseOutObj", 251, 7},
    {252, "BsLightDiffuseOutBg", 252, 8},
    {253, "BsLightFixDemo", 253, 9},
    {254, "BsLightFixParam", 254, 10},
    {255, "BsLightSpot", 255, 11},
    {256, "BsLightHemiSphereFix", 256, 12},
    {257, "BsLightHemiSphereFixDemo", 257, 13},
    {258, "BsLightHemiSphereIn", 258, 14},
    {259, "BsLightHemiSphereOut", 259, 15},
    {260, "BsLightPointFix", 260, 16},
    {261, "BsLightDiffuseCatalog", 261, 17},
    {262, "BsLightAmbientCatalog", 262, 18},
    {263, "BsLightHemiSphereCatalog", 263, 19},
    {264, "BsLightDiffuseClub", 264, 20},
    {265, "BsLightAmbientClub", 265, 21},
    {266, "BsLightHemiSphereClub", 266, 22},
    {267, "BsLightDiffuseShowroom", 267, 23},
    {268, "BsLightHemiSphereShowroom", 268, 24},
    {269, "BsLightDiffuseDarkroom", 269, 25},
    {270, "BsLightHemiSphereDarkroom", 270, 26},
    {271, "BsAmiiboCamera", 271, 27},
    {272, "BsAmiiboPhotoMgr", 272, 28},
    {273, "BsMenuAmiiboShutter", 273, 29},
    {274, "BsVrboxSky", 274, 32},
    {275, "BsVrboxRainbow", 275, 33},
    {276, "BsVrboxAurora", 276, 34},
    {277, "BsVrboxCumulonimbus", 277, 35},
    {278, "BsVrboxCloud", 278, 39},
    {279, "BsVrboxForest", 279, 41},
    {280, "BsFireworkMgr", 280, 36},
    {281, "BsShootingStarMgr", 281, 37},
    {282, "BsThunderMgr", 282, 38},
    {283, "BsWeatherRain", 283, 617},
    {284, "BsWeatherSnow", 284, 618},
    {285, "BsWeatherSakura", 285, 619},
    {286, "BsWeatherPaper", 286, 620},
    {287, "BsInsectFieldMgr", 287, 116},
    {288, "BsInsectMuseumMgr", 288, 117},
    {289, "BsFishFieldMgr", 289, 118},
    {290, "BsFishMuseumMgr", 290, 119},
    {291, "BsSealifeMuseumMgr", 291, 120},
    {292, "BsShowMgr", 292, 121},
    {293, "AcIsFdAnt", 293, 445},
    {294, "AcIsFdBeetle", 294, 446},
    {295, "AcIsFdButterfly", 295, 447},
    {296, "AcIsFdCastOffSkin", 296, 448},
    {297, "AcIsFdCicada", 297, 449},
    {298, "AcIsFdDragonfly", 298, 450},
    {299, "AcIsFdFeather", 299, 451},
    {300, "AcIsFdFirefly", 300, 452},
    {301, "AcIsFdFlea", 301, 453},
    {302, "AcIsFdFlower", 302, 454},
    {303, "AcIsFdFly", 303, 455},
    {304, "AcIsFdHermitCrab", 304, 456},
    {305, "AcIsFdHoneyBee", 305, 457},
    {306, "AcIsFdHornet", 306, 458},
    {307, "AcIsFdLeaf", 307, 459},
    {308, "AcIsFdLocust", 308, 460},
    {309, "AcIsFdMoleCricket", 309, 461},
    {310, "AcIsFdMosquito", 310, 462},
    {311, "AcIsFdMoth", 311, 463},
    {312, "AcIsFdPillBug", 312, 464},
    {313, "AcIsFdScorpion", 313, 465},
    {314, "AcIsFdSeaSlater", 314, 466},
    {315, "AcIsFdSnowCrystal", 315, 467},
    {316, "AcIsFdSpider", 316, 468},
    {317, "AcIsFdStump", 317, 469},
    {318, "AcIsFdTigerBeetle", 318, 470},
    {319, "AcIsFdTumblebug", 319, 471},
    {320, "AcIsFdWaterBeetle", 320, 472},
    {321, "AcIsFdWaterStrider", 321, 473},
    {322, "AcIsMuAnt", 322, 474},
    {323, "AcIsMuBeetle", 323, 475},
    {324, "AcIsMuButterfly", 324, 476},
    {325, "AcIsMuCastOffSkin", 325, 477},
    {326, "AcIsMuCicada", 326, 478},
    {327, "AcIsMuDragonfly", 327, 479},
    {328, "AcIsMuFeather", 328, 480},
    {329, "AcIsMuFirefly", 329, 481},
    {330, "AcIsMuFlea", 330, 482},
    {331, "AcIsMuFlower", 331, 483},
    {332, "AcIsMuFly", 332, 484},
    {333, "AcIsMuHermitCrab", 333, 485},
    {334, "AcIsMuHoneyBee", 334, 486},
    {335, "AcIsMuHornet", 335, 487},
    {336, "AcIsMuLeaf", 336, 488},
    {337, "AcIsMuLocust", 337, 489},
    {338, "AcIsMuMoleCricket", 338, 490},
    {339, "AcIsMuMosquito", 339, 491},
    {340, "AcIsMuMoth", 340, 492},
    {341, "AcIsMuPillBug", 341, 493},
    {342, "AcIsMuScorpion", 342, 494},
    {343, "AcIsMuSeaSlater", 343, 495},
    {344, "AcIsMuSnowCrystal", 344, 496},
    {345, "AcIsMuSpider", 345, 497},
    {346, "AcIsMuStump", 346, 498},
    {347, "AcIsMuTigerBeetle", 347, 499},
    {348, "AcIsMuTumblebug", 348, 500},
    {349, "AcIsMuWaterBeetle", 349, 501},
    {350, "AcIsMuWaterStrider", 350, 502},
    {351, "AcFsFdShadow", 351, 503},
    {352, "AcFsMuObjColBase", 352, 526},
    {353, "AcFsMuDefault", 353, 504},
    {354, "AcFsMuBaseMove", 354, 505},
    {355, "AcFsMuBaseMoveSea", 355, 506},
    {356, "AcFsMuPiranha", 356, 507},
    {357, "AcFsMuFast", 357, 508},
    {358, "AcFsMuFlatfish", 358, 509},
    {359, "AcFsMuCarp", 359, 510},
    {360, "AcFsMuEel", 360, 512},
    {361, "AcFsMuFloat", 361, 513},
    {362, "AcFsMuKeepSwimming", 362, 514},
    {363, "AcFsMuRay", 363, 515},
    {364, "AcFsMuPufferfish", 364, 516},
    {365, "AcFsMuShark", 365, 517},
    {366, "AcFsMuSoftShelledTurtle", 366, 518},
    {367, "AcFsMuSunfish", 367, 519},
    {368, "AcFsMuSquid", 368, 520},
    {369, "AcFsMuWander", 369, 521},
    {370, "AcFsMuMoray", 370, 522},
    {371, "AcFsMuOarfish", 371, 523},
    {372, "AcFsMuObjLotus", 372, 524},
    {373, "AcFsMuFrog", 373, 525},
    {374, "AcFsMuCylinder", 374, 511},
    {375, "AcFsMuSeaCrab", 375, 528},
    {376, "AcFsMuSeaCrabSp", 376, 529},
    {377, "AcFsMuSeaLobster", 377, 530},
    {378, "AcFsMuSeaShrimp", 378, 531},
    {379, "AcFsMuSeaScallop", 379, 532},
    {380, "AcFsMuSeaMollusc", 380, 533},
    {381, "AcFsMuSeaConger", 381, 534},
    {382, "AcFsMuSeaSimple", 382, 535},
    {383, "AcFsMuObjSimple", 383, 527},
    {384, "AcObjectShow", 384, 536},
    {385, "BsCockroachMgr", 385, 122},
    {386, "AcCockroach", 386, 537},
    {387, "BsPikoHanObjMgr", 387, 123},
    {388, "AcPikoHanObj", 388, 538},
    {389, "AcInsectFishPlate", 389, 213},
    {390, "BsNpcMgr", 390, 298},
    {391, "AcNpcDemoDoll", 391, 299},
    {392, "AcNpcDemoDollSp", 392, 300},
    {393, "AcNpcDemoDollPlayer", 393, 303},
    {394, "AcNpcTopsChangeDemoDollSp", 394, 301},
    {395, "AcNpcKotobukiDemoDollSp", 395, 302},
    {396, "AcNpcBoardingDemoDollSp", 396, 304},
    {397, "AcNpcBoardingDemoDollPlayer", 397, 305},
    {398, "AcNpcDemoDollAmiiboCamera", 398, 306},
    {399, "AcNpcDemoDollAmiiboCameraSp", 399, 307},
    {400, "AcNpcDemoDollAmiiboCameraPlayer", 400, 308},
    {401, "AcNpcIn", 401, 310},
    {402, "AcNpcOut", 402, 309},
    {403, "AcNpcPlayerGhost", 403, 311},
    {404, "AcNpcDt", 404, 312},
    {405, "AcNpcApril", 405, 313},
    {406, "AcNpcSpAsami", 406, 314},
    {407, "AcNpcSpBerlina", 407, 315},
    {408, "AcNpcSpCafeTalk", 408, 316},
    {409, "AcNpcSpCleaning", 409, 317},
    {410, "AcNpcSpCleaningVisit", 410, 318},
    {411, "AcNpcSpDJKK", 411, 319},
    {412, "AcNpcSpDream", 412, 320},
    {413, "AcNpcSpExhibitionIn", 413, 321},
    {414, "AcNpcSpExhibitionOut", 414, 322},
    {415, "AcNpcSpFortuneteller", 415, 406},
    {416, "AcNpcSpFrankrin", 416, 323},
    {417, "AcNpcSpFuta", 417, 324},
    {418, "AcNpcSpGraceOut", 418, 325},
    {419, "AcNpcSpHonma", 419, 326},
    {420, "AcNpcSpKappeisKidOne", 420, 327},
    {421, "AcNpcSpJingle", 421, 328},
    {422, "AcNpcSpJonny", 422, 329},
    {423, "AcNpcSpRacketsanIn", 423, 330},
    {424, "AcNpcSpRakosuke", 424, 331},
    {425, "AcNpcSpResetsan", 425, 332},
    {426, "AcNpcSpResetsanIn", 426, 333},
    {427, "AcNpcSpRollan", 427, 334},
    {428, "AcNpcSpPalloncino", 428, 335},
    {429, "AcNpcSpKaburiba", 429, 345},
    {430, "AcNpcSpKappei", 430, 346},
    {431, "AcNpcSpKameyama", 431, 347},
    {432, "AcNpcSpKameyamaTent", 432, 348},
    {433, "AcNpcSpKotobukiAnnounce", 433, 349},
    {434, "AcNpcSpKotobukiHideAndSeek", 434, 356},
    {435, "AcNpcSpKotobukiFlower", 435, 355},
    {436, "AcNpcSpKotobukiFish", 436, 353},
    {437, "AcNpcSpKotobukiInsect", 437, 357},
    {438, "AcNpcSpKotobukiBalloon", 438, 350},
    {439, "AcNpcSpKotobukiBorrowingRace", 439, 351},
    {440, "AcNpcSpKotobukiDiving", 440, 352},
    {441, "AcNpcSpKotobukiFossilDig", 441, 354},
    {442, "AcNpcSpKotobukiMaze", 442, 358},
    {443, "AcNpcSpKotobukiMining", 443, 359},
    {444, "AcNpcSpKotobukiPikoHan", 444, 360},
    {445, "AcNpcSpKotobukiTreasureHunt", 445, 361},
    {446, "AcNpcSpMaiko", 446, 362},
    {447, "AcNpcSpMaster", 447, 363},
    {448, "AcNpcSpMysteryCat", 448, 364},
    {449, "AcNpcSpPreSisyo", 449, 365},
    {450, "AcNpcSpPlSelect", 450, 366},
    {451, "AcNpcSpPrologueTanukichi", 451, 367},
    {452, "AcNpcSpSecretaryEvent", 452, 368},
    {453, "AcNpcSpSecretaryGpEvent", 453, 369},
    {454, "AcNpcSpSecretaryIn", 454, 370},
    {455, "AcNpcSpSecretaryOut", 455, 371},
    {456, "AcNpcSpSecretaryPlantTree", 456, 372},
    {457, "AcNpcSpSecretaryPWorks", 457, 373},
    {458, "AcNpcSpSecretaryCeremony", 458, 374},
    {459, "AcNpcSpSecretaryAnniversary", 459, 375},
    {460, "AcNpcSpSecretaryTutorial", 460, 376},
    {461, "AcNpcSpSecretaryTutorialWP", 461, 377},
    {462, "AcNpcSpSecretaryCompass", 462, 378},
    {463, "AcNpcSpSeiichi", 463, 379},
    {464, "AcNpcSpSisyo", 464, 380},
    {465, "AcNpcSpStationMaster", 465, 381},
    {466, "AcNpcSpTotakeke", 466, 383},
    {467, "AcNpcSpTrain", 467, 384},
    {468, "AcNpcSpPerioNormal", 468, 336},
    {469, "AcNpcSpPerioSpecial", 469, 337},
    {470, "AcNpcSpPerioTutorial", 470, 338},
    {471, "AcNpcSpPerioWarning", 471, 339},
    {472, "AcNpcSpPeriko", 472, 340},
    {473, "AcNpcSpPerimi", 473, 341},
    {474, "AcNpcSpPumpking", 474, 342},
    {475, "AcNpcSpPumpkingPre", 475, 343},
    {476, "AcNpcSpPyontarou", 476, 344},
    {477, "AcNpcSpUomasa", 477, 385},
    {478, "AcNpcSpUomasaTent", 478, 386},
    {479, "AcNpcSpShopCatherine", 479, 387},
    {480, "AcNpcSpShopCamp", 480, 388},
    {481, "AcNpcSpShopFuko", 481, 389},
    {482, "AcNpcSpShopGrace", 482, 391},
    {483, "AcNpcSpShopIsland", 483, 392},
    {484, "AcNpcSpShopKinuyo", 484, 394},
    {485, "AcNpcSpShopKate", 485, 393},
    {486, "AcNpcSpShopGardening", 486, 390},
    {487, "AcNpcSpShopPoliceA", 487, 395},
    {488, "AcNpcSpShopPoliceB", 488, 396},
    {489, "AcNpcSpShopRecycle", 489, 397},
    {490, "AcNpcSpShopRemake", 490, 398},
    {491, "AcNpcSpShopShoes", 491, 399},
    {492, "AcNpcSpShopTanukichi", 492, 401},
    {493, "AcNpcSpShopTubukichi", 493, 402},
    {494, "AcNpcSpShopMamekichi", 494, 403},
    {495, "AcNpcSpShopTunekichi", 495, 404},
    {496, "AcNpcSpTunekichiEvent", 496, 382},
    {497, "AcNpcSpTourDesk", 497, 407},
    {498, "AcNpcSpYutarou", 498, 408},
    {499, "AcNpcSpYutarouVisit", 499, 409},
    {500, "AcNpcSpTakumiRealEstate", 500, 405},
    {501, "AcNpcSpManualImport", 501, 410},
    {502, "AcNpcSpSecretaryTakumiImport", 502, 411},
    {503, "AcNpcSpSeniorTakumiImport", 503, 412},
    {504, "AcNpcSpSecretaryUpdateTrain", 504, 413},
    {505, "AcNpcSpTakumiChipTutorial", 505, 414},
    {506, "AcNpcSpExchangeMaster", 506, 415},
    {507, "AcNpcSpExchangeReset", 507, 416},
    {508, "AcNpcTour", 508, 417},
    {509, "AcNpcCamp", 509, 418},
    {510, "AcNpcAutoCamp", 510, 419},
    {511, "AcNpcAutoCampOut", 511, 420},
    {512, "BsAutoCampBirdMgr", 512, 421},
    {513, "AcAutoCampBird", 513, 422},
    {514, "AcAutoCampEntrySignboard", 514, 423},
    {515, "BsSnowBallMgr", 515, 441},
    {516, "AcSnowBall", 516, 440},
    {517, "BsGeneralObj", 517, 442},
    {518, "BsCafeCupIn", 518, 443},
    {519, "AcPhotoMgr", 519, 444},
    {520, "BsGrowUp", 520, 544},
    {521, "BsCfl", 521, 296},
    {522, "ScBoot", 522, 547},
    {523, "ScriptBase", 523, 551},
    {524, "FontBase", 524, 553},
    {525, "PhotoBsInvoke", 525, 552},
    {526, "BsCamera", 526, 0},
    {527, "BsShadowViewMgr", 527, 48},
    {528, "BsShadowMapMgr", 528, 49},
    {529, "BsObjCheckMgr", 529, 543},
    {530, "BsTitle", 530, 545},
    {531, "BsNameWindow", 531, 546},
    {532, "BsSvMgr", 532, 555},
    {533, "BsMenuMgr", 533, 125},
    {534, "BsHandCursor", 534, 165},
    {535, "BsMenuMain", 535, 126},
    {536, "BsMenuTab", 536, 127},
    {537, "BsMenuMap", 537, 128},
    {538, "BsMenuMapVillage", 538, 129},
    {539, "BsMenuMapSelect", 539, 130},
    {540, "BsMenuMapIsland", 540, 131},
    {541, "BsMenuMapLobby", 541, 132},
    {542, "BsMenuMapShoppingStreet", 542, 133},
    {543, "BsMenuMapModelHome", 543, 134},
    {544, "BsMenuItem", 544, 135},
    {545, "BsMenuBook", 545, 136},
    {546, "BsMenuMyDesign", 546, 137},
    {547, "BsMenuMyDesignSelect", 547, 138},
    {548, "BsMenuMyDesignKeep", 548, 139},
    {549, "BsMenuPassport", 549, 140},
    {550, "BsMenuPassportForFriend", 550, 141},
    {551, "BsMenuPassportForGhost", 551, 142},
    {552, "BsMenuPassportForPhoto", 552, 143},
    {553, "BsTimeBelWindow", 553, 144},
    {554, "BsMenuItemChange", 554, 146},
    {555, "BsMenuItemSelect", 555, 145},
    {556, "BsMenuItemMannequin", 556, 147},
    {557, "BsMenuSetupTime", 557, 148},
    {558, "BsMenuAtm", 558, 149},
    {559, "BsMenuNumberInput", 559, 150},
    {560, "BsMenuChest", 560, 151},
    {561, "BsMenuCoolbox", 561, 152},
    {562, "BsMenuRentalHaniwa", 562, 153},
    {563, "BsMenuSendMailLand", 563, 154},
    {564, "BsMenuSendMailMe", 564, 155},
    {565, "BsMenuMailbox", 565, 160},
    {566, "BsMenuMailSelect", 566, 161},
    {567, "BsMenuLetter", 567, 156},
    {568, "BsMenuLetterEditer", 568, 157},
    {569, "BsMenuLetterStock", 569, 158},
    {570, "BsMenuLetterMgr", 570, 159},
    {571, "BsMenuBbsEditer", 571, 162},
    {572, "BsMenuBbsMgr", 572, 163},
    {573, "BsMenuBulletinBoard", 573, 164},
    {574, "BsSkb", 574, 166},
    {575, "BsMenuChat", 575, 167},
    {576, "BsBalloonChat", 576, 168},
    {577, "BsTelop", 577, 169},
    {578, "BsMenuAudioPlayerMgr", 578, 170},
    {579, "BsMenuAudioPlayer", 579, 171},
    {580, "BsMenuBestFriendRegister", 580, 172},
    {581, "BsMenuSantaBagView", 581, 173},
    {582, "BsMenuSantaBagSelect", 582, 174},
    {583, "BsMenuBingoCard", 583, 175},
    {584, "BsMenuExplainPlate", 584, 176},
    {585, "BsMenuInputComment", 585, 177},
    {586, "BsMenuBorrowThingList", 586, 178},
    {587, "BsMenuSignList", 587, 179},
    {588, "BsMenuCredit", 588, 180},
    {589, "BsMenuWhatTreeIsThisTree", 589, 181},
    {590, "BsMenuBestFriendListMgr", 590, 182},
    {591, "BsMenuBestFriendList", 591, 183},
    {592, "BsMenuFriendChat", 592, 184},
    {593, "BsMenuFriendChatLog", 593, 185},
    {594, "BsMenuRoomLightSwitch", 594, 186},
    {595, "BsTripList", 595, 187},
    {596, "BsMenuMiiSelect", 596, 188},
    {597, "BsMenuMelody", 597, 189},
    {598, "BsMenuEdit", 598, 190},
    {599, "BsMenuQRReader", 599, 191},
    {600, "BsMenuCatalog", 600, 193},
    {601, "BsMenuReaction", 601, 197},
    {602, "BsMenuTourSelect", 602, 198},
    {603, "BsMenuAreaSelect", 603, 199},
    {604, "BsMenuAreaResult", 604, 200},
    {605, "BsMenuQREncoder", 605, 201},
    {606, "BsMenuModelHomeBoard", 606, 202},
    {607, "BsMenuMyDesignDreamPresent", 607, 203},
    {608, "BsMenuBg", 608, 205},
    {609, "BsMenuRoomMgr", 609, 206},
    {610, "BsMenuNfcReader", 610, 204},
    {611, "BsCommonDialog", 611, 192},
    {612, "BsMenuCamper", 612, 207},
    {613, "BsMenuInteriorEditor", 613, 208},
    {614, "BsMenuRandomHeadsUp", 614, 209},
    {615, "BsMenuTicketExchange", 615, 210},
    {616, "BsMenuAmiiboPhoto", 616, 211},
    {617, "BsMenuAppraiser", 617, 212},
    {618, "BsMyDesignSaveMgr", 618, 194},
    {619, "BsMailSaveMgr", 619, 195},
    {620, "BsBestFriendSaveMgr", 620, 196},
    {621, "BsSvDemo", 621, 556},
    {622, "BsHandItem", 622, 115},
    {623, "BsFgProc", 623, 46},
    {624, "AcObjUnitCursor", 624, 295},
    {625, "BsGrRenderer", 625, 540},
    {626, "BsReturnSaveMgr", 626, 557},
    {627, "BsDemoProc", 627, 558},
    {628, "BsDemoCancelMgr", 628, 562},
    {629, "BsIncludeSave", 629, 563},
    {630, "BsUpdateSelect", 630, 564},
    {631, "BsTakumiFlowLoader", 631, 565},
    {632, "BsSeadParticleMgr", 632, 623},
    {633, "BsSeadParticleDrawDefault", 633, 621},
    {634, "BsSeadParticleDrawFootmark", 634, 114},
    {635, "BsSeadParticleDrawFireworks", 635, 40},
    {636, "BsSeadParticleDrawMinigame", 636, 622},
    {637, "BsSeadParticleDraw2D", 637, 638},
    {638, "BsModelEffectMgr", 638, 616},
};

// the factory of each process class (all destroyed by Process::Destroy)
// 0x00956DC4
oml::framework::ProcessFactory s_ProcessFactories[] = {
    {&oml::framework::Process::Create<BsRoot>, &oml::framework::Process::Destroy}, // 0x007F2F3C (instance)
    {&oml::framework::Process::Create<ScStage>, &oml::framework::Process::Destroy}, // 0x007F31BC (instance)
    {&oml::framework::Process::Create<ScStageMiniGame0>, &oml::framework::Process::Destroy}, // 0x007F03F0 (instance)
    {&oml::framework::Process::Create<ScStageMiniGame1>, &oml::framework::Process::Destroy}, // 0x007F042C (instance)
    {&oml::framework::Process::Create<minigame0::BsMiniGame0Bg>, &oml::framework::Process::Destroy}, // 0x007F4B94 (instance)
    {&oml::framework::Process::Create<BsMiniGame0Mgr>, &oml::framework::Process::Destroy}, // 0x007EECCC (instance)
    {&oml::framework::Process::Create<escape::BsEscPauseManager>, &oml::framework::Process::Destroy}, // 0x007F3F08 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeTitleMgr>, &oml::framework::Process::Destroy}, // 0x007F3EE4 (instance)
    {&oml::framework::Process::Create<esctitle::BsEscapeTitleModel>, &oml::framework::Process::Destroy}, // 0x007F4918 (instance)
    {&oml::framework::Process::Create<esctitle::BsEscapeTitleModelBoat>, &oml::framework::Process::Destroy}, // 0x007F494C (instance)
    {&oml::framework::Process::Create<escape::BsEscapeGameMgr>, &oml::framework::Process::Destroy}, // 0x007F3E2C (instance)
    {&oml::framework::Process::Create<escape::BsEscapeRouletteTotalManager>, &oml::framework::Process::Destroy}, // 0x007F4884 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeBgmManager>, &oml::framework::Process::Destroy}, // 0x007F40A0 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeBulletManager>, &oml::framework::Process::Destroy}, // 0x007F436C (instance)
    {&oml::framework::Process::Create<escape::BsEscapeNetManager>, &oml::framework::Process::Destroy}, // 0x007F4130 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeFishingManager>, &oml::framework::Process::Destroy}, // 0x007F4524 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeScoreManager>, &oml::framework::Process::Destroy}, // 0x007F434C (instance)
    {&oml::framework::Process::Create<escape::BsPosMoverAsist>, &oml::framework::Process::Destroy}, // 0x007F3E90 (instance)
    {&oml::framework::Process::Create<escape::BsPlayerManager>, &oml::framework::Process::Destroy}, // 0x007F3E6C (instance)
    {&oml::framework::Process::Create<escape::BsPlayerBase>, &oml::framework::Process::Destroy}, // 0x007F3D44 (instance)
    {&oml::framework::Process::Create<esc::AcNpcEscape>, &oml::framework::Process::Destroy}, // 0x007F3BAC (instance)
    {&oml::framework::Process::Create<escape::BsBoatModel>, &oml::framework::Process::Destroy}, // 0x007F3C98 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeModelBoatShadow>, &oml::framework::Process::Destroy}, // 0x007F45E0 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeModelPriorityPlayer>, &oml::framework::Process::Destroy}, // 0x007F4850 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeModelPickup>, &oml::framework::Process::Destroy}, // 0x007F4210 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeModelPickupKeyItem>, &oml::framework::Process::Destroy}, // 0x007F4794 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeModelPickupFlyingItem>, &oml::framework::Process::Destroy}, // 0x007F48A4 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeMap>, &oml::framework::Process::Destroy}, // 0x007F3CBC (instance)
    {&oml::framework::Process::Create<escape::BsEscapeStage>, &oml::framework::Process::Destroy}, // 0x007F3D68 (instance)
    {&oml::framework::Process::Create<escape::BsCharaHexSelector>, &oml::framework::Process::Destroy}, // 0x007F405C (instance)
    {&oml::framework::Process::Create<escape::BsEscapeModelCursor>, &oml::framework::Process::Destroy}, // 0x007F41DC (instance)
    {&oml::framework::Process::Create<escape::BsEnemyModel>, &oml::framework::Process::Destroy}, // 0x007F3D00 (instance)
    {&oml::framework::Process::Create<escape::BsBeeEffTask>, &oml::framework::Process::Destroy}, // 0x007F3CE0 (instance)
    {&oml::framework::Process::Create<escape::BsPitfallModel>, &oml::framework::Process::Destroy}, // 0x007F3DEC (instance)
    {&oml::framework::Process::Create<escape::BsEscapeModelEvent>, &oml::framework::Process::Destroy}, // 0x007F40F4 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeModelPickupEvent>, &oml::framework::Process::Destroy}, // 0x007F46B8 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeStageFishEvent>, &oml::framework::Process::Destroy}, // 0x007F4544 (instance)
    {&oml::framework::Process::Create<escape::BsCameraManager>, &oml::framework::Process::Destroy}, // 0x007F3E0C (instance)
    {&oml::framework::Process::Create<escape::BsEscLayoutManager>, &oml::framework::Process::Destroy}, // 0x007F407C (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventManager>, &oml::framework::Process::Destroy}, // 0x007F42C4 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeWindowWorldManager>, &oml::framework::Process::Destroy}, // 0x007F47DC (instance)
    {&oml::framework::Process::Create<escape::BsFreeHexSelector>, &oml::framework::Process::Destroy}, // 0x007F403C (instance)
    {&oml::framework::Process::Create<escape::BsFreeHexCursor>, &oml::framework::Process::Destroy}, // 0x007F3E4C (instance)
    {&oml::framework::Process::Create<escape::BsEventWorld>, &oml::framework::Process::Destroy}, // 0x007F3D20 (instance)
    {&oml::framework::Process::Create<escape::BsActionChainManeger>, &oml::framework::Process::Destroy}, // 0x007F4250 (instance)
    {&oml::framework::Process::Create<escape::BsBuildRaftModel>, &oml::framework::Process::Destroy}, // 0x007F3EB0 (instance)
    {&oml::framework::Process::Create<escape::BsCombineScene>, &oml::framework::Process::Destroy}, // 0x007F3DAC (instance)
    {&oml::framework::Process::Create<escape::BsGamepadMenu>, &oml::framework::Process::Destroy}, // 0x007F3D8C (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventCheck>, &oml::framework::Process::Destroy}, // 0x007F40C0 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventBeforeMove>, &oml::framework::Process::Destroy}, // 0x007F4578 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventSelectMoveDir>, &oml::framework::Process::Destroy}, // 0x007F4774 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventMove>, &oml::framework::Process::Destroy}, // 0x007F3F60 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventMoveWait>, &oml::framework::Process::Destroy}, // 0x007F4448 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventTurnStart>, &oml::framework::Process::Destroy}, // 0x007F44F0 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventTurnEnd>, &oml::framework::Process::Destroy}, // 0x007F4318 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventEncountEnemy>, &oml::framework::Process::Destroy}, // 0x007F470C (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventBattleStart>, &oml::framework::Process::Destroy}, // 0x007F461C (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventBattle>, &oml::framework::Process::Destroy}, // 0x007F4154 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventBattleEnd>, &oml::framework::Process::Destroy}, // 0x007F4468 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventDayStart>, &oml::framework::Process::Destroy}, // 0x007F43C0 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventDayEnd>, &oml::framework::Process::Destroy}, // 0x007F4188 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventMakeTool>, &oml::framework::Process::Destroy}, // 0x007F4414 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventCombineTime>, &oml::framework::Process::Destroy}, // 0x007F4650 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventGetItem>, &oml::framework::Process::Destroy}, // 0x007F42A4 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventGameOver>, &oml::framework::Process::Destroy}, // 0x007F43E0 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventGameClear>, &oml::framework::Process::Destroy}, // 0x007F44BC (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventDispConditions>, &oml::framework::Process::Destroy}, // 0x007F47FC (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventWait>, &oml::framework::Process::Destroy}, // 0x007F3FE8 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventFishing>, &oml::framework::Process::Destroy}, // 0x007F4270 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventTrap>, &oml::framework::Process::Destroy}, // 0x007F3FC8 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventCampMenu>, &oml::framework::Process::Destroy}, // 0x007F438C (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventUseMedecine2>, &oml::framework::Process::Destroy}, // 0x007F4740 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventRest>, &oml::framework::Process::Destroy}, // 0x007F3F94 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventCure>, &oml::framework::Process::Destroy}, // 0x007F3F2C (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventOpening>, &oml::framework::Process::Destroy}, // 0x007F42E4 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventSettingTrap>, &oml::framework::Process::Destroy}, // 0x007F4684 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventMoveDrawAttack>, &oml::framework::Process::Destroy}, // 0x007F4830 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventFishShadow>, &oml::framework::Process::Destroy}, // 0x007F45AC (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventForceMove>, &oml::framework::Process::Destroy}, // 0x007F4488 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeBullet>, &oml::framework::Process::Destroy}, // 0x007F3DCC (instance)
    {&oml::framework::Process::Create<escape::BsEscapeStageFish>, &oml::framework::Process::Destroy}, // 0x007F401C (instance)
    {&oml::framework::Process::Create<esc::BsEscUkiModel>, &oml::framework::Process::Destroy}, // 0x007F3BD0 (instance)
    {&oml::framework::Process::Create<esc::BsEscUkiFishShadowModel>, &oml::framework::Process::Destroy}, // 0x007F3BF0 (instance)
    {&oml::framework::Process::Create<escape::BsEscapeEventWindow>, &oml::framework::Process::Destroy}, // 0x007F41BC (instance)
    {&oml::framework::Process::Create<BsMiniGame1Mgr>, &oml::framework::Process::Destroy}, // 0x007EECF0 (instance)
    {&oml::framework::Process::Create<BsAudioLoadSignal>, &oml::framework::Process::Destroy}, // 0x007F0888 (instance)
    {&oml::framework::Process::Create<BsWaveMgr>, &oml::framework::Process::Destroy}, // 0x007F3B8C (instance)
    {&oml::framework::Process::Create<BsOutdoorViewMgr>, &oml::framework::Process::Destroy}, // 0x007F03A8 (instance)
    {&oml::framework::Process::Create<BsBuoyMgr>, &oml::framework::Process::Destroy}, // 0x007F37B4 (instance)
    {&oml::framework::Process::Create<BsIndoorViewMgr>, &oml::framework::Process::Destroy}, // 0x007EF5E8 (instance)
    {&oml::framework::Process::Create<BsTourFieldResMgr>, &oml::framework::Process::Destroy}, // 0x007F0C88 (instance)
    {&oml::framework::Process::Create<BsIndoorPlateMgr>, &oml::framework::Process::Destroy}, // 0x007F0138 (instance)
    {&oml::framework::Process::Create<BsArtPlateMgr>, &oml::framework::Process::Destroy}, // 0x007EDFA0 (instance)
    {&oml::framework::Process::Create<BsFossilPlateMgr>, &oml::framework::Process::Destroy}, // 0x007F0118 (instance)
    {&oml::framework::Process::Create<AcArtPlate>, &oml::framework::Process::Destroy}, // 0x007EBC40 (instance)
    {&oml::framework::Process::Create<AcFossilSinglePlate>, &oml::framework::Process::Destroy}, // 0x007F14A8 (instance)
    {&oml::framework::Process::Create<AcFossilPartsPlate>, &oml::framework::Process::Destroy}, // 0x007F0CAC (instance)
    {&oml::framework::Process::Create<BsFortuneViewMgr>, &oml::framework::Process::Destroy}, // 0x007F00F4 (instance)
    {&oml::framework::Process::Create<BsClub444ViewMgr>, &oml::framework::Process::Destroy}, // 0x007F00D4 (instance)
    {&oml::framework::Process::Create<BsFish0AquariumMgr>, &oml::framework::Process::Destroy}, // 0x007F0F60 (instance)
    {&oml::framework::Process::Create<BsAquariumMgr>, &oml::framework::Process::Destroy}, // 0x007EDF80 (instance)
    {&oml::framework::Process::Create<BsCharRoomViewMgr>, &oml::framework::Process::Destroy}, // 0x007F08C8 (instance)
    {&oml::framework::Process::Create<BsTourMgr>, &oml::framework::Process::Destroy}, // 0x007F3B6C (instance)
    {&oml::framework::Process::Create<BsBgSeMgr>, &oml::framework::Process::Destroy}, // 0x007F3794 (instance)
    {&oml::framework::Process::Create<BsEventMgr>, &oml::framework::Process::Destroy}, // 0x007EC158 (instance)
    {&oml::framework::Process::Create<AcPlayer>, &oml::framework::Process::Destroy}, // 0x007F33E0 (instance)
    {&oml::framework::Process::Create<BsPlayerMgr>, &oml::framework::Process::Destroy}, // 0x007EC7D4 (instance)
    {&oml::framework::Process::Create<BsIndoorDoorSE>, &oml::framework::Process::Destroy}, // 0x007EE96C (instance)
    {&oml::framework::Process::Create<BsStrcMgr>, &oml::framework::Process::Destroy}, // 0x007F3B48 (instance)
    {&oml::framework::Process::Create<AcStrcPlayerHouse>, &oml::framework::Process::Destroy}, // 0x007F0840 (instance)
    {&oml::framework::Process::Create<AcStrcPost>, &oml::framework::Process::Destroy}, // 0x007EC134 (instance)
    {&oml::framework::Process::Create<AcStrcNpcHouse>, &oml::framework::Process::Destroy}, // 0x007EE818 (instance)
    {&oml::framework::Process::Create<AcSimpleTalk<NpcHousePlateTalkRecept> >, &oml::framework::Process::Destroy}, // 0x007ED1BC (instance) AcStrcNpcHousePlate
    {&oml::framework::Process::Create<AcSimpleTalk<NpcWanderTalkRecept> >, &oml::framework::Process::Destroy}, // 0x007ED08C (instance) AcStrcWanderTime
    {&oml::framework::Process::Create<AcStrcFacility>, &oml::framework::Process::Destroy}, // 0x007EE7D4 (instance)
    {&oml::framework::Process::Create<AcStrcOffice>, &oml::framework::Process::Destroy}, // 0x007ED294 (instance)
    {&oml::framework::Process::Create<AcStrcTrain>, &oml::framework::Process::Destroy}, // 0x007EC6F4 (instance)
    {&oml::framework::Process::Create<AcStrcBbs>, &oml::framework::Process::Destroy}, // 0x007F3774 (instance)
    {&oml::framework::Process::Create<AcStrcBbsBird>, &oml::framework::Process::Destroy}, // 0x007EDF3C (instance)
    {&oml::framework::Process::Create<AcStrcReset>, &oml::framework::Process::Destroy}, // 0x007EC6D4 (instance)
    {&oml::framework::Process::Create<AcStrcSymboltree>, &oml::framework::Process::Destroy}, // 0x007F0040 (instance)
    {&oml::framework::Process::Create<AcStrcTableHarvest>, &oml::framework::Process::Destroy}, // 0x007F0F40 (instance)
    {&oml::framework::Process::Create<AcStrcCarnivalStage>, &oml::framework::Process::Destroy}, // 0x007F1728 (instance)
    {&oml::framework::Process::Create<AcStrcDemoPier>, &oml::framework::Process::Destroy}, // 0x007EE7B4 (instance)
    {&oml::framework::Process::Create<AcStrcPier>, &oml::framework::Process::Destroy}, // 0x007EC114 (instance)
    {&oml::framework::Process::Create<AcStrcCountDownBBS>, &oml::framework::Process::Destroy}, // 0x007F0EC0 (instance)
    {&oml::framework::Process::Create<AcStrcCoolerBox>, &oml::framework::Process::Destroy}, // 0x007EF510 (instance)
    {&oml::framework::Process::Create<AcStrcBoat>, &oml::framework::Process::Destroy}, // 0x007EC0F0 (instance)
    {&oml::framework::Process::Create<AcStrcFieldObj>, &oml::framework::Process::Destroy}, // 0x007EE7F8 (instance)
    {&oml::framework::Process::Create<AcStrcDowntownAtt>, &oml::framework::Process::Destroy}, // 0x007F07F8 (instance)
    {&oml::framework::Process::Create<AcStrcDowntownObj>, &oml::framework::Process::Destroy}, // 0x007F081C (instance)
    {&oml::framework::Process::Create<AcStrcPhotoBox>, &oml::framework::Process::Destroy}, // 0x007EE83C (instance)
    {&oml::framework::Process::Create<AcSimpleTalk<PhotoBoxRecept> >, &oml::framework::Process::Destroy}, // 0x007ECF18 (instance) AcStrcPhotoBoxMsg
    {&oml::framework::Process::Create<AcStrcDowntownLamp>, &oml::framework::Process::Destroy}, // 0x007F0EE0 (instance)
    {&oml::framework::Process::Create<AcStrcDowntownBench>, &oml::framework::Process::Destroy}, // 0x007F1748 (instance)
    {&oml::framework::Process::Create<AcSimpleTalk<MuseumListRecept> >, &oml::framework::Process::Destroy}, // 0x007ECFB8 (instance) AcStrcMuseumListMsg
    {&oml::framework::Process::Create<AcSimpleTalk<ServeTimeRecept> >, &oml::framework::Process::Destroy}, // 0x007ECF64 (instance) AcStrcServeTime
    {&oml::framework::Process::Create<AcStrcModelHouse>, &oml::framework::Process::Destroy}, // 0x007F001C (instance)
    {&oml::framework::Process::Create<AcStrcModelHousePlate>, &oml::framework::Process::Destroy}, // 0x007F21A4 (instance)
    {&oml::framework::Process::Create<AcStrcRecycleShop>, &oml::framework::Process::Destroy}, // 0x007F0864 (instance)
    {&oml::framework::Process::Create<AcSimpleTalk<RecycleSignTalkRecept> >, &oml::framework::Process::Destroy}, // 0x007ED124 (instance) AcStrcRecycleShopSign
    {&oml::framework::Process::Create<AcStrcBridge>, &oml::framework::Process::Destroy}, // 0x007ED254 (instance)
    {&oml::framework::Process::Create<AcStrcLightHouse>, &oml::framework::Process::Destroy}, // 0x007EFFFC (instance)
    {&oml::framework::Process::Create<AcStrcTrashBox>, &oml::framework::Process::Destroy}, // 0x007EE860 (instance)
    {&oml::framework::Process::Create<AcStrcMyDesignSign>, &oml::framework::Process::Destroy}, // 0x007F0F00 (instance)
    {&oml::framework::Process::Create<AcSimpleTalk<SignRecept> >, &oml::framework::Process::Destroy}, // 0x007ECE1C (instance) AcStrcSignFlow
    {&oml::framework::Process::Create<AcStrcGeyser>, &oml::framework::Process::Destroy}, // 0x007ED274 (instance)
    {&oml::framework::Process::Create<AcStrcScreen>, &oml::framework::Process::Destroy}, // 0x007ED2B8 (instance)
    {&oml::framework::Process::Create<AcSimpleTalk<ScreenRecept> >, &oml::framework::Process::Destroy}, // 0x007ECEC0 (instance) AcStrcScreenFlow
    {&oml::framework::Process::Create<AcStrcDonationBox>, &oml::framework::Process::Destroy}, // 0x007F07D8 (instance)
    {&oml::framework::Process::Create<AcSimpleTalk<DonationBoxTalkRecept> >, &oml::framework::Process::Destroy}, // 0x007ED0D8 (instance) AcDonationBoxMsg
    {&oml::framework::Process::Create<AcStrcIslandHut>, &oml::framework::Process::Destroy}, // 0x007EF534 (instance)
    {&oml::framework::Process::Create<AcSimpleTalk<IslandHutPlateTalkRecept> >, &oml::framework::Process::Destroy}, // 0x007ED208 (instance) AcStrcIslandHutPlate
    {&oml::framework::Process::Create<AcStrcRentalHaniwa>, &oml::framework::Process::Destroy}, // 0x007F0F20 (instance)
    {&oml::framework::Process::Create<AcSimpleTalk<RentalHaniwaTalkRecept> >, &oml::framework::Process::Destroy}, // 0x007ED170 (instance) AcStrcRentalHaniwaMsg
    {&oml::framework::Process::Create<AcSimpleTalk<BoardRecept> >, &oml::framework::Process::Destroy}, // 0x007ECE74 (instance) AcStrcBoard
    {&oml::framework::Process::Create<AcStrcCrossing>, &oml::framework::Process::Destroy}, // 0x007EE790 (instance)
    {&oml::framework::Process::Create<AcStrcCampingCar>, &oml::framework::Process::Destroy}, // 0x007EFFDC (instance)
    {&oml::framework::Process::Create<AcHomeTicketMachine>, &oml::framework::Process::Destroy}, // 0x007F1570 (instance)
    {&oml::framework::Process::Create<BsMyDesignEditModel>, &oml::framework::Process::Destroy}, // 0x007F1948 (instance)
    {&oml::framework::Process::Create<BsStrcCatalog>, &oml::framework::Process::Destroy}, // 0x007EE148 (instance)
    {&oml::framework::Process::Create<BsFlag>, &oml::framework::Process::Destroy}, // 0x007F2F18 (instance)
    {&oml::framework::Process::Create<BsBuoyString>, &oml::framework::Process::Destroy}, // 0x007ED2D8 (instance)
    {&oml::framework::Process::Create<BsObjControl>, &oml::framework::Process::Destroy}, // 0x007EDA38 (instance)
    {&oml::framework::Process::Create<AcVersatilePlate>, &oml::framework::Process::Destroy}, // 0x007F0064 (instance)
    {&oml::framework::Process::Create<AcVersatileFlow>, &oml::framework::Process::Destroy}, // 0x007EF558 (instance)
    {&oml::framework::Process::Create<AcRobjTrain>, &oml::framework::Process::Destroy}, // 0x007EC6B4 (instance)
    {&oml::framework::Process::Create<AcRobjCoolerBox>, &oml::framework::Process::Destroy}, // 0x007EF4AC (instance)
    {&oml::framework::Process::Create<AcSimpleTalk<BrochureTalkRecept> >, &oml::framework::Process::Destroy}, // 0x007ED040 (instance) AcBrochureMsg
    {&oml::framework::Process::Create<AcBrochure>, &oml::framework::Process::Destroy}, // 0x007EBC90 (instance)
    {&oml::framework::Process::Create<AcRobjHaniwa>, &oml::framework::Process::Destroy}, // 0x007ECDDC (instance)
    {&oml::framework::Process::Create<AcRobjPinLight>, &oml::framework::Process::Destroy}, // 0x007EE770 (instance)
    {&oml::framework::Process::Create<AcRobjProjector>, &oml::framework::Process::Destroy}, // 0x007EF4F0 (instance)
    {&oml::framework::Process::Create<AcRobjRailway>, &oml::framework::Process::Destroy}, // 0x007EDED8 (instance)
    {&oml::framework::Process::Create<AcRobjGate>, &oml::framework::Process::Destroy}, // 0x007EC0AC (instance)
    {&oml::framework::Process::Create<AcRobjSewingMachine>, &oml::framework::Process::Destroy}, // 0x007F1708 (instance)
    {&oml::framework::Process::Create<AcRobjHighTech>, &oml::framework::Process::Destroy}, // 0x007EE750 (instance)
    {&oml::framework::Process::Create<AcRobjSpeaker>, &oml::framework::Process::Destroy}, // 0x007EDF1C (instance)
    {&oml::framework::Process::Create<AcSimpleTalk<PosterTalkRecept> >, &oml::framework::Process::Destroy}, // 0x007ED004 (instance) AcPosterFlowMsg
    {&oml::framework::Process::Create<AcRobjPoster>, &oml::framework::Process::Destroy}, // 0x007ECDFC (instance)
    {&oml::framework::Process::Create<AcRobjCatalogMachine>, &oml::framework::Process::Destroy}, // 0x007F1B80 (instance)
    {&oml::framework::Process::Create<AcRobjPermaMachine>, &oml::framework::Process::Destroy}, // 0x007F0E58 (instance)
    {&oml::framework::Process::Create<AcRobjResetChair>, &oml::framework::Process::Destroy}, // 0x007EFFB8 (instance)
    {&oml::framework::Process::Create<AcRobjResetTV>, &oml::framework::Process::Destroy}, // 0x007EDEFC (instance)
    {&oml::framework::Process::Create<AcRobjResetMachine>, &oml::framework::Process::Destroy}, // 0x007F0EA0 (instance)
    {&oml::framework::Process::Create<AcRobjLiveChair>, &oml::framework::Process::Destroy}, // 0x007EF4D0 (instance)
    {&oml::framework::Process::Create<AcRobjPlayerSelect>, &oml::framework::Process::Destroy}, // 0x007F0E7C (instance)
    {&oml::framework::Process::Create<AcFtr>, &oml::framework::Process::Destroy}, // 0x007F2EB0 (instance)
    {&oml::framework::Process::Create<AcFtrLoop>, &oml::framework::Process::Destroy}, // 0x007F3658 (instance)
    {&oml::framework::Process::Create<AcFtrTrigger>, &oml::framework::Process::Destroy}, // 0x007ECAC8 (instance)
    {&oml::framework::Process::Create<AcFtrLoopTrigger>, &oml::framework::Process::Destroy}, // 0x007EFCE4 (instance)
    {&oml::framework::Process::Create<AcFtrSwitch>, &oml::framework::Process::Destroy}, // 0x007EC4B8 (instance)
    {&oml::framework::Process::Create<AcFtrSwitch2>, &oml::framework::Process::Destroy}, // 0x007ECA58 (instance)
    {&oml::framework::Process::Create<AcFtrFlip>, &oml::framework::Process::Destroy}, // 0x007F3600 (instance)
    {&oml::framework::Process::Create<AcFtr2Way>, &oml::framework::Process::Destroy}, // 0x007F35A8 (instance)
    {&oml::framework::Process::Create<AcFtrFlipSwitch>, &oml::framework::Process::Destroy}, // 0x007EEEC8 (instance)
    {&oml::framework::Process::Create<AcFtrFireWater>, &oml::framework::Process::Destroy}, // 0x007EE290 (instance)
    {&oml::framework::Process::Create<AcFtrChair>, &oml::framework::Process::Destroy}, // 0x007EBD8C (instance)
    {&oml::framework::Process::Create<AcFtrBed>, &oml::framework::Process::Destroy}, // 0x007F3368 (instance)
    {&oml::framework::Process::Create<AcFtrChest>, &oml::framework::Process::Destroy}, // 0x007EBDE0 (instance)
    {&oml::framework::Process::Create<AcFtrAudio>, &oml::framework::Process::Destroy}, // 0x007EBD18 (instance)
    {&oml::framework::Process::Create<AcFtrTV>, &oml::framework::Process::Destroy}, // 0x007F2FC0 (instance)
    {&oml::framework::Process::Create<AcFtrTVFlip>, &oml::framework::Process::Destroy}, // 0x007EC528 (instance)
    {&oml::framework::Process::Create<AcFtrHaniwa>, &oml::framework::Process::Destroy}, // 0x007EC3A0 (instance)
    {&oml::framework::Process::Create<AcFtrKiller>, &oml::framework::Process::Destroy}, // 0x007EC418 (instance)
    {&oml::framework::Process::Create<AcFtrCloth>, &oml::framework::Process::Destroy}, // 0x007EBEF0 (instance)
    {&oml::framework::Process::Create<AcFtrMyDesignObject>, &oml::framework::Process::Destroy}, // 0x007F14F8 (instance)
    {&oml::framework::Process::Create<AcFtrInstrument>, &oml::framework::Process::Destroy}, // 0x007EEF88 (instance)
    {&oml::framework::Process::Create<AcFtrUmbrella>, &oml::framework::Process::Destroy}, // 0x007EDC3C (instance)
    {&oml::framework::Process::Create<AcFtrOnlyCatalog>, &oml::framework::Process::Destroy}, // 0x007EFE10 (instance)
    {&oml::framework::Process::Create<AcFtrStand>, &oml::framework::Process::Destroy}, // 0x007EBF48 (instance)
    {&oml::framework::Process::Create<AcFtrPigBank>, &oml::framework::Process::Destroy}, // 0x007ECA04 (instance)
    {&oml::framework::Process::Create<AcFtrClock>, &oml::framework::Process::Destroy}, // 0x007EBE98 (instance)
    {&oml::framework::Process::Create<AcFtrClockDigital>, &oml::framework::Process::Destroy}, // 0x007F0484 (instance)
    {&oml::framework::Process::Create<AcFtrPushcart>, &oml::framework::Process::Destroy}, // 0x007EDB3C (instance)
    {&oml::framework::Process::Create<AcFtrCompass>, &oml::framework::Process::Destroy}, // 0x007EC890 (instance)
    {&oml::framework::Process::Create<AcFtrMetronome>, &oml::framework::Process::Destroy}, // 0x007EE584 (instance)
    {&oml::framework::Process::Create<AcFtrMonitor>, &oml::framework::Process::Destroy}, // 0x007EC994 (instance)
    {&oml::framework::Process::Create<AcFtrChirp>, &oml::framework::Process::Destroy}, // 0x007EBE40 (instance)
    {&oml::framework::Process::Create<AcFtrTelephone>, &oml::framework::Process::Destroy}, // 0x007EE5D8 (instance)
    {&oml::framework::Process::Create<AcFtrATM>, &oml::framework::Process::Destroy}, // 0x007F3314 (instance)
    {&oml::framework::Process::Create<AcFtrBarley>, &oml::framework::Process::Destroy}, // 0x007EC348 (instance)
    {&oml::framework::Process::Create<AcFtrRoller>, &oml::framework::Process::Destroy}, // 0x007EC464 (instance)
    {&oml::framework::Process::Create<AcFtrRemakeOrgel>, &oml::framework::Process::Destroy}, // 0x007EFE70 (instance)
    {&oml::framework::Process::Create<AcFtrTheremin>, &oml::framework::Process::Destroy}, // 0x007EDB90 (instance)
    {&oml::framework::Process::Create<AcFtrBromide>, &oml::framework::Process::Destroy}, // 0x007EC838 (instance)
    {&oml::framework::Process::Create<AcFtrMusicJacket>, &oml::framework::Process::Destroy}, // 0x007EFDB8 (instance)
    {&oml::framework::Process::Create<AcFtrTrashBox>, &oml::framework::Process::Destroy}, // 0x007EDBE4 (instance)
    {&oml::framework::Process::Create<AcFtrHouseParts>, &oml::framework::Process::Destroy}, // 0x007EEF20 (instance)
    {&oml::framework::Process::Create<AcFtrMannequin>, &oml::framework::Process::Destroy}, // 0x007EE310 (instance)
    {&oml::framework::Process::Create<AcFtrMiniGame3DS>, &oml::framework::Process::Destroy}, // 0x007EFD3C (instance)
    {&oml::framework::Process::Create<AcFtrMiniGameWiiU>, &oml::framework::Process::Destroy}, // 0x007F04DC (instance)
    {&oml::framework::Process::Create<AcFtrManualBook>, &oml::framework::Process::Destroy}, // 0x007EEFDC (instance)
    {&oml::framework::Process::Create<AcFtrYutaroLamp>, &oml::framework::Process::Destroy}, // 0x007EF05C (instance)
    {&oml::framework::Process::Create<AcFtrTrophy>, &oml::framework::Process::Destroy}, // 0x007EC5D8 (instance)
    {&oml::framework::Process::Create<AcFtrGossipStone>, &oml::framework::Process::Destroy}, // 0x007EFC68 (instance)
    {&oml::framework::Process::Create<AcObjWallHangBack>, &oml::framework::Process::Destroy}, // 0x007F07B8 (instance)
    {&oml::framework::Process::Create<AcObjWallHangUnitCursor>, &oml::framework::Process::Destroy}, // 0x007F2658 (instance)
    {&oml::framework::Process::Create<BsFtrMgr>, &oml::framework::Process::Destroy}, // 0x007F3444 (instance)
    {&oml::framework::Process::Create<BsTourBalloonMgr>, &oml::framework::Process::Destroy}, // 0x007F03CC (instance)
    {&oml::framework::Process::Create<BsVillageBalloonMgr>, &oml::framework::Process::Destroy}, // 0x007F196C (instance)
    {&oml::framework::Process::Create<AcBalloon>, &oml::framework::Process::Destroy}, // 0x007F3548 (instance)
    {&oml::framework::Process::Create<AcTourBalloon>, &oml::framework::Process::Destroy}, // 0x007EDF60 (instance)
    {&oml::framework::Process::Create<BsFogMgr>, &oml::framework::Process::Destroy}, // 0x007F3424 (instance)
    {&oml::framework::Process::Create<BsEscapeFogMgr>, &oml::framework::Process::Destroy}, // 0x007EE928 (instance)
    {&oml::framework::Process::Create<BsLightMgr>, &oml::framework::Process::Destroy}, // 0x007EC198 (instance)
    {&oml::framework::Process::Create<BsLightAmbient>, &oml::framework::Process::Destroy}, // 0x007EE98C (instance)
    {&oml::framework::Process::Create<BsLightAmbientFix>, &oml::framework::Process::Destroy}, // 0x007F090C (instance)
    {&oml::framework::Process::Create<BsLightAmbientFixDemo>, &oml::framework::Process::Destroy}, // 0x007F2218 (instance)
    {&oml::framework::Process::Create<BsLightDiffuseInObj>, &oml::framework::Process::Destroy}, // 0x007F1768 (instance)
    {&oml::framework::Process::Create<BsLightDiffuseInBg>, &oml::framework::Process::Destroy}, // 0x007F1034 (instance)
    {&oml::framework::Process::Create<BsLightDiffuseOutObj>, &oml::framework::Process::Destroy}, // 0x007F1BA0 (instance)
    {&oml::framework::Process::Create<BsLightDiffuseOutBg>, &oml::framework::Process::Destroy}, // 0x007F179C (instance)
    {&oml::framework::Process::Create<BsLightFixDemo>, &oml::framework::Process::Destroy}, // 0x007EEA3C (instance)
    {&oml::framework::Process::Create<BsLightFixParam>, &oml::framework::Process::Destroy}, // 0x007EF60C (instance)
    {&oml::framework::Process::Create<BsLightSpot>, &oml::framework::Process::Destroy}, // 0x007EC734 (instance)
    {&oml::framework::Process::Create<BsLightHemiSphereFix>, &oml::framework::Process::Destroy}, // 0x007F1BD4 (instance)
    {&oml::framework::Process::Create<BsLightHemiSphereFixDemo>, &oml::framework::Process::Destroy}, // 0x007F28F4 (instance)
    {&oml::framework::Process::Create<BsLightHemiSphereIn>, &oml::framework::Process::Destroy}, // 0x007F17D0 (instance)
    {&oml::framework::Process::Create<BsLightHemiSphereOut>, &oml::framework::Process::Destroy}, // 0x007F1BFC (instance)
    {&oml::framework::Process::Create<BsLightPointFix>, &oml::framework::Process::Destroy}, // 0x007EF634 (instance)
    {&oml::framework::Process::Create<BsLightDiffuseCatalog>, &oml::framework::Process::Destroy}, // 0x007F2274 (instance)
    {&oml::framework::Process::Create<BsLightAmbientCatalog>, &oml::framework::Process::Destroy}, // 0x007F21C4 (instance)
    {&oml::framework::Process::Create<BsLightHemiSphereCatalog>, &oml::framework::Process::Destroy}, // 0x007F28CC (instance)
    {&oml::framework::Process::Create<BsLightDiffuseClub>, &oml::framework::Process::Destroy}, // 0x007F0FD4 (instance)
    {&oml::framework::Process::Create<BsLightAmbientClub>, &oml::framework::Process::Destroy}, // 0x007F0F80 (instance)
    {&oml::framework::Process::Create<BsLightHemiSphereClub>, &oml::framework::Process::Destroy}, // 0x007F229C (instance)
    {&oml::framework::Process::Create<BsLightDiffuseShowroom>, &oml::framework::Process::Destroy}, // 0x007F23FC (instance)
    {&oml::framework::Process::Create<BsLightHemiSphereShowroom>, &oml::framework::Process::Destroy}, // 0x007F2B30 (instance)
    {&oml::framework::Process::Create<BsLightDiffuseDarkroom>, &oml::framework::Process::Destroy}, // 0x007F23C8 (instance)
    {&oml::framework::Process::Create<BsLightHemiSphereDarkroom>, &oml::framework::Process::Destroy}, // 0x007F2B08 (instance)
    {&oml::framework::Process::Create<BsAmiiboCamera>, &oml::framework::Process::Destroy}, // 0x007EE880 (instance)
    {&oml::framework::Process::Create<BsAmiiboPhotoMgr>, &oml::framework::Process::Destroy}, // 0x007F00B4 (instance)
    {&oml::framework::Process::Create<BsMenuAmiiboShutter>, &oml::framework::Process::Destroy}, // 0x007F17F8 (instance)
    {&oml::framework::Process::Create<BsVrboxSky>, &oml::framework::Process::Destroy}, // 0x007EC288 (instance)
    {&oml::framework::Process::Create<BsVrboxRainbow>, &oml::framework::Process::Destroy}, // 0x007EEDE4 (instance)
    {&oml::framework::Process::Create<BsVrboxAurora>, &oml::framework::Process::Destroy}, // 0x007EE16C (instance)
    {&oml::framework::Process::Create<BsVrboxCumulonimbus>, &oml::framework::Process::Destroy}, // 0x007F1990 (instance)
    {&oml::framework::Process::Create<BsVrboxCloud>, &oml::framework::Process::Destroy}, // 0x007EDA7C (instance)
    {&oml::framework::Process::Create<BsVrboxForest>, &oml::framework::Process::Destroy}, // 0x007EE18C (instance)
    {&oml::framework::Process::Create<BsFireworkMgr>, &oml::framework::Process::Destroy}, // 0x007EDFE4 (instance)
    {&oml::framework::Process::Create<BsShootingStarMgr>, &oml::framework::Process::Destroy}, // 0x007F0C68 (instance)
    {&oml::framework::Process::Create<BsThunderMgr>, &oml::framework::Process::Destroy}, // 0x007EDA5C (instance)
    {&oml::framework::Process::Create<BsWeatherRain>, &oml::framework::Process::Destroy}, // 0x007EE1AC (instance)
    {&oml::framework::Process::Create<BsWeatherSnow>, &oml::framework::Process::Destroy}, // 0x007EE1D0 (instance)
    {&oml::framework::Process::Create<BsWeatherSakura>, &oml::framework::Process::Destroy}, // 0x007EFBA4 (instance)
    {&oml::framework::Process::Create<BsWeatherPaper>, &oml::framework::Process::Destroy}, // 0x007EEE04 (instance)
    {&oml::framework::Process::Create<BsInsectFieldMgr>, &oml::framework::Process::Destroy}, // 0x007F0158 (instance)
    {&oml::framework::Process::Create<BsInsectMuseumMgr>, &oml::framework::Process::Destroy}, // 0x007F08EC (instance)
    {&oml::framework::Process::Create<BsFishFieldMgr>, &oml::framework::Process::Destroy}, // 0x007EE948 (instance)
    {&oml::framework::Process::Create<BsFishMuseumMgr>, &oml::framework::Process::Destroy}, // 0x007EF5C8 (instance)
    {&oml::framework::Process::Create<BsSealifeMuseumMgr>, &oml::framework::Process::Destroy}, // 0x007F1450 (instance)
    {&oml::framework::Process::Create<BsShowMgr>, &oml::framework::Process::Destroy}, // 0x007F3B28 (instance)
    {&oml::framework::Process::Create<AcIsFdAnt>, &oml::framework::Process::Destroy}, // 0x007F36AC (instance)
    {&oml::framework::Process::Create<AcIsFdBeetle>, &oml::framework::Process::Destroy}, // 0x007ECB20 (instance)
    {&oml::framework::Process::Create<AcIsFdButterfly>, &oml::framework::Process::Destroy}, // 0x007EF0D4 (instance)
    {&oml::framework::Process::Create<AcIsFdCastOffSkin>, &oml::framework::Process::Destroy}, // 0x007F05A0 (instance)
    {&oml::framework::Process::Create<AcIsFdCicada>, &oml::framework::Process::Destroy}, // 0x007ECB40 (instance)
    {&oml::framework::Process::Create<AcIsFdDragonfly>, &oml::framework::Process::Destroy}, // 0x007EF0F4 (instance)
    {&oml::framework::Process::Create<AcIsFdFeather>, &oml::framework::Process::Destroy}, // 0x007EDC90 (instance)
    {&oml::framework::Process::Create<AcIsFdFirefly>, &oml::framework::Process::Destroy}, // 0x007EDCB0 (instance)
    {&oml::framework::Process::Create<AcIsFdFlea>, &oml::framework::Process::Destroy}, // 0x007EBFA4 (instance)
    {&oml::framework::Process::Create<AcIsFdFlower>, &oml::framework::Process::Destroy}, // 0x007ECB60 (instance)
    {&oml::framework::Process::Create<AcIsFdFly>, &oml::framework::Process::Destroy}, // 0x007F36CC (instance)
    {&oml::framework::Process::Create<AcIsFdHermitCrab>, &oml::framework::Process::Destroy}, // 0x007EFEC8 (instance)
    {&oml::framework::Process::Create<AcIsFdHoneyBee>, &oml::framework::Process::Destroy}, // 0x007EE624 (instance)
    {&oml::framework::Process::Create<AcIsFdHornet>, &oml::framework::Process::Destroy}, // 0x007ECB80 (instance)
    {&oml::framework::Process::Create<AcIsFdLeaf>, &oml::framework::Process::Destroy}, // 0x007EBFC4 (instance)
    {&oml::framework::Process::Create<AcIsFdLocust>, &oml::framework::Process::Destroy}, // 0x007ECBA0 (instance)
    {&oml::framework::Process::Create<AcIsFdMoleCricket>, &oml::framework::Process::Destroy}, // 0x007F05C0 (instance)
    {&oml::framework::Process::Create<AcIsFdMosquito>, &oml::framework::Process::Destroy}, // 0x007EE644 (instance)
    {&oml::framework::Process::Create<AcIsFdMoth>, &oml::framework::Process::Destroy}, // 0x007EBFE4 (instance)
    {&oml::framework::Process::Create<AcIsFdPillBug>, &oml::framework::Process::Destroy}, // 0x007EDCD0 (instance)
    {&oml::framework::Process::Create<AcIsFdScorpion>, &oml::framework::Process::Destroy}, // 0x007EE664 (instance)
    {&oml::framework::Process::Create<AcIsFdSeaSlater>, &oml::framework::Process::Destroy}, // 0x007EF114 (instance)
    {&oml::framework::Process::Create<AcIsFdSnowCrystal>, &oml::framework::Process::Destroy}, // 0x007F05E0 (instance)
    {&oml::framework::Process::Create<AcIsFdSpider>, &oml::framework::Process::Destroy}, // 0x007ECBC0 (instance)
    {&oml::framework::Process::Create<AcIsFdStump>, &oml::framework::Process::Destroy}, // 0x007EC62C (instance)
    {&oml::framework::Process::Create<AcIsFdTigerBeetle>, &oml::framework::Process::Destroy}, // 0x007F0600 (instance)
    {&oml::framework::Process::Create<AcIsFdTumblebug>, &oml::framework::Process::Destroy}, // 0x007EF134 (instance)
    {&oml::framework::Process::Create<AcIsFdWaterBeetle>, &oml::framework::Process::Destroy}, // 0x007F0620 (instance)
    {&oml::framework::Process::Create<AcIsFdWaterStrider>, &oml::framework::Process::Destroy}, // 0x007F0D1C (instance)
    {&oml::framework::Process::Create<AcIsMuAnt>, &oml::framework::Process::Destroy}, // 0x007F36EC (instance)
    {&oml::framework::Process::Create<AcIsMuBeetle>, &oml::framework::Process::Destroy}, // 0x007ECBE0 (instance)
    {&oml::framework::Process::Create<AcIsMuButterfly>, &oml::framework::Process::Destroy}, // 0x007EF154 (instance)
    {&oml::framework::Process::Create<AcIsMuCastOffSkin>, &oml::framework::Process::Destroy}, // 0x007F0640 (instance)
    {&oml::framework::Process::Create<AcIsMuCicada>, &oml::framework::Process::Destroy}, // 0x007ECC00 (instance)
    {&oml::framework::Process::Create<AcIsMuDragonfly>, &oml::framework::Process::Destroy}, // 0x007EF174 (instance)
    {&oml::framework::Process::Create<AcIsMuFeather>, &oml::framework::Process::Destroy}, // 0x007EDCF0 (instance)
    {&oml::framework::Process::Create<AcIsMuFirefly>, &oml::framework::Process::Destroy}, // 0x007EDD10 (instance)
    {&oml::framework::Process::Create<AcIsMuFlea>, &oml::framework::Process::Destroy}, // 0x007EC004 (instance)
    {&oml::framework::Process::Create<AcIsMuFlower>, &oml::framework::Process::Destroy}, // 0x007ECC20 (instance)
    {&oml::framework::Process::Create<AcIsMuFly>, &oml::framework::Process::Destroy}, // 0x007F370C (instance)
    {&oml::framework::Process::Create<AcIsMuHermitCrab>, &oml::framework::Process::Destroy}, // 0x007EFEE8 (instance)
    {&oml::framework::Process::Create<AcIsMuHoneyBee>, &oml::framework::Process::Destroy}, // 0x007EE684 (instance)
    {&oml::framework::Process::Create<AcIsMuHornet>, &oml::framework::Process::Destroy}, // 0x007ECC40 (instance)
    {&oml::framework::Process::Create<AcIsMuLeaf>, &oml::framework::Process::Destroy}, // 0x007EC024 (instance)
    {&oml::framework::Process::Create<AcIsMuLocust>, &oml::framework::Process::Destroy}, // 0x007ECC60 (instance)
    {&oml::framework::Process::Create<AcIsMuMoleCricket>, &oml::framework::Process::Destroy}, // 0x007F0660 (instance)
    {&oml::framework::Process::Create<AcIsMuMosquito>, &oml::framework::Process::Destroy}, // 0x007EE6A4 (instance)
    {&oml::framework::Process::Create<AcIsMuMoth>, &oml::framework::Process::Destroy}, // 0x007EC044 (instance)
    {&oml::framework::Process::Create<AcIsMuPillBug>, &oml::framework::Process::Destroy}, // 0x007EDD30 (instance)
    {&oml::framework::Process::Create<AcIsMuScorpion>, &oml::framework::Process::Destroy}, // 0x007EE6C4 (instance)
    {&oml::framework::Process::Create<AcIsMuSeaSlater>, &oml::framework::Process::Destroy}, // 0x007EF194 (instance)
    {&oml::framework::Process::Create<AcIsMuSnowCrystal>, &oml::framework::Process::Destroy}, // 0x007F0680 (instance)
    {&oml::framework::Process::Create<AcIsMuSpider>, &oml::framework::Process::Destroy}, // 0x007ECC80 (instance)
    {&oml::framework::Process::Create<AcIsMuStump>, &oml::framework::Process::Destroy}, // 0x007EC64C (instance)
    {&oml::framework::Process::Create<AcIsMuTigerBeetle>, &oml::framework::Process::Destroy}, // 0x007F06A0 (instance)
    {&oml::framework::Process::Create<AcIsMuTumblebug>, &oml::framework::Process::Destroy}, // 0x007EF1B4 (instance)
    {&oml::framework::Process::Create<AcIsMuWaterBeetle>, &oml::framework::Process::Destroy}, // 0x007F06C0 (instance)
    {&oml::framework::Process::Create<AcIsMuWaterStrider>, &oml::framework::Process::Destroy}, // 0x007F0D3C (instance)
    {&oml::framework::Process::Create<AcFsFdShadow>, &oml::framework::Process::Destroy}, // 0x007EC7F8 (instance)
    {&oml::framework::Process::Create<AcFsMuObjColBase>, &oml::framework::Process::Destroy}, // 0x007EFBC8 (instance)
    {&oml::framework::Process::Create<AcFsMuDefault>, &oml::framework::Process::Destroy}, // 0x007EDA9C (instance)
    {&oml::framework::Process::Create<AcFsMuBaseMove>, &oml::framework::Process::Destroy}, // 0x007EE210 (instance)
    {&oml::framework::Process::Create<AcFsMuBaseMoveSea>, &oml::framework::Process::Destroy}, // 0x007F0464 (instance)
    {&oml::framework::Process::Create<AcFsMuPiranha>, &oml::framework::Process::Destroy}, // 0x007EDADC (instance)
    {&oml::framework::Process::Create<AcFsMuFast>, &oml::framework::Process::Destroy}, // 0x007EBCD8 (instance)
    {&oml::framework::Process::Create<AcFsMuFlatfish>, &oml::framework::Process::Destroy}, // 0x007EE250 (instance)
    {&oml::framework::Process::Create<AcFsMuCarp>, &oml::framework::Process::Destroy}, // 0x007EBCB8 (instance)
    {&oml::framework::Process::Create<AcFsMuEel>, &oml::framework::Process::Destroy}, // 0x007F3568 (instance)
    {&oml::framework::Process::Create<AcFsMuFloat>, &oml::framework::Process::Destroy}, // 0x007EC2C8 (instance)
    {&oml::framework::Process::Create<AcFsMuKeepSwimming>, &oml::framework::Process::Destroy}, // 0x007F0CFC (instance)
    {&oml::framework::Process::Create<AcFsMuRay>, &oml::framework::Process::Destroy}, // 0x007F3588 (instance)
    {&oml::framework::Process::Create<AcFsMuPufferfish>, &oml::framework::Process::Destroy}, // 0x007EFBE8 (instance)
    {&oml::framework::Process::Create<AcFsMuShark>, &oml::framework::Process::Destroy}, // 0x007EC308 (instance)
    {&oml::framework::Process::Create<AcFsMuSoftShelledTurtle>, &oml::framework::Process::Destroy}, // 0x007F2478 (instance)
    {&oml::framework::Process::Create<AcFsMuSunfish>, &oml::framework::Process::Destroy}, // 0x007EDB1C (instance)
    {&oml::framework::Process::Create<AcFsMuSquid>, &oml::framework::Process::Destroy}, // 0x007EC328 (instance)
    {&oml::framework::Process::Create<AcFsMuWander>, &oml::framework::Process::Destroy}, // 0x007EC818 (instance)
    {&oml::framework::Process::Create<AcFsMuMoray>, &oml::framework::Process::Destroy}, // 0x007EC2E8 (instance)
    {&oml::framework::Process::Create<AcFsMuOarfish>, &oml::framework::Process::Destroy}, // 0x007EDABC (instance)
    {&oml::framework::Process::Create<AcFsMuObjLotus>, &oml::framework::Process::Destroy}, // 0x007EE270 (instance)
    {&oml::framework::Process::Create<AcFsMuFrog>, &oml::framework::Process::Destroy}, // 0x007EBCF8 (instance)
    {&oml::framework::Process::Create<AcFsMuCylinder>, &oml::framework::Process::Destroy}, // 0x007EE230 (instance)
    {&oml::framework::Process::Create<AcFsMuSeaCrab>, &oml::framework::Process::Destroy}, // 0x007EDAFC (instance)
    {&oml::framework::Process::Create<AcFsMuSeaCrabSp>, &oml::framework::Process::Destroy}, // 0x007EEE68 (instance)
    {&oml::framework::Process::Create<AcFsMuSeaLobster>, &oml::framework::Process::Destroy}, // 0x007EFC08 (instance)
    {&oml::framework::Process::Create<AcFsMuSeaShrimp>, &oml::framework::Process::Destroy}, // 0x007EEE88 (instance)
    {&oml::framework::Process::Create<AcFsMuSeaScallop>, &oml::framework::Process::Destroy}, // 0x007EFC48 (instance)
    {&oml::framework::Process::Create<AcFsMuSeaMollusc>, &oml::framework::Process::Destroy}, // 0x007EFC28 (instance)
    {&oml::framework::Process::Create<AcFsMuSeaConger>, &oml::framework::Process::Destroy}, // 0x007EEE48 (instance)
    {&oml::framework::Process::Create<AcFsMuSeaSimple>, &oml::framework::Process::Destroy}, // 0x007EEEA8 (instance)
    {&oml::framework::Process::Create<AcFsMuObjSimple>, &oml::framework::Process::Destroy}, // 0x007EEE28 (instance)
    {&oml::framework::Process::Create<AcObjectShow>, &oml::framework::Process::Destroy}, // 0x007ECD9C (instance)
    {&oml::framework::Process::Create<BsCockroachMgr>, &oml::framework::Process::Destroy}, // 0x007EE8A0 (instance)
    {&oml::framework::Process::Create<AcCockroach>, &oml::framework::Process::Destroy}, // 0x007EC2A8 (instance)
    {&oml::framework::Process::Create<BsPikoHanObjMgr>, &oml::framework::Process::Destroy}, // 0x007EFB1C (instance)
    {&oml::framework::Process::Create<AcPikoHanObj>, &oml::framework::Process::Destroy}, // 0x007ECDBC (instance)
    {&oml::framework::Process::Create<AcInsectFishPlate>, &oml::framework::Process::Destroy}, // 0x007F0568 (instance)
    {&oml::framework::Process::Create<BsNpcMgr>, &oml::framework::Process::Destroy}, // 0x007F34A8 (instance)
    {&oml::framework::Process::Create<AcNpcDemoDoll>, &oml::framework::Process::Destroy}, // 0x007EDD74 (instance)
    {&oml::framework::Process::Create<AcNpcDemoDollSp>, &oml::framework::Process::Destroy}, // 0x007EF1D4 (instance)
    {&oml::framework::Process::Create<AcNpcDemoDollPlayer>, &oml::framework::Process::Destroy}, // 0x007F1590 (instance)
    {&oml::framework::Process::Create<AcNpcTopsChangeDemoDollSp>, &oml::framework::Process::Destroy}, // 0x007F2A88 (instance)
    {&oml::framework::Process::Create<AcNpcKotobukiDemoDollSp>, &oml::framework::Process::Destroy}, // 0x007F2548 (instance)
    {&oml::framework::Process::Create<AcNpcBoardingDemoDollSp>, &oml::framework::Process::Destroy}, // 0x007F2498 (instance)
    {&oml::framework::Process::Create<AcNpcBoardingDemoDollPlayer>, &oml::framework::Process::Destroy}, // 0x007F2C24 (instance)
    {&oml::framework::Process::Create<AcNpcDemoDollAmiiboCamera>, &oml::framework::Process::Destroy}, // 0x007F2964 (instance)
    {&oml::framework::Process::Create<AcNpcDemoDollAmiiboCameraSp>, &oml::framework::Process::Destroy}, // 0x007F2C90 (instance)
    {&oml::framework::Process::Create<AcNpcDemoDollAmiiboCameraPlayer>, &oml::framework::Process::Destroy}, // 0x007F2E0C (instance)
    {&oml::framework::Process::Create<AcNpcIn>, &oml::framework::Process::Destroy}, // 0x007F3054 (instance)
    {&oml::framework::Process::Create<AcNpcOut>, &oml::framework::Process::Destroy}, // 0x007F33BC (instance)
    {&oml::framework::Process::Create<AcNpcPlayerGhost>, &oml::framework::Process::Destroy}, // 0x007EFF2C (instance)
    {&oml::framework::Process::Create<AcNpcDt>, &oml::framework::Process::Destroy}, // 0x007F3030 (instance)
    {&oml::framework::Process::Create<AcNpcApril>, &oml::framework::Process::Destroy}, // 0x007EC064 (instance)
    {&oml::framework::Process::Create<AcNpcSpAsami>, &oml::framework::Process::Destroy}, // 0x007ECCA0 (instance)
    {&oml::framework::Process::Create<AcNpcSpBerlina>, &oml::framework::Process::Destroy}, // 0x007EE6E4 (instance)
    {&oml::framework::Process::Create<AcNpcSpCafeTalk>, &oml::framework::Process::Destroy}, // 0x007EF248 (instance)
    {&oml::framework::Process::Create<AcNpcSpCleaning>, &oml::framework::Process::Destroy}, // 0x007EF26C (instance)
    {&oml::framework::Process::Create<AcNpcSpCleaningVisit>, &oml::framework::Process::Destroy}, // 0x007F19B0 (instance)
    {&oml::framework::Process::Create<AcNpcSpDJKK>, &oml::framework::Process::Destroy}, // 0x007EC66C (instance)
    {&oml::framework::Process::Create<AcNpcSpDream>, &oml::framework::Process::Destroy}, // 0x007ECCC4 (instance)
    {&oml::framework::Process::Create<AcNpcSpExhibitionIn>, &oml::framework::Process::Destroy}, // 0x007F15E8 (instance)
    {&oml::framework::Process::Create<AcNpcSpExhibitionOut>, &oml::framework::Process::Destroy}, // 0x007F19F8 (instance)
    {&oml::framework::Process::Create<AcNpcSpFortuneteller>, &oml::framework::Process::Destroy}, // 0x007F1A1C (instance)
    {&oml::framework::Process::Create<AcNpcSpFrankrin>, &oml::framework::Process::Destroy}, // 0x007EF290 (instance)
    {&oml::framework::Process::Create<AcNpcSpFuta>, &oml::framework::Process::Destroy}, // 0x007EC690 (instance)
    {&oml::framework::Process::Create<AcNpcSpGraceOut>, &oml::framework::Process::Destroy}, // 0x007EF2B4 (instance)
    {&oml::framework::Process::Create<AcNpcSpHonma>, &oml::framework::Process::Destroy}, // 0x007ECCE8 (instance)
    {&oml::framework::Process::Create<AcNpcSpKappeisKidOne>, &oml::framework::Process::Destroy}, // 0x007F1A40 (instance)
    {&oml::framework::Process::Create<AcNpcSpJingle>, &oml::framework::Process::Destroy}, // 0x007EDDDC (instance)
    {&oml::framework::Process::Create<AcNpcSpJonny>, &oml::framework::Process::Destroy}, // 0x007ECD0C (instance)
    {&oml::framework::Process::Create<AcNpcSpRacketsanIn>, &oml::framework::Process::Destroy}, // 0x007F0DA4 (instance)
    {&oml::framework::Process::Create<AcNpcSpRakosuke>, &oml::framework::Process::Destroy}, // 0x007EF38C (instance)
    {&oml::framework::Process::Create<AcNpcSpResetsan>, &oml::framework::Process::Destroy}, // 0x007EF3B0 (instance)
    {&oml::framework::Process::Create<AcNpcSpResetsanIn>, &oml::framework::Process::Destroy}, // 0x007F0728 (instance)
    {&oml::framework::Process::Create<AcNpcSpRollan>, &oml::framework::Process::Destroy}, // 0x007EDE90 (instance)
    {&oml::framework::Process::Create<AcNpcSpPalloncino>, &oml::framework::Process::Destroy}, // 0x007F0704 (instance)
    {&oml::framework::Process::Create<AcNpcSpKaburiba>, &oml::framework::Process::Destroy}, // 0x007EF2D8 (instance)
    {&oml::framework::Process::Create<AcNpcSpKappei>, &oml::framework::Process::Destroy}, // 0x007EDE00 (instance)
    {&oml::framework::Process::Create<AcNpcSpKameyama>, &oml::framework::Process::Destroy}, // 0x007EF2FC (instance)
    {&oml::framework::Process::Create<AcNpcSpKameyama>, &oml::framework::Process::Destroy}, // 0x007EF2FC (instance) AcNpcSpKameyamaTent
    {&oml::framework::Process::Create<AcNpcSpKotobukiAnnounce>, &oml::framework::Process::Destroy}, // 0x007F25C8 (instance)
    {&oml::framework::Process::Create<AcNpcSpKotobukiHideAndSeek>, &oml::framework::Process::Destroy}, // 0x007F2B78 (instance)
    {&oml::framework::Process::Create<AcNpcSpKotobukiFlower>, &oml::framework::Process::Destroy}, // 0x007F20F0 (instance)
    {&oml::framework::Process::Create<AcNpcSpKotobukiFish>, &oml::framework::Process::Destroy}, // 0x007F160C (instance)
    {&oml::framework::Process::Create<AcNpcSpKotobukiInsect>, &oml::framework::Process::Destroy}, // 0x007F2114 (instance)
    {&oml::framework::Process::Create<AcNpcSpKotobukiBalloon>, &oml::framework::Process::Destroy}, // 0x007F2360 (instance)
    {&oml::framework::Process::Create<AcNpcSpKotobukiBorrowingRace>, &oml::framework::Process::Destroy}, // 0x007F2DC4 (instance)
    {&oml::framework::Process::Create<AcNpcSpKotobukiDiving>, &oml::framework::Process::Destroy}, // 0x007F20CC (instance)
    {&oml::framework::Process::Create<AcNpcSpKotobukiFossilDig>, &oml::framework::Process::Destroy}, // 0x007F283C (instance)
    {&oml::framework::Process::Create<AcNpcSpKotobukiMaze>, &oml::framework::Process::Destroy}, // 0x007F1630 (instance)
    {&oml::framework::Process::Create<AcNpcSpKotobukiMining>, &oml::framework::Process::Destroy}, // 0x007F2138 (instance)
    {&oml::framework::Process::Create<AcNpcSpKotobukiPikoHan>, &oml::framework::Process::Destroy}, // 0x007F2384 (instance)
    {&oml::framework::Process::Create<AcNpcSpKotobukiTreasureHunt>, &oml::framework::Process::Destroy}, // 0x007F2D38 (instance)
    {&oml::framework::Process::Create<AcNpcSpMaiko>, &oml::framework::Process::Destroy}, // 0x007ECD30 (instance)
    {&oml::framework::Process::Create<AcNpcSpMaster>, &oml::framework::Process::Destroy}, // 0x007EDE24 (instance)
    {&oml::framework::Process::Create<AcNpcSpMysteryCat>, &oml::framework::Process::Destroy}, // 0x007F06E0 (instance)
    {&oml::framework::Process::Create<AcNpcSpPreSisyo>, &oml::framework::Process::Destroy}, // 0x007EF344 (instance)
    {&oml::framework::Process::Create<AcNpcSpPlSelect>, &oml::framework::Process::Destroy}, // 0x007EF320 (instance)
    {&oml::framework::Process::Create<AcNpcSpPrologueTanukichi>, &oml::framework::Process::Destroy}, // 0x007F2860 (instance)
    {&oml::framework::Process::Create<AcNpcSpSecretaryEvent>, &oml::framework::Process::Destroy}, // 0x007F215C (instance)
    {&oml::framework::Process::Create<AcNpcSpSecretaryGpEvent>, &oml::framework::Process::Destroy}, // 0x007F2610 (instance)
    {&oml::framework::Process::Create<AcNpcSpSecretaryIn>, &oml::framework::Process::Destroy}, // 0x007F0DC8 (instance)
    {&oml::framework::Process::Create<AcNpcSpSecretaryOut>, &oml::framework::Process::Destroy}, // 0x007F16C0 (instance)
    {&oml::framework::Process::Create<AcNpcSpSecretaryPlantTree>, &oml::framework::Process::Destroy}, // 0x007F2A1C (instance)
    {&oml::framework::Process::Create<AcNpcSpSecretaryPWorks>, &oml::framework::Process::Destroy}, // 0x007F23A8 (instance)
    {&oml::framework::Process::Create<AcNpcSpSecretaryCeremony>, &oml::framework::Process::Destroy}, // 0x007F2884 (instance)
    {&oml::framework::Process::Create<AcNpcSpSecretaryAnniversary>, &oml::framework::Process::Destroy}, // 0x007F2D5C (instance)
    {&oml::framework::Process::Create<AcNpcSpSecretaryTutorial>, &oml::framework::Process::Destroy}, // 0x007F28A8 (instance)
    {&oml::framework::Process::Create<AcNpcSpSecretaryTutorialWP>, &oml::framework::Process::Destroy}, // 0x007F2B9C (instance)
    {&oml::framework::Process::Create<AcNpcSpSecretaryCompass>, &oml::framework::Process::Destroy}, // 0x007F25EC (instance)
    {&oml::framework::Process::Create<AcNpcSpSeiichi>, &oml::framework::Process::Destroy}, // 0x007EE708 (instance)
    {&oml::framework::Process::Create<AcNpcSpSisyo>, &oml::framework::Process::Destroy}, // 0x007ECD54 (instance)
    {&oml::framework::Process::Create<AcNpcSpStationMaster>, &oml::framework::Process::Destroy}, // 0x007F1B5C (instance)
    {&oml::framework::Process::Create<AcNpcSpTotakeke>, &oml::framework::Process::Destroy}, // 0x007EF440 (instance)
    {&oml::framework::Process::Create<AcNpcSpTrain>, &oml::framework::Process::Destroy}, // 0x007ECD78 (instance)
    {&oml::framework::Process::Create<AcNpcSpPerioNormal>, &oml::framework::Process::Destroy}, // 0x007F0D5C (instance)
    {&oml::framework::Process::Create<AcNpcSpPerioSpecial>, &oml::framework::Process::Destroy}, // 0x007F1678 (instance)
    {&oml::framework::Process::Create<AcNpcSpPerioTutorial>, &oml::framework::Process::Destroy}, // 0x007F1A64 (instance)
    {&oml::framework::Process::Create<AcNpcSpPerioWarning>, &oml::framework::Process::Destroy}, // 0x007F169C (instance)
    {&oml::framework::Process::Create<AcNpcSpPeriko>, &oml::framework::Process::Destroy}, // 0x007EDE48 (instance)
    {&oml::framework::Process::Create<AcNpcSpPerimi>, &oml::framework::Process::Destroy}, // 0x007EDE6C (instance)
    {&oml::framework::Process::Create<AcNpcSpPumpking>, &oml::framework::Process::Destroy}, // 0x007EF368 (instance)
    {&oml::framework::Process::Create<AcNpcSpPumpkingPre>, &oml::framework::Process::Destroy}, // 0x007F0D80 (instance)
    {&oml::framework::Process::Create<AcNpcSpPyontarou>, &oml::framework::Process::Destroy}, // 0x007EFF50 (instance)
    {&oml::framework::Process::Create<AcNpcSpUomasa>, &oml::framework::Process::Destroy}, // 0x007EDEB4 (instance)
    {&oml::framework::Process::Create<AcNpcSpUomasa>, &oml::framework::Process::Destroy}, // 0x007EDEB4 (instance) AcNpcSpUomasaTent
    {&oml::framework::Process::Create<AcNpcSpShopCatherine>, &oml::framework::Process::Destroy}, // 0x007F1A88 (instance)
    {&oml::framework::Process::Create<AcNpcSpShopCamp>, &oml::framework::Process::Destroy}, // 0x007EF3D4 (instance)
    {&oml::framework::Process::Create<AcNpcSpShopFuko>, &oml::framework::Process::Destroy}, // 0x007EF3F8 (instance)
    {&oml::framework::Process::Create<AcNpcSpShopGrace>, &oml::framework::Process::Destroy}, // 0x007EFF74 (instance)
    {&oml::framework::Process::Create<AcNpcSpShopIsland>, &oml::framework::Process::Destroy}, // 0x007F074C (instance)
    {&oml::framework::Process::Create<AcNpcSpShopKinuyo>, &oml::framework::Process::Destroy}, // 0x007F0770 (instance)
    {&oml::framework::Process::Create<AcNpcSpShopKate>, &oml::framework::Process::Destroy}, // 0x007EF41C (instance)
    {&oml::framework::Process::Create<AcNpcSpShopGardening>, &oml::framework::Process::Destroy}, // 0x007F1AAC (instance)
    {&oml::framework::Process::Create<AcNpcSpShopPoliceA>, &oml::framework::Process::Destroy}, // 0x007F0DEC (instance)
    {&oml::framework::Process::Create<AcNpcSpShopPoliceB>, &oml::framework::Process::Destroy}, // 0x007F0E10 (instance)
    {&oml::framework::Process::Create<AcNpcSpShopRecycle>, &oml::framework::Process::Destroy}, // 0x007F0E34 (instance)
    {&oml::framework::Process::Create<AcNpcSpShopRemake>, &oml::framework::Process::Destroy}, // 0x007F0794 (instance)
    {&oml::framework::Process::Create<AcNpcSpShopShoes>, &oml::framework::Process::Destroy}, // 0x007EFF94 (instance)
    {&oml::framework::Process::Create<AcNpcSpShopTanukichi>, &oml::framework::Process::Destroy}, // 0x007F1AF0 (instance)
    {&oml::framework::Process::Create<AcNpcSpShopTubukichi>, &oml::framework::Process::Destroy}, // 0x007F1B14 (instance)
    {&oml::framework::Process::Create<AcNpcSpShopMamekichi>, &oml::framework::Process::Destroy}, // 0x007F1ACC (instance)
    {&oml::framework::Process::Create<AcNpcSpShopTunekichi>, &oml::framework::Process::Destroy}, // 0x007F1B38 (instance)
    {&oml::framework::Process::Create<AcNpcSpTunekichiEvent>, &oml::framework::Process::Destroy}, // 0x007F2180 (instance)
    {&oml::framework::Process::Create<AcNpcSpTourDesk>, &oml::framework::Process::Destroy}, // 0x007EF464 (instance)
    {&oml::framework::Process::Create<AcNpcSpYutarou>, &oml::framework::Process::Destroy}, // 0x007EE72C (instance)
    {&oml::framework::Process::Create<AcNpcSpYutarouVisit>, &oml::framework::Process::Destroy}, // 0x007F16E4 (instance)
    {&oml::framework::Process::Create<AcNpcSpTakumiRealEstate>, &oml::framework::Process::Destroy}, // 0x007F2634 (instance)
    {&oml::framework::Process::Create<AcNpcSpManualImport>, &oml::framework::Process::Destroy}, // 0x007F1654 (instance)
    {&oml::framework::Process::Create<AcNpcSpSecretaryTakumiImport>, &oml::framework::Process::Destroy}, // 0x007F2DE8 (instance)
    {&oml::framework::Process::Create<AcNpcSpSeniorTakumiImport>, &oml::framework::Process::Destroy}, // 0x007F2A40 (instance)
    {&oml::framework::Process::Create<AcNpcSpSecretaryUpdateTrain>, &oml::framework::Process::Destroy}, // 0x007F2D80 (instance)
    {&oml::framework::Process::Create<AcNpcSpTakumiChipTutorial>, &oml::framework::Process::Destroy}, // 0x007F2A64 (instance)
    {&oml::framework::Process::Create<AcNpcSpExchangeMaster>, &oml::framework::Process::Destroy}, // 0x007F20AC (instance)
    {&oml::framework::Process::Create<AcNpcSpExchangeReset>, &oml::framework::Process::Destroy}, // 0x007F19D4 (instance)
    {&oml::framework::Process::Create<AcNpcTour>, &oml::framework::Process::Destroy}, // 0x007F3750 (instance)
    {&oml::framework::Process::Create<AcNpcCamp>, &oml::framework::Process::Destroy}, // 0x007F372C (instance)
    {&oml::framework::Process::Create<AcNpcAutoCamp>, &oml::framework::Process::Destroy}, // 0x007EDD50 (instance)
    {&oml::framework::Process::Create<AcNpcAutoCampOut>, &oml::framework::Process::Destroy}, // 0x007EFF08 (instance)
    {&oml::framework::Process::Create<BsAutoCampBirdMgr>, &oml::framework::Process::Destroy}, // 0x007F08A8 (instance)
    {&oml::framework::Process::Create<AcAutoCampBird>, &oml::framework::Process::Destroy}, // 0x007EE1F0 (instance)
    {&oml::framework::Process::Create<AcAutoCampEntrySignboard>, &oml::framework::Process::Destroy}, // 0x007F281C (instance)
    {&oml::framework::Process::Create<BsSnowBallMgr>, &oml::framework::Process::Destroy}, // 0x007EE128 (instance)
    {&oml::framework::Process::Create<AcSnowBall>, &oml::framework::Process::Destroy}, // 0x007EC0D0 (instance)
    {&oml::framework::Process::Create<BsGeneralObj>, &oml::framework::Process::Destroy}, // 0x007ED478 (instance)
    {&oml::framework::Process::Create<BsCafeCupIn>, &oml::framework::Process::Destroy}, // 0x007EC714 (instance)
    {&oml::framework::Process::Create<AcPhotoMgr>, &oml::framework::Process::Destroy}, // 0x007EC088 (instance)
    {&oml::framework::Process::Create<BsGrowUp>, &oml::framework::Process::Destroy}, // 0x007F3464 (instance)
    {&oml::framework::Process::Create<BsCfl>, &oml::framework::Process::Destroy}, // 0x007F2ED4 (instance)
    {&oml::framework::Process::Create<ScBoot>, &oml::framework::Process::Destroy}, // 0x007F2F7C (instance)
    {&oml::framework::Process::Create<script::Base>, &oml::framework::Process::Destroy}, // 0x007F48F8 (instance) ScriptBase
    {&oml::framework::Process::Create<font::Base>, &oml::framework::Process::Destroy}, // 0x007F3C30 (instance) FontBase
    {&oml::framework::Process::Create<photo::BsInvoke>, &oml::framework::Process::Destroy}, // 0x007F3C74 (instance) PhotoBsInvoke
    {&oml::framework::Process::Create<BsCamera>, &oml::framework::Process::Destroy}, // 0x007F3404 (instance)
    {&oml::framework::Process::Create<BsShadowViewMgr>, &oml::framework::Process::Destroy}, // 0x007EFB60 (instance)
    {&oml::framework::Process::Create<BsShadowMapMgr>, &oml::framework::Process::Destroy}, // 0x007EEDA4 (instance)
    {&oml::framework::Process::Create<BsObjCheckMgr>, &oml::framework::Process::Destroy}, // 0x007EE108 (instance)
    {&oml::framework::Process::Create<BsTitle>, &oml::framework::Process::Destroy}, // 0x007F3198 (instance)
    {&oml::framework::Process::Create<BsNameWindow>, &oml::framework::Process::Destroy}, // 0x007EDA18 (instance)
    {&oml::framework::Process::Create<BsSvMgr>, &oml::framework::Process::Destroy}, // 0x007F3078 (instance)
    {&oml::framework::Process::Create<BsMenuMgr>, &oml::framework::Process::Destroy}, // 0x007F3AE4 (instance)
    {&oml::framework::Process::Create<BsHandCursor>, &oml::framework::Process::Destroy}, // 0x007ED4B8 (instance)
    {&oml::framework::Process::Create<BsMenuMain>, &oml::framework::Process::Destroy}, // 0x007EC244 (instance)
    {&oml::framework::Process::Create<BsMenuTab>, &oml::framework::Process::Destroy}, // 0x007F3B04 (instance)
    {&oml::framework::Process::Create<BsMenuMap>, &oml::framework::Process::Destroy}, // 0x007F3A4C (instance)
    {&oml::framework::Process::Create<BsMenuMapVillage>, &oml::framework::Process::Destroy}, // 0x007F024C (instance)
    {&oml::framework::Process::Create<BsMenuMapSelect>, &oml::framework::Process::Destroy}, // 0x007EF978 (instance)
    {&oml::framework::Process::Create<BsMenuMapIsland>, &oml::framework::Process::Destroy}, // 0x007EF8D8 (instance)
    {&oml::framework::Process::Create<BsMenuMapLobby>, &oml::framework::Process::Destroy}, // 0x007EEA64 (instance)
    {&oml::framework::Process::Create<BsMenuMapShoppingStreet>, &oml::framework::Process::Destroy}, // 0x007F2698 (instance)
    {&oml::framework::Process::Create<BsMenuMapModelHome>, &oml::framework::Process::Destroy}, // 0x007F11CC (instance)
    {&oml::framework::Process::Create<BsMenuItem>, &oml::framework::Process::Destroy}, // 0x007EC220 (instance)
    {&oml::framework::Process::Create<BsMenuBook>, &oml::framework::Process::Destroy}, // 0x007EC1B8 (instance)
    {&oml::framework::Process::Create<BsMenuMyDesign>, &oml::framework::Process::Destroy}, // 0x007EEAF0 (instance)
    {&oml::framework::Process::Create<BsMenuMyDesignSelect>, &oml::framework::Process::Destroy}, // 0x007F1E88 (instance)
    {&oml::framework::Process::Create<BsMenuMyDesignKeep>, &oml::framework::Process::Destroy}, // 0x007F135C (instance)
    {&oml::framework::Process::Create<BsMenuPassport>, &oml::framework::Process::Destroy}, // 0x007EEB14 (instance)
    {&oml::framework::Process::Create<BsMenuPassportForFriend>, &oml::framework::Process::Destroy}, // 0x007F27F8 (instance)
    {&oml::framework::Process::Create<BsMenuPassportForGhost>, &oml::framework::Process::Destroy}, // 0x007F2430 (instance)
    {&oml::framework::Process::Create<BsMenuPassportForPhoto>, &oml::framework::Process::Destroy}, // 0x007F2454 (instance)
    {&oml::framework::Process::Create<BsTimeBelWindow>, &oml::framework::Process::Destroy}, // 0x007EFB80 (instance)
    {&oml::framework::Process::Create<BsMenuItemChange>, &oml::framework::Process::Destroy}, // 0x007F01E0 (instance)
    {&oml::framework::Process::Create<BsMenuItemSelect>, &oml::framework::Process::Destroy}, // 0x007F0204 (instance)
    {&oml::framework::Process::Create<BsMenuItemMannequin>, &oml::framework::Process::Destroy}, // 0x007F1860 (instance)
    {&oml::framework::Process::Create<BsMenuSetupTime>, &oml::framework::Process::Destroy}, // 0x007EFAFC (instance)
    {&oml::framework::Process::Create<BsMenuAtm>, &oml::framework::Process::Destroy}, // 0x007F37D4 (instance)
    {&oml::framework::Process::Create<BsMenuNumberInput>, &oml::framework::Process::Destroy}, // 0x007F09CC (instance)
    {&oml::framework::Process::Create<BsMenuChest>, &oml::framework::Process::Destroy}, // 0x007EC7B0 (instance)
    {&oml::framework::Process::Create<BsMenuCoolbox>, &oml::framework::Process::Destroy}, // 0x007EE04C (instance)
    {&oml::framework::Process::Create<BsMenuRentalHaniwa>, &oml::framework::Process::Destroy}, // 0x007F1380 (instance)
    {&oml::framework::Process::Create<BsMenuSendMailLand>, &oml::framework::Process::Destroy}, // 0x007F142C (instance)
    {&oml::framework::Process::Create<BsMenuSendMailMe>, &oml::framework::Process::Destroy}, // 0x007F0340 (instance)
    {&oml::framework::Process::Create<BsMenuMailbox>, &oml::framework::Process::Destroy}, // 0x007EE070 (instance)
    {&oml::framework::Process::Create<BsMenuMailSelect>, &oml::framework::Process::Destroy}, // 0x007F0228 (instance)
    {&oml::framework::Process::Create<BsMenuLetter>, &oml::framework::Process::Destroy}, // 0x007ED830 (instance)
    {&oml::framework::Process::Create<BsMenuLetterEditer>, &oml::framework::Process::Destroy}, // 0x007F10A8 (instance)
    {&oml::framework::Process::Create<BsMenuLetterStock>, &oml::framework::Process::Destroy}, // 0x007F09A8 (instance)
    {&oml::framework::Process::Create<BsMenuLetterMgr>, &oml::framework::Process::Destroy}, // 0x007EF7E4 (instance)
    {&oml::framework::Process::Create<BsMenuBbsEditer>, &oml::framework::Process::Destroy}, // 0x007EF6C0 (instance)
    {&oml::framework::Process::Create<BsMenuBbsMgr>, &oml::framework::Process::Destroy}, // 0x007ED598 (instance)
    {&oml::framework::Process::Create<BsMenuBulletinBoard>, &oml::framework::Process::Destroy}, // 0x007F1818 (instance)
    {&oml::framework::Process::Create<BsSkb>, &oml::framework::Process::Destroy}, // 0x007F2EF4 (instance)
    {&oml::framework::Process::Create<BsMenuChat>, &oml::framework::Process::Destroy}, // 0x007EC1DC (instance)
    {&oml::framework::Process::Create<BsBalloonChat>, &oml::framework::Process::Destroy}, // 0x007EDFC0 (instance)
    {&oml::framework::Process::Create<BsTelop>, &oml::framework::Process::Destroy}, // 0x007F3174 (instance)
    {&oml::framework::Process::Create<BsMenuAudioPlayerMgr>, &oml::framework::Process::Destroy}, // 0x007F1C24 (instance)
    {&oml::framework::Process::Create<BsMenuAudioPlayer>, &oml::framework::Process::Destroy}, // 0x007F0984 (instance)
    {&oml::framework::Process::Create<BsMenuBestFriendRegister>, &oml::framework::Process::Destroy}, // 0x007F291C (instance)
    {&oml::framework::Process::Create<BsMenuSantaBagView>, &oml::framework::Process::Destroy}, // 0x007F13A4 (instance)
    {&oml::framework::Process::Create<BsMenuSantaBagSelect>, &oml::framework::Process::Destroy}, // 0x007F1EAC (instance)
    {&oml::framework::Process::Create<BsMenuBingoCard>, &oml::framework::Process::Destroy}, // 0x007EF7C0 (instance)
    {&oml::framework::Process::Create<BsMenuExplainPlate>, &oml::framework::Process::Destroy}, // 0x007F1068 (instance)
    {&oml::framework::Process::Create<BsMenuInputComment>, &oml::framework::Process::Destroy}, // 0x007F1088 (instance)
    {&oml::framework::Process::Create<BsMenuBorrowThingList>, &oml::framework::Process::Destroy}, // 0x007F231C (instance)
    {&oml::framework::Process::Create<BsMenuSignList>, &oml::framework::Process::Destroy}, // 0x007EECA8 (instance)
    {&oml::framework::Process::Create<BsMenuCredit>, &oml::framework::Process::Destroy}, // 0x007ED80C (instance)
    {&oml::framework::Process::Create<BsMenuWhatTreeIsThisTree>, &oml::framework::Process::Destroy}, // 0x007F2940 (instance)
    {&oml::framework::Process::Create<BsMenuBestFriendListMgr>, &oml::framework::Process::Destroy}, // 0x007F2678 (instance)
    {&oml::framework::Process::Create<BsMenuBestFriendList>, &oml::framework::Process::Destroy}, // 0x007F1C44 (instance)
    {&oml::framework::Process::Create<BsMenuFriendChat>, &oml::framework::Process::Destroy}, // 0x007F01C0 (instance)
    {&oml::framework::Process::Create<BsMenuFriendChatLog>, &oml::framework::Process::Destroy}, // 0x007F183C (instance)
    {&oml::framework::Process::Create<BsMenuRoomLightSwitch>, &oml::framework::Process::Destroy}, // 0x007F2340 (instance)
    {&oml::framework::Process::Create<BsTripList>, &oml::framework::Process::Destroy}, // 0x007EC264 (instance)
    {&oml::framework::Process::Create<BsMenuMiiSelect>, &oml::framework::Process::Destroy}, // 0x007EFA94 (instance)
    {&oml::framework::Process::Create<BsMenuMelody>, &oml::framework::Process::Destroy}, // 0x007ED9F4 (instance)
    {&oml::framework::Process::Create<BsMenuEdit>, &oml::framework::Process::Destroy}, // 0x007EC1FC (instance)
    {&oml::framework::Process::Create<BsMenuQRReader>, &oml::framework::Process::Destroy}, // 0x007EEB38 (instance)
    {&oml::framework::Process::Create<BsMenuCatalog>, &oml::framework::Process::Destroy}, // 0x007EE028 (instance)
    {&oml::framework::Process::Create<BsMenuReaction>, &oml::framework::Process::Destroy}, // 0x007EEC84 (instance)
    {&oml::framework::Process::Create<BsMenuTourSelect>, &oml::framework::Process::Destroy}, // 0x007F0364 (instance)
    {&oml::framework::Process::Create<BsMenuAreaSelect>, &oml::framework::Process::Destroy}, // 0x007F019C (instance)
    {&oml::framework::Process::Create<BsMenuAreaResult>, &oml::framework::Process::Destroy}, // 0x007F017C (instance)
    {&oml::framework::Process::Create<BsMenuQREncoder>, &oml::framework::Process::Destroy}, // 0x007EFADC (instance)
    {&oml::framework::Process::Create<BsMenuModelHomeBoard>, &oml::framework::Process::Destroy}, // 0x007F1C8C (instance)
    {&oml::framework::Process::Create<BsMenuMyDesignDreamPresent>, &oml::framework::Process::Destroy}, // 0x007F2BC0 (instance)
    {&oml::framework::Process::Create<BsMenuBg>, &oml::framework::Process::Destroy}, // 0x007F3484 (instance)
    {&oml::framework::Process::Create<BsMenuRoomMgr>, &oml::framework::Process::Destroy}, // 0x007EE094 (instance)
    {&oml::framework::Process::Create<BsMenuNfcReader>, &oml::framework::Process::Destroy}, // 0x007EFAB8 (instance)
    {&oml::framework::Process::Create<BsCommonDialog>, &oml::framework::Process::Destroy}, // 0x007EE8C0 (instance)
    {&oml::framework::Process::Create<BsMenuCamper>, &oml::framework::Process::Destroy}, // 0x007ED668 (instance)
    {&oml::framework::Process::Create<BsMenuInteriorEditor>, &oml::framework::Process::Destroy}, // 0x007F1C68 (instance)
    {&oml::framework::Process::Create<BsMenuRandomHeadsUp>, &oml::framework::Process::Destroy}, // 0x007F1884 (instance)
    {&oml::framework::Process::Create<BsMenuTicketExchange>, &oml::framework::Process::Destroy}, // 0x007F2068 (instance)
    {&oml::framework::Process::Create<BsMenuAmiiboPhoto>, &oml::framework::Process::Destroy}, // 0x007F0960 (instance)
    {&oml::framework::Process::Create<BsMenuAppraiser>, &oml::framework::Process::Destroy}, // 0x007EF6A0 (instance)
    {&oml::framework::Process::Create<BsPartsSaveMgr<svholder::MyDesign> >, &oml::framework::Process::Destroy}, // 0x007EED74 (instance) BsMyDesignSaveMgr
    {&oml::framework::Process::Create<BsPartsSaveMgr<svholder::Mail> >, &oml::framework::Process::Destroy}, // 0x007EED44 (instance) BsMailSaveMgr
    {&oml::framework::Process::Create<BsPartsSaveMgr<SvBestFriendList> >, &oml::framework::Process::Destroy}, // 0x007EED14 (instance) BsBestFriendSaveMgr
    {&oml::framework::Process::Create<BsSvDemo>, &oml::framework::Process::Destroy}, // 0x007F34CC (instance)
    {&oml::framework::Process::Create<BsHandItem>, &oml::framework::Process::Destroy}, // 0x007EC178 (instance)
    {&oml::framework::Process::Create<fgobj::Proc>, &oml::framework::Process::Destroy}, // 0x007F3C50 (instance) BsFgProc
    {&oml::framework::Process::Create<AcObjUnitCursor>, &oml::framework::Process::Destroy}, // 0x007EF488 (instance)
    {&oml::framework::Process::Create<BsGrRenderer>, &oml::framework::Process::Destroy}, // 0x007ED498 (instance)
    {&oml::framework::Process::Create<BsReturnSaveMgr>, &oml::framework::Process::Destroy}, // 0x007EFB3C (instance)
    {&oml::framework::Process::Create<demo::Proc>, &oml::framework::Process::Destroy}, // 0x007F3C10 (instance) BsDemoProc
    {&oml::framework::Process::Create<BsDemoCancelMgr>, &oml::framework::Process::Destroy}, // 0x007EF5A8 (instance)
    {&oml::framework::Process::Create<BsIncludeSave>, &oml::framework::Process::Destroy}, // 0x007EE008 (instance)
    {&oml::framework::Process::Create<BsUpdateSelect>, &oml::framework::Process::Destroy}, // 0x007EEDC4 (instance)
    {&oml::framework::Process::Create<BsTakumiFlowLoader>, &oml::framework::Process::Destroy}, // 0x007F1470 (instance)
    {&oml::framework::Process::Create<BsSeadParticleMgr>, &oml::framework::Process::Destroy}, // 0x007F0C48 (instance)
    {&oml::framework::Process::Create<BsSeadParticleDrawDefault>, &oml::framework::Process::Destroy}, // 0x007F2B58 (instance)
    {&oml::framework::Process::Create<BsSeadParticleDrawFootmark>, &oml::framework::Process::Destroy}, // 0x007F2BE4 (instance)
    {&oml::framework::Process::Create<BsSeadParticleDrawFireworks>, &oml::framework::Process::Destroy}, // 0x007F2DA4 (instance)
    {&oml::framework::Process::Create<BsSeadParticleDrawMinigame>, &oml::framework::Process::Destroy}, // 0x007F2C04 (instance)
    {&oml::framework::Process::Create<BsSeadParticleDraw2D>, &oml::framework::Process::Destroy}, // 0x007F208C (instance)
    {&oml::framework::Process::Create<BsModelEffectMgr>, &oml::framework::Process::Destroy}, // 0x007F0388 (instance)
};

// 0x001D3B28 (name is ours)
void SetProcessTables()
{
    oml::framework::ProcessManager::SetTables(s_ProcessInfos, s_ProcessFactories, PROCESS_TABLE_COUNT);
}
