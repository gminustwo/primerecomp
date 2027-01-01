#include "MetroidPrime/NScriptLoaderMP1.hpp"

#include "MetroidPrime/ScriptLoader/SLoadEntry.hpp"

CGameObjectComponent* const LoadActorMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadActorKeyframeMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadSpecialFunctionMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadAmbientAIMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadPlatformMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadEffectMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadDebrisMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadPlayerActorMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadAreaAttributesMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadStreamedAudioMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadSoundMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadVisorGooMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadPickupMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadContraptionMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadDoorMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadGunTurretMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadIntroBossMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadSpankWeedMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadThardusMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadAThardusRockProjectileMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadAtomicAlphaMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadAtomicBetaMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadGeemerMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadOculusMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadPufferMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadRidleyMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadBabygothMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadTryclopsMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadBloodFlowerMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadFlyingPirateMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadBurrowerMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadChozoGhostMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadDroneMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadSpacePirateMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadElitePirateMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadOmegaPirateMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadPuddleSporeMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadEyeBallMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadFireFleaMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadFlaahgraMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadFlaahgraTentacleMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadParasiteMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadFlickerBatMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadGarBeetleMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadIceSheegothMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadWarWaspMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadJellyZapMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadMagdoliteMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadMetareeMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadMetroidBetaMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadSeedlingMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadRipperMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadSnakeWeedSwarmMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadMetroidMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadMetroidPrimeRelayMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadFishCloudMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadPhazonHealingNoduleMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadMetroidPrimeStage2MP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadAEnergyBallMP1GOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadAScriptBeamMP1GOC(CInputStream& in, SGOComponentInfo& info);

// The components that only Prime 1 has.
static SLoadEntry sLoadEntries[178] = {
    LOAD_ENTRY_CONSTRUCT(0xb6200be6, CActorMP1GOC, LoadActorMP1GOC, SLdrActorMP1),
    LOAD_ENTRY(0xa856f484, CColorModulateMP1GOC, SLdrColorModulateMP1),
    LOAD_ENTRY(0x32aef7dd, CCounterMP1GOC, SLdrCounterMP1),
    LOAD_ENTRY(0x59bc6b3b, CDebugActorMP1GOC, SLdrDebugActorMP1),
    LOAD_ENTRY(0x8e4c86ec, CWaypointMP1GOC, SLdrWaypointMP1),
    LOAD_ENTRY(0x99ea4919, CPlayerMP1GOC, SLdrPlayerMP1),
    LOAD_ENTRY(0x79f02e11, CSpawnPointMP1GOC, SLdrSpawnPointMP1),
    LOAD_ENTRY(0x7003c6aa, CEnergyProjectileMP1GOC, SLdrEnergyProjectileMP1),
    LOAD_ENTRY(0x42a7692d, CControllerActionMP1GOC, SLdrControllerActionMP1),
    LOAD_ENTRY(0xf5ce0e14, CPlasmaProjectileMP1GOC, SLdrPlasmaProjectileMP1),
    LOAD_ENTRY(0xe9f08e02, CBombMP1GOC, SLdrBombMP1),
    LOAD_ENTRY(0xd62862ca, CPowerBombMP1GOC, SLdrPowerBombMP1),
    LOAD_ENTRY(0x2ca49de4, CNewFlameThrowerMP1GOC, SLdrNewFlameThrowerMP1),
    LOAD_ENTRY(0x7191e814, CWaveBusterMP1GOC, SLdrWaveBusterMP1),
    LOAD_ENTRY(0x50e62ae4, CExplosionMP1GOC, SLdrExplosionMP1),
    LOAD_ENTRY(0x2cb074d1, CShockWaveMP1GOC, SLdrShockWaveMP1),
    LOAD_ENTRY(0x618b3777, CFlameThrowerMP1GOC, SLdrFlameThrowerMP1),
    LOAD_ENTRY(0xb130ab71, CIceAttackProjectileMP1GOC, SLdrIceAttackProjectileMP1),
    LOAD_ENTRY(0xdaf49ad2, CDamageEffectMP1GOC, SLdrDamageEffectMP1),
    LOAD_ENTRY(0x7059aa54, CCollisionActorMP1GOC, SLdrCollisionActorMP1),
    LOAD_ENTRY(0x1b78f9a4, CScriptRelayMP1GOC, SLdrScriptRelayMP1),
    LOAD_ENTRY(0x25c6d2a3, CTimerMP1GOC, SLdrTimerMP1),
    LOAD_ENTRY(0xf526fc2a, CTriggerMP1GOC, SLdrTriggerMP1),
    LOAD_ENTRY(0xc0e28b3d, CSwitchMP1GOC, SLdrSwitchMP1),
    LOAD_ENTRY(0xefa09db4, CAiJumpPointMP1GOC, SLdrAiJumpPointMP1),
    LOAD_ENTRY(0xa7c1e08d, CRumbleEffectMP1GOC, SLdrRumbleEffectMP1),
    LOAD_ENTRY_CONSTRUCT(0x3ce6630a, CActorKeyframeMP1GOC, LoadActorKeyframeMP1GOC, SLdrActorKeyframeMP1),
    LOAD_ENTRY(0xfc64463e, CSteamMP1GOC, SLdrSteamMP1),
    LOAD_ENTRY(0x50f2f67a, CBallTriggerMP1GOC, SLdrBallTriggerMP1),
    LOAD_ENTRY(0x1fab791d, CFirstPersonCameraMP1GOC, SLdrFirstPersonCameraMP1),
    LOAD_ENTRY(0x76a6385f, CBallCameraMP1GOC, SLdrBallCameraMP1),
    LOAD_ENTRY(0x4e9f22e, CFreeCameraMP1GOC, SLdrFreeCameraMP1),
    LOAD_ENTRY(0xe44d80f3, CInterpolationCameraMP1GOC, SLdrInterpolationCameraMP1),
    LOAD_ENTRY_CONSTRUCT(0x71337f4f, CSpecialFunctionMP1GOC, LoadSpecialFunctionMP1GOC, SLdrSpecialFunctionMP1),
    LOAD_ENTRY_CONSTRUCT(0xa497918d, CAmbientAIMP1GOC, LoadAmbientAIMP1GOC, SLdrAmbientAIMP1),
    LOAD_ENTRY(0x3391e02b, CActorRotateMP1GOC, SLdrActorRotateMP1),
    LOAD_ENTRY(0x1205609a, CMemoryRelayMP1GOC, SLdrMemoryRelayMP1),
    LOAD_ENTRY_CONSTRUCT(0xa12967fb, CPlatformMP1GOC, LoadPlatformMP1GOC, SLdrPlatformMP1),
    LOAD_ENTRY_CONSTRUCT(0xb421cdcb, CEffectMP1GOC, LoadEffectMP1GOC, SLdrEffectMP1),
    LOAD_ENTRY(0x77e59f98, CHUDMemoMP1GOC, SLdrHUDMemoMP1),
    LOAD_ENTRY(0xdcb49607, CDamageableTriggerMP1GOC, SLdrDamageableTriggerMP1),
    LOAD_ENTRY(0x12db855d, CWaterMP1GOC, SLdrWaterMP1),
    LOAD_ENTRY(0x2eaec98, CCameraMP1GOC, SLdrCameraMP1),
    LOAD_ENTRY(0x8bedb563, CVisorFlareMP1GOC, SLdrVisorFlareMP1),
    LOAD_ENTRY(0x6665f6df, CDebrisExtendedMP1GOC, SLdrDebrisExtendedMP1),
    LOAD_ENTRY_CONSTRUCT(0xe7a0171, CDebrisMP1GOC, LoadDebrisMP1GOC, SLdrDebrisMP1),
    LOAD_ENTRY(0x2fa104ff, CWorldTeleporterTooMP1GOC, SLdrWorldTeleporterTooMP1),
    LOAD_ENTRY_CONSTRUCT(0xdb389155, CPlayerActorMP1GOC, LoadPlayerActorMP1GOC, SLdrPlayerActorMP1),
    LOAD_ENTRY(0xf649eec3, CCameraWaypointMP1GOC, SLdrCameraWaypointMP1),
    LOAD_ENTRY_CONSTRUCT(0x48f8341d, CAreaAttributesMP1GOC, LoadAreaAttributesMP1GOC, SLdrAreaAttributesMP1),
    LOAD_ENTRY(0xd5c1882, CPointOfInterestMP1GOC, SLdrPointOfInterestMP1),
    LOAD_ENTRY(0xcc92b31b, CCameraBlurKeyframeMP1GOC, SLdrCameraBlurKeyframeMP1),
    LOAD_ENTRY(0x750702ea, CCameraFilterKeyframeMP1GOC, SLdrCameraFilterKeyframeMP1),
    LOAD_ENTRY_CONSTRUCT(0x7e1f2807, CStreamedAudioMP1GOC, LoadStreamedAudioMP1GOC, SLdrStreamedAudioMP1),
    LOAD_ENTRY_CONSTRUCT(0x46787ddd, CSoundMP1GOC, LoadSoundMP1GOC, SLdrSoundMP1),
    LOAD_ENTRY(0x3bab18a0, CMidiMP1GOC, SLdrMidiMP1),
    LOAD_ENTRY_CONSTRUCT(0xcb5682c4, CVisorGooMP1GOC, LoadVisorGooMP1GOC, SLdrVisorGooMP1),
    LOAD_ENTRY(0x9b0f9c29, CCameraShakerOldMP1GOC, SLdrCameraShakerOldMP1),
    LOAD_ENTRY(0x99dfc912, CCameraShakerNewMP1GOC, SLdrCameraShakerNewMP1),
    LOAD_ENTRY(0xdf4fcca3, CRandomRelayMP1GOC, SLdrRandomRelayMP1),
    LOAD_ENTRY(0x3168fe6, CNotSTD_DockMP1GOC, SLdrNotSTD_DockMP1),
    LOAD_ENTRY_CONSTRUCT(0x36386a69, CPickupMP1GOC, LoadPickupMP1GOC, SLdrPickupMP1),
    LOAD_ENTRY(0xeb82e3b, CGrapplePointMP1GOC, SLdrGrapplePointMP1),
    LOAD_ENTRY_CONSTRUCT(0xb5cd58cd, CContraptionMP1GOC, LoadContraptionMP1GOC, SLdrContraptionMP1),
    LOAD_ENTRY_CONSTRUCT(0x564a1641, CDoorMP1GOC, LoadDoorMP1GOC, SLdrDoorMP1),
    LOAD_ENTRY(0xcd695064, CRoomAcousticsMP1GOC, SLdrRoomAcousticsMP1),
    LOAD_ENTRY(0x23f1e994, CPlayerHintMP1GOC, SLdrPlayerHintMP1),
    LOAD_ENTRY_CONSTRUCT(0x1704c1f0, CGunTurretMP1GOC, LoadGunTurretMP1GOC, SLdrGunTurretMP1),
    LOAD_ENTRY(0x4ca870ef, CCameraHintTriggerMP1GOC, SLdrCameraHintTriggerMP1),
    LOAD_ENTRY(0x8ee5d87e, CGeneratorMP1GOC, SLdrGeneratorMP1),
    LOAD_ENTRY(0x16b8b319, CWallCrawlerSwarmMP1GOC, SLdrWallCrawlerSwarmMP1),
    LOAD_ENTRY(0x2131945e, CDistanceFogMP1GOC, SLdrDistanceFogMP1),
    LOAD_ENTRY(0xad191c7e, CCameraHintMP1GOC, SLdrCameraHintMP1),
    LOAD_ENTRY(0x3c832ec7, CEnvFxDensityControllerMP1GOC, SLdrEnvFxDensityControllerMP1),
    LOAD_ENTRY(0x7d070ef0, CElectroMagneticPulseMP1GOC, SLdrElectroMagneticPulseMP1),
    LOAD_ENTRY(0x176f6f27, CCameraPitchVolumeMP1GOC, SLdrCameraPitchVolumeMP1),
    LOAD_ENTRY(0x4ca59eb7, CPickupGeneratorMP1GOC, SLdrPickupGeneratorMP1),
    LOAD_ENTRY(0x47e5d68b, CMazeNodeMP1GOC, SLdrMazeNodeMP1),
    LOAD_ENTRY(0xc6e2de1f, CPathCameraMP1GOC, SLdrPathCameraMP1),
    LOAD_ENTRY(0x2b3ad4b6, CCoverPointMP1GOC, SLdrCoverPointMP1),
    LOAD_ENTRY(0x93c5b36d, CRadialDamageMP1GOC, SLdrRadialDamageMP1),
    LOAD_ENTRY(0xacc3ce1e, CPhazonPoolMP1GOC, SLdrPhazonPoolMP1),
    LOAD_ENTRY(0xd4cd5e63, CSpiderBallAttractionSurfaceMP1GOC, SLdrSpiderBallAttractionSurfaceMP1),
    LOAD_ENTRY(0xc7668e15, CSpiderBallWaypointMP1GOC, SLdrSpiderBallWaypointMP1),
    LOAD_ENTRY(0x48ae7ca9, CTargetingPointMP1GOC, SLdrTargetingPointMP1),
    LOAD_ENTRY_CONSTRUCT(0x65ee9092, CIntroBossMP1GOC, LoadIntroBossMP1GOC, SLdrIntroBossMP1),
    LOAD_ENTRY(0x3ab7170d, CRippleMP1GOC, SLdrRippleMP1),
    LOAD_ENTRY(0xc30c5758, CTeamAiMgrMP1GOC, SLdrTeamAiMgrMP1),
    LOAD_ENTRY(0x33d9ffa6, CThermalHeatFaderMP1GOC, SLdrThermalHeatFaderMP1),
    LOAD_ENTRY(0x36b8d0d0, CSpindleCameraMP1GOC, SLdrSpindleCameraMP1),
    LOAD_ENTRY_CONSTRUCT(0x705b28fc, CSpankWeedMP1GOC, LoadSpankWeedMP1GOC, SLdrSpankWeedMP1),
    LOAD_ENTRY(0x17db2246, CShadowProjectorMP1GOC, SLdrShadowProjectorMP1),
    LOAD_ENTRY(0x7a4bc122, CWorldLightFaderMP1GOC, SLdrWorldLightFaderMP1),
    LOAD_ENTRY_CONSTRUCT(0xeaa40b01, CThardusMP1GOC, LoadThardusMP1GOC, SLdrThardusMP1),
    LOAD_ENTRY_CONSTRUCT(0x2249224e, CAThardusRockProjectileMP1GOC,
                         LoadAThardusRockProjectileMP1GOC, SLdrAThardusRockProjectileMP1),
    LOAD_ENTRY_CONSTRUCT(0x61653ed2, CAtomicAlphaMP1GOC, LoadAtomicAlphaMP1GOC, SLdrAtomicAlphaMP1),
    LOAD_ENTRY_CONSTRUCT(0x87412090, CAtomicBetaMP1GOC, LoadAtomicBetaMP1GOC, SLdrAtomicBetaMP1),
    LOAD_ENTRY_CONSTRUCT(0xb99d2b06, CGeemerMP1GOC, LoadGeemerMP1GOC, SLdrGeemerMP1),
    LOAD_ENTRY_CONSTRUCT(0x9eaf010, COculusMP1GOC, LoadOculusMP1GOC, SLdrOculusMP1),
    LOAD_ENTRY_CONSTRUCT(0xada0ec66, CPufferMP1GOC, LoadPufferMP1GOC, SLdrPufferMP1),
    LOAD_ENTRY(0xf800eff9, CBouncyGrenadeMP1GOC, SLdrBouncyGrenadeMP1),
    LOAD_ENTRY_CONSTRUCT(0x4f9d71ec, CRidleyMP1GOC, LoadRidleyMP1GOC, SLdrRidleyMP1),
    LOAD_ENTRY_CONSTRUCT(0x254d4d49, CBabygothMP1GOC, LoadBabygothMP1GOC, SLdrBabygothMP1),
    LOAD_ENTRY_CONSTRUCT(0x1498ba74, CTryclopsMP1GOC, LoadTryclopsMP1GOC, SLdrTryclopsMP1),
    LOAD_ENTRY_CONSTRUCT(0x4deb1e3a, CBloodFlowerMP1GOC, LoadBloodFlowerMP1GOC, SLdrBloodFlowerMP1),
    LOAD_ENTRY_CONSTRUCT(0x6cfa6902, CFlyingPirateMP1GOC, LoadFlyingPirateMP1GOC, SLdrFlyingPirateMP1),
    LOAD_ENTRY_CONSTRUCT(0x1c3d435d, CBurrowerMP1GOC, LoadBurrowerMP1GOC, SLdrBurrowerMP1),
    LOAD_ENTRY_CONSTRUCT(0x84b92d36, CChozoGhostMP1GOC, LoadChozoGhostMP1GOC, SLdrChozoGhostMP1),
    LOAD_ENTRY_CONSTRUCT(0x50b7576d, CDroneMP1GOC, LoadDroneMP1GOC, SLdrDroneMP1),
    LOAD_ENTRY_CONSTRUCT(0xeb1f342, CSpacePirateMP1GOC, LoadSpacePirateMP1GOC, SLdrSpacePirateMP1),
    LOAD_ENTRY_CONSTRUCT(0xf4326a02, CElitePirateMP1GOC, LoadElitePirateMP1GOC, SLdrElitePirateMP1),
    LOAD_ENTRY_CONSTRUCT(0x7f2845c7, COmegaPirateMP1GOC, LoadOmegaPirateMP1GOC, SLdrOmegaPirateMP1),
    LOAD_ENTRY_CONSTRUCT(0x242c3c90, CPuddleSporeMP1GOC, LoadPuddleSporeMP1GOC, SLdrPuddleSporeMP1),
    LOAD_ENTRY_CONSTRUCT(0xc963cc17, CEyeBallMP1GOC, LoadEyeBallMP1GOC, SLdrEyeBallMP1),
    LOAD_ENTRY_CONSTRUCT(0x52ebc2a7, CFireFleaMP1GOC, LoadFireFleaMP1GOC, SLdrFireFleaMP1),
    LOAD_ENTRY_CONSTRUCT(0x3c669acb, CFlaahgraMP1GOC, LoadFlaahgraMP1GOC, SLdrFlaahgraMP1),
    LOAD_ENTRY_CONSTRUCT(0x30a6b6de, CFlaahgraTentacleMP1GOC, LoadFlaahgraTentacleMP1GOC, SLdrFlaahgraTentacleMP1),
    LOAD_ENTRY(0xfffba0c, CFlaahgraProjectileMP1RuntimeGOC, SLdrFlaahgraProjectileMP1Runtime),
    LOAD_ENTRY(0xd2806770, CFlaahgraPlantsMP1RuntimeGOC, SLdrFlaahgraPlantsMP1Runtime),
    LOAD_ENTRY(0xdb9430c7, CFlaahgraRendererMP1RuntimeGOC, SLdrFlaahgraRendererMP1Runtime),
    LOAD_ENTRY_CONSTRUCT(0xbe462b0e, CParasiteMP1GOC, LoadParasiteMP1GOC, SLdrParasiteMP1),
    LOAD_ENTRY_CONSTRUCT(0x1a03f50a, CFlickerBatMP1GOC, LoadFlickerBatMP1GOC, SLdrFlickerBatMP1),
    LOAD_ENTRY_CONSTRUCT(0xe8ca3ea0, CGarBeetleMP1GOC, LoadGarBeetleMP1GOC, SLdrGarBeetleMP1),
    LOAD_ENTRY_CONSTRUCT(0xcbe62855, CIceSheegothMP1GOC, LoadIceSheegothMP1GOC, SLdrIceSheegothMP1),
    LOAD_ENTRY_CONSTRUCT(0xb6e36fd4, CWarWaspMP1GOC, LoadWarWaspMP1GOC, SLdrWarWaspMP1),
    LOAD_ENTRY_CONSTRUCT(0xfe939195, CJellyZapMP1GOC, LoadJellyZapMP1GOC, SLdrJellyZapMP1),
    LOAD_ENTRY_CONSTRUCT(0xb0c4378e, CMagdoliteMP1GOC, LoadMagdoliteMP1GOC, SLdrMagdoliteMP1),
    LOAD_ENTRY_CONSTRUCT(0x1230fa75, CMetareeMP1GOC, LoadMetareeMP1GOC, SLdrMetareeMP1),
    LOAD_ENTRY_CONSTRUCT(0x55032cda, CMetroidBetaMP1GOC, LoadMetroidBetaMP1GOC, SLdrMetroidBetaMP1),
    LOAD_ENTRY_CONSTRUCT(0xb6b2691, CSeedlingMP1GOC, LoadSeedlingMP1GOC, SLdrSeedlingMP1),
    LOAD_ENTRY(0xbcf96c94, CTargetableProjectileMP1GOC, SLdrTargetableProjectileMP1),
    LOAD_ENTRY_CONSTRUCT(0xb5d157db, CRipperMP1GOC, LoadRipperMP1GOC, SLdrRipperMP1),
    LOAD_ENTRY_CONSTRUCT(0xac1c4aad, CSnakeWeedSwarmMP1GOC, LoadSnakeWeedSwarmMP1GOC, SLdrSnakeWeedSwarmMP1),
    LOAD_ENTRY_CONSTRUCT(0x7fc7debc, CMetroidMP1GOC, LoadMetroidMP1GOC, SLdrMetroidMP1),
    LOAD_ENTRY(0x719ee8c2, CPuddleToadGammaMP1GOC, SLdrPuddleToadGammaMP1),
    LOAD_ENTRY(0x41bc06dd, CFishCloudModifierMP1GOC, SLdrFishCloudModifierMP1),
    LOAD_ENTRY_CONSTRUCT(0x622f6b23, CMetroidPrimeRelayMP1GOC, LoadMetroidPrimeRelayMP1GOC, SLdrMetroidPrimeRelayMP1),
    LOAD_ENTRY(0x5048d44f, CGrapplePointMP1RuntimeGOC, SLdrGrapplePointMP1Runtime),
    LOAD_ENTRY(0xd909c936, CControlledPlatformMP1RuntimeGOC, SLdrControlledPlatformMP1Runtime),
    LOAD_ENTRY_CONSTRUCT(0x4e8a3ce2, CFishCloudMP1GOC, LoadFishCloudMP1GOC, SLdrFishCloudMP1),
    LOAD_ENTRY_CONSTRUCT(0xa68d2eb5, CPhazonHealingNoduleMP1GOC, LoadPhazonHealingNoduleMP1GOC,
                         SLdrPhazonHealingNoduleMP1),
    LOAD_ENTRY(0xae757b71, CMetroidPrimeMP1GOC, SLdrMetroidPrimeMP1),
    LOAD_ENTRY(0x5797d3c7, CProxyPlayerMP1GOC, SLdrProxyPlayerMP1),
    LOAD_ENTRY_CONSTRUCT(0x980ef312, CMetroidPrimeStage2MP1GOC, LoadMetroidPrimeStage2MP1GOC, SLdrMetroidPrimeStage2MP1),
    LOAD_ENTRY(0x9b592020, CVisorFlareMP1RuntimeGOC, SLdrVisorFlareMP1Runtime),
    LOAD_ENTRY(0xd39988c0, CDroneLaserMP1RuntimeGOC, SLdrDroneLaserMP1Runtime),
    LOAD_ENTRY(0xdcf9614b, CDeathCameraEffectMP1RuntimeGOC, SLdrDeathCameraEffectMP1Runtime),
    LOAD_ENTRY(0x27116d98, CElitePirateGrenadeLauncherMP1RuntimeGOC, SLdrElitePirateGrenadeLauncherMP1Runtime),
    LOAD_ENTRY(0x7cf4c8c0, CPoisonProjectileMP1GOC, SLdrPoisonProjectileMP1),
    LOAD_ENTRY(0x1e3517fc, CMissileTargetMP1GOC, SLdrMissileTargetMP1),
    LOAD_ENTRY(0x42020da4, CDestroyableRockMP1RuntimeGOC, SLdrDestroyableRockMP1Runtime),
    LOAD_ENTRY(0x6ea08bad, CRoomOcclusionOverrideMP1GOC, SLdrRoomOcclusionOverrideMP1),
    LOAD_ENTRY(0x82980e58, CElectricBeamProjectileMP1RuntimeGOC, SLdrElectricBeamProjectileMP1Runtime),
    LOAD_ENTRY(0xe5740bfd, CCameraOverrideMP1GOC, SLdrCameraOverrideMP1),
    LOAD_ENTRY(0xcb3b5bea, CAnimatedCameraMP1GOC, SLdrAnimatedCameraMP1),
    LOAD_ENTRY(0x85e5e721, CARepulsorMP1GOC, SLdrARepulsorMP1),
    LOAD_ENTRY(0x90905f24, CPlayerStateChangeMP1GOC, SLdrPlayerStateChangeMP1),
    LOAD_ENTRY_CONSTRUCT(0xae09e5e2, CAEnergyBallMP1GOC, LoadAEnergyBallMP1GOC, SLdrAEnergyBallMP1),
    LOAD_ENTRY_CONSTRUCT(0x515541d, CAScriptBeamMP1GOC, LoadAScriptBeamMP1GOC, SLdrAScriptBeamMP1),
    LOAD_ENTRY(0xeb70cd36, CSustainedPlayerDamageMP1RuntimeGOC, SLdrSustainedPlayerDamageMP1Runtime),
    LOAD_ENTRY(0x104a7116, CHUDManagerMP1GOC, SLdrHUDManagerMP1),
    LOAD_ENTRY(0x7383d6b5, CScriptHUDBillboardEffectMP1GOC, SLdrScriptHUDBillboardEffectMP1),
    LOAD_ENTRY(0x333f83d4, CRumbleEventResponderMP1GOC, SLdrRumbleEventResponderMP1),
    LOAD_ENTRY(0x14d107fe, CCinematicStateProxyMP1GOC, SLdrCinematicStateProxyMP1),
    LOAD_ENTRY(0x63b6ecdc, CHUDBillboardFreezeEffectTestMP1GOC, SLdrHUDBillboardFreezeEffectTestMP1),
    LOAD_ENTRY(0xc1fac87d, CScriptedOcclusionVolumeMP1GOC, SLdrScriptedOcclusionVolumeMP1),
    LOAD_ENTRY(0x8a12a2f9, CMaterialVariableDriverMP1GOC, SLdrMaterialVariableDriverMP1),
    LOAD_ENTRY(0xe12aae70, CEffectProxyMP1GOC, SLdrEffectProxyMP1),
    LOAD_ENTRY(0xf06785e1, CCinematicMP1GOC, SLdrCinematicMP1),
    LOAD_ENTRY(0x73a6d8f1, CPhazonDriverMP1GOC, SLdrPhazonDriverMP1),
    LOAD_ENTRY(0x55a188f6, CAmbientParticleEffectPrimitiveShapeProviderMP1GOC,
               SLdrAmbientParticleEffectPrimitiveShapeProviderMP1),
    LOAD_ENTRY(0x98eea4ca, CXRayHintMP1GOC, SLdrXRayHintMP1),
    LOAD_ENTRY(0x6a7a53b0, CCameraWaterStateProxyMP1GOC, SLdrCameraWaterStateProxyMP1),
    LOAD_ENTRY(0xdf22bd66, CWaterTransitionMP1GOC, SLdrWaterTransitionMP1),
    LOAD_ENTRY(0x8b8689d, CAreaOcclusionModifierMP1GOC, SLdrAreaOcclusionModifierMP1),
    LOAD_ENTRY(0x9feab9b3, CBakedLightingPriorityModifierMP1GOC, SLdrBakedLightingPriorityModifierMP1),
    LOAD_ENTRY(0x451c85b6, CAutoExposureHintMP1GOC, SLdrAutoExposureHintMP1),
    LOAD_ENTRY(0x427c6c50, CActorIceDarkenerMP1GOC, SLdrActorIceDarkenerMP1),
};
static rstl::ncrc_ptr< SLoadEntryListInfo > sLoadList;

void NScriptLoaderMP1::RegisterComponentLoaders() {
  sLoadList = rstl::make_ncrc_ptr< SLoadEntryListInfo >(178u, sLoadEntries);
  NScriptLoader::RegisterExtendedLoadList(sLoadList);
}

void NScriptLoaderMP1::UnregisterComponentLoaders() {
  NScriptLoader::UnregisterExtendedLoadList(sLoadList);
  sLoadList = rstl::ncrc_ptr< SLoadEntryListInfo >();
}
