#include "MetroidPrime/ScriptLoader/NComponentLoader.hpp"

#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptDataCache.hpp"
#include "Kyoto/CValueVersionIdManager.hpp"
#include "MetroidPrime/SGOComponentInstanceData.hpp"
#include "MetroidPrime/ScriptLoader/CScriptLoadContext.hpp"
#include "MetroidPrime/ScriptLoader/SGOComponentProperties.hpp"
#include "MetroidPrime/ScriptLoader/SLoadEntry.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"

CGameObjectComponent* const LoadEntityGOC(CInputStream& in, SGOComponentInfo& info);
const rstl::memory_description ComputeSizeForEntityGOC(rstl::memory_description size,
                                       const SGOComponentInstanceData& instance, const SGOComponentProperties& properties);
CGameObjectComponent* const LoadRenderWorldGOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadGeneratorGOC(CInputStream& in, SGOComponentInfo& info);
const rstl::memory_description ComputeSizeForSplineMotionGOC(rstl::memory_description size,
                                       const SGOComponentInstanceData& instance, const SGOComponentProperties& properties);
const rstl::memory_description ComputeSizeForActorKeyframeGOC(rstl::memory_description size,
                                       const SGOComponentInstanceData& instance, const SGOComponentProperties& properties);
CGameObjectComponent* const LoadExplosionGOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadRespawnGOC(CInputStream& in, SGOComponentInfo& info);
const rstl::memory_description ComputeSizeForRespawnGOC(rstl::memory_description size,
                                       const SGOComponentInstanceData& instance, const SGOComponentProperties& properties);
CGameObjectComponent* const LoadWaterRenderVolumeGOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadAIGeneratorGOC(CInputStream& in, SGOComponentInfo& info);
CGameObjectComponent* const LoadDebugMenuItemsDefinitionGOC(CInputStream& in, SGOComponentInfo& info);

// Every kind of component that the engine has.
static struct {
  SLoadEntry mEntries[478];
  bool x4ab0_; // nobody uses it
  bool mSorted;
} sLoadEntries = {{
    LOAD_ENTRY_WITH(0x749749f1, ComputeSizeForEntityGOC, LoadEntityGOC, SLdrEntityProperties),
    LOAD_ENTRY(0x4ec5fa3a, CFakePlayerControlsGOC, SLdrFakePlayerControls),
    LOAD_ENTRY(0x57153aa4, CStaticCollisionGOC, SLdrStaticCollision),
    LOAD_ENTRY_CONSTRUCT(0x41956904, CRenderWorldGOC, LoadRenderWorldGOC, SLdrRenderWorld),
    LOAD_ENTRY(0xb4361e7b, CActorCollisionGOC, SLdrActorCollision),
    LOAD_ENTRY(0x2be8bc19, CLightStaticGOC, SLdrLightStatic),
    LOAD_ENTRY(0x9ee5541d, CLightDynamicGOC, SLdrLightDynamic),
    LOAD_ENTRY(0xcd098f70, CEffectGOC, SLdrEffect),
    LOAD_ENTRY(0x8fe0bfc9, CRelayGOC, SLdrRelay),
    LOAD_ENTRY(0xa7db53c1, CCounterGOC, SLdrCounter),
    LOAD_ENTRY(0x9e8a4940, CTimerGOC, SLdrTimer),
    LOAD_ENTRY(0xd616ee8b, CControllerActionGOC, SLdrControllerAction),
    LOAD_ENTRY(0xd898656d, CWaypointGOC, SLdrWaypoint),
    LOAD_ENTRY(0xf0240d23, CPathControlGOC, SLdrPathControl),
    LOAD_ENTRY(0x4fe57689, CCameraHintGOC, SLdrCameraHint),
    LOAD_ENTRY(0x97e65ddd, CTouchableTriggerGOC, SLdrTouchableTrigger),
    LOAD_ENTRY(0x1a4117ab, CTouchGOC, SLdrTouch),
    LOAD_ENTRY(0xc49d730e, CTriggerLogicGOC, SLdrTriggerLogic),
    LOAD_ENTRY(0x1349e5ac, CCustomInterpolationGOC, SLdrCustomInterpolation),
    LOAD_ENTRY(0xc1f64515, CCameraTargetGOC, SLdrCameraTarget),
    LOAD_ENTRY_CONSTRUCT(0xde522669, CGeneratorGOC, LoadGeneratorGOC, SLdrGenerator),
    LOAD_ENTRY_WITH(0x2c4f2d31, ComputeSizeForSplineMotionGOC,
                    NScriptLoader::ConstructComponent< class CSplineMotionGOC >, SLdrSplineMotion),
    LOAD_ENTRY(0x21c57d2b, CDynamicActorCollisionGOC, SLdrDynamicActorCollision),
    LOAD_ENTRY(0xdf31ec16, CRenderGOC, SLdrRender),
    LOAD_ENTRY(0xbde4ab05, CTakeDamageGOC, SLdrTakeDamage),
    LOAD_ENTRY(0x5453c979, CAnimationMountRiderGOC, SLdrAnimationMountRider),
    LOAD_ENTRY(0x46fad23, CTimerSequenceGOC, SLdrTimerSequence),
    LOAD_ENTRY(0x3175df36, CApplyDamageGOC, SLdrApplyDamage),
    LOAD_ENTRY(0x65e2349b, CRelayRandomGOC, SLdrRelayRandom),
    LOAD_ENTRY(0xabbcfc6a, CRelayConditionalGOC, SLdrRelayConditional),
    LOAD_ENTRY(0xea30e0b1, CSpawnPointGOC, SLdrSpawnPoint),
    LOAD_ENTRY_WITH(0x1fb9af22, ComputeSizeForActorKeyframeGOC,
                    NScriptLoader::ConstructComponent< class CActorKeyframeGOC >, SLdrActorKeyframe),
    LOAD_ENTRY(0x10ea9ec8, CObjectFollowGOC, SLdrObjectFollow),
    LOAD_ENTRY(0x481ea5af, CPickupGOC, SLdrPickup),
    LOAD_ENTRY(0xbc9a60ae, CCameraManagerGOC, SLdrCameraManager),
    LOAD_ENTRY(0xb85d6790, CColorModifierGOC, SLdrColorModifier),
    LOAD_ENTRY_CONSTRUCT(0x21c14b0, CExplosionGOC, LoadExplosionGOC, SLdrExplosion),
    LOAD_ENTRY(0x16702f15, CReloadSetLoaderGOC, SLdrReloadSetLoader),
    LOAD_ENTRY(0x660fc7c1, CCheckpointGOC, SLdrCheckpoint),
    LOAD_ENTRY(0x8c2ccfac, CPlayerRespawnGOC, SLdrPlayerRespawn),
    LOAD_ENTRY(0xc0281ae7, CImpulseDriverGOC, SLdrImpulseDriver),
    LOAD_ENTRY(0x6e89be7, CHealthGOC, SLdrHealth),
    LOAD_ENTRY_WITH(0x9373fec0, ComputeSizeForRespawnGOC, LoadRespawnGOC, SLdrRespawn),
    LOAD_ENTRY(0xc7b43da6, CActorInteractionGOC, SLdrActorInteraction),
    LOAD_ENTRY(0x78d8893a, CCameraTargetPlayerGOC, SLdrCameraTargetPlayer),
    LOAD_ENTRY(0xce22001e, CPoiObjectGOC, SLdrPoiObject),
    LOAD_ENTRY(0xfdd83489, CSoundGOC, SLdrSound),
    LOAD_ENTRY(0xccad4bd9, CPerformanceGroupControllerGOC, SLdrPerformanceGroupController),
    LOAD_ENTRY(0x502506d6, CTouchSetGOC, SLdrTouchSet),
    LOAD_ENTRY(0xe1e1c49c, CLiquidVolumeGOC, SLdrLiquidVolume),
    LOAD_ENTRY(0x6c5d597d, CNearVisibleGOC, SLdrNearVisible),
    LOAD_ENTRY(0x3449a5df, CLiquidInhabitantGOC, SLdrLiquidInhabitant),
    LOAD_ENTRY(0x591d8f55, CCharacterPrimitivesCollisionGOC, SLdrCharacterPrimitivesCollision),
    LOAD_ENTRY(0xbd4cfa2f, CTriggerForceGOC, SLdrTriggerForce),
    LOAD_ENTRY(0x2131c235, CGroupSpawnGOC, SLdrGroupSpawn),
    LOAD_ENTRY(0x2751ebf2, CAnimationGridControllerGOC, SLdrAnimationGridController),
    LOAD_ENTRY(0x18b96d29, CTimerAnimationGridParamProviderGOC, SLdrTimerAnimationGridParamProvider),
    LOAD_ENTRY(0x343a47f7, CCameraShakerGOC, SLdrCameraShaker),
    LOAD_ENTRY(0x7e6063c8, CPlayerActorGOC, SLdrPlayerActor),
    LOAD_ENTRY(0x91f22dcf, CTippyGOC, SLdrTippy),
    LOAD_ENTRY(0x89f426f2, CCinematicCameraShotGOC, SLdrCinematicCameraShot),
    LOAD_ENTRY(0x1eb2749f, CConveyorModifierGOC, SLdrConveyorModifier),
    LOAD_ENTRY(0x73aecd92, CFogVolumeGOC, SLdrFogVolume),
    LOAD_ENTRY(0x845e492a, CRetronomeGOC, SLdrRetronome),
    LOAD_ENTRY_CONSTRUCT(0x23c5dff4, CWaterRenderVolumeGOC, LoadWaterRenderVolumeGOC, SLdrWaterRenderVolume),
    LOAD_ENTRY(0x55f80cce, CCinematicSkipHandlerGOC, SLdrCinematicSkipHandler),
    LOAD_ENTRY(0xf34edd1f, CInventoryItemGOC, SLdrInventoryItem),
    LOAD_ENTRY(0x18c0ad0f, CEndGameGOC, SLdrEndGame),
    LOAD_ENTRY(0x6302bbb3, CUVTransformGOC, SLdrUVTransform),
    LOAD_ENTRY(0x25899782, CMusicDataGOC, SLdrMusicData),
    LOAD_ENTRY(0x1ac8c8fd, CMusicStateControllerGOC, SLdrMusicStateController),
    LOAD_ENTRY(0x47a60dc3, CMusicSystemTransportGOC, SLdrMusicSystemTransport),
    LOAD_ENTRY(0x5cf17bfe, CAdapterManagerGOC, SLdrAdapterManager),
    LOAD_ENTRY(0x7f6d1cba, CRelayAutoFireGOC, SLdrRelayAutoFire),
    LOAD_ENTRY(0xd745dc42, CGraphicalTransitionGOC, SLdrGraphicalTransition),
    LOAD_ENTRY(0xfa3899c, CRetronomeDriverGOC, SLdrRetronomeDriver),
    LOAD_ENTRY(0xa7d1c922, CCausticVolumeGOC, SLdrCausticVolume),
    LOAD_ENTRY(0xba796fef, CPlaylistGOC, SLdrPlaylist),
    LOAD_ENTRY(0x24d9d323, CVoiceEffectGOC, SLdrVoiceEffect),
    LOAD_ENTRY(0xf7602744, CDSPGOC, SLdrDSP),
    LOAD_ENTRY(0x160e9af9, CRoomSettingsGOC, SLdrRoomSettings),
    LOAD_ENTRY(0x5746a908, CDynamicActorControlGOC, SLdrDynamicActorControl),
    LOAD_ENTRY(0xf442a668, CTimeKeyframeGOC, SLdrTimeKeyframe),
    LOAD_ENTRY(0xb6040870, CRelayProbabilityGameModeGOC, SLdrRelayProbabilityGameMode),
    LOAD_ENTRY(0x212bcdf5, CSimpleShadowGOC, SLdrSimpleShadow),
    LOAD_ENTRY(0x655c5175, CAudioBusControllerGOC, SLdrAudioBusController),
    LOAD_ENTRY(0xf6751a5d, CPlayerKeyframeGOC, SLdrPlayerKeyframe),
    LOAD_ENTRY(0xbe7fc29, CSurfaceControlGOC, SLdrSurfaceControl),
    LOAD_ENTRY(0xb6ec1a51, CSimpleSoundGOC, SLdrSimpleSound),
    LOAD_ENTRY(0xd2cac9a5, CLightGroupProxyGOC, SLdrLightGroupProxy),
    LOAD_ENTRY(0xbd040603, CLevelDarkenerGOC, SLdrLevelDarkener),
    LOAD_ENTRY(0xa72a9926, CRenderGroupGOC, SLdrRenderGroup),
    LOAD_ENTRY(0x3abcff68, CSkinSwapGOC, SLdrSkinSwap),
    LOAD_ENTRY(0xbff963d2, CStreamedMovieGOC, SLdrStreamedMovie),
    LOAD_ENTRY(0x7dcaf170, CBloomEffectGOC, SLdrBloomEffect),
    LOAD_ENTRY(0x1243c3e3, CProjectedSimpleShadowReceiverGOC, SLdrProjectedSimpleShadowReceiver),
    LOAD_ENTRY(0x4c53a836, CLoadUnitControllerGOC, SLdrLoadUnitController),
    LOAD_ENTRY(0xee0d6fd4, CDynamicLoadManagerGOC, SLdrDynamicLoadManager),
    LOAD_ENTRY(0x62913993, CAudioBusMixerGOC, SLdrAudioBusMixer),
    LOAD_ENTRY(0x8832ea4d, CFSMManagerGOC, SLdrFSMManager),
    LOAD_ENTRY(0x83cc17aa, CRoomControllerGOC, SLdrRoomController),
    LOAD_ENTRY(0xd0368513, CPathFindGOC, SLdrPathFind),
    LOAD_ENTRY(0xceafd99c, COrbitTargetGOC, SLdrOrbitTarget),
    LOAD_ENTRY(0x49bd721e, CNavigationMeshGOC, SLdrNavigationMesh),
    LOAD_ENTRY(0x4490513e, CNavigationMeshHintGOC, SLdrNavigationMeshHint),
    LOAD_ENTRY(0x85298bea, CNavigationOffMeshLinkGOC, SLdrNavigationOffMeshLink),
    LOAD_ENTRY(0xddea916d, CTonemapGOC, SLdrTonemap),
    LOAD_ENTRY(0x8061e045, CScreenSpaceAOGOC, SLdrScreenSpaceAO),
    LOAD_ENTRY(0x38acaaf1, CTextPaneGOC, SLdrTextPane),
    LOAD_ENTRY(0x79738030, CInventoryTextPaneGOC, SLdrInventoryTextPane),
    LOAD_ENTRY(0x59cfbbd7, CContextInteractionGOC, SLdrContextInteraction),
    LOAD_ENTRY(0x69091b92, CDetectionPlaneGOC, SLdrDetectionPlane),
    LOAD_ENTRY(0xb0c9b2f9, CCameraFilterGOC, SLdrCameraFilter),
    LOAD_ENTRY(0xad2098fa, CAnimatedMeterGOC, SLdrAnimatedMeter),
    LOAD_ENTRY(0x451740eb, CModConGOC, SLdrModCon),
    LOAD_ENTRY(0xecd265d2, CGlobalStateMonitorGOC, SLdrGlobalStateMonitor),
    LOAD_ENTRY(0x91c301a5, CRelayMemoryGOC, SLdrRelayMemory),
    LOAD_ENTRY(0xf05bc9c3, CEnvironmentVarModifierGOC, SLdrEnvironmentVarModifier),
    LOAD_ENTRY(0x2ba4912d, CTerrainGOC, SLdrTerrain),
    LOAD_ENTRY(0x998ffc9, CControllerAnalogShapeActionGOC, SLdrControllerAnalogShapeAction),
    LOAD_ENTRY(0xb35b0375, CUICameraGOC, SLdrUICamera),
    LOAD_ENTRY(0x244019eb, CDrivableGOC, SLdrDrivable),
    LOAD_ENTRY(0xf6a30345, COcclusionGOC, SLdrOcclusion),
    LOAD_ENTRY(0xd8726471, CAnimatedSpriteGOC, SLdrAnimatedSprite),
    LOAD_ENTRY(0xf06bbe92, CPlayerEventListenerGOC, SLdrPlayerEventListener),
    LOAD_ENTRY(0x4c183ebb, CEnvironmentVarQueryGOC, SLdrEnvironmentVarQuery),
    LOAD_ENTRY(0xc6f6f28c, CControllerAnalogMovementGOC, SLdrControllerAnalogMovement),
    LOAD_ENTRY(0x91f73d69, CTriggerInhabitantGOC, SLdrTriggerInhabitant),
    LOAD_ENTRY(0x9e806c4, CCameraTargetCreatureGOC, SLdrCameraTargetCreature),
    LOAD_ENTRY(0x13daaac, CUIButtonGOC, SLdrUIButton),
    LOAD_ENTRY(0xb7332353, CControllerAnalogInputDriverGOC, SLdrControllerAnalogInputDriver),
    LOAD_ENTRY(0x87efbcf0, CGradientAmbientGOC, SLdrGradientAmbient),
    LOAD_ENTRY(0x59372fe6, CCameraSystemHintGOC, SLdrCameraSystemHint),
    LOAD_ENTRY(0xa3b90913, CCollisionProbeGOC, SLdrCollisionProbe),
    LOAD_ENTRY(0xa02cf18f, CHUDSuppressorGOC, SLdrHUDSuppressor),
    LOAD_ENTRY(0xc80ddc, CUIProxyGOC, SLdrUIProxy),
    LOAD_ENTRY(0x70292d3d, CGameFlowRelayGOC, SLdrGameFlowRelay),
    LOAD_ENTRY(0x91666769, CSettingsMenuManagerGOC, SLdrSettingsMenuManager),
    LOAD_ENTRY(0xdec78ecb, CAnalogDriverGOC, SLdrAnalogDriver),
    LOAD_ENTRY(0xc26abe1a, CEnvironmentVarSenderGOC, SLdrEnvironmentVarSender),
    LOAD_ENTRY(0x2f0c8179, CEnvironmentVarListenerGOC, SLdrEnvironmentVarListener),
    LOAD_ENTRY(0x29b7e32a, CControlCommandDisablerGOC, SLdrControlCommandDisabler),
    LOAD_ENTRY(0xf0d1bcc7, CControlCommandSpooferGOC, SLdrControlCommandSpoofer),
    LOAD_ENTRY(0x9e20d0af, CAiTargetGOC, SLdrAiTarget),
    LOAD_ENTRY(0x2376de64, CUIRelayGOC, SLdrUIRelay),
    LOAD_ENTRY(0x780e031e, CTriggerProgressionVolumeGOC, SLdrTriggerProgressionVolume),
    LOAD_ENTRY(0xb692d28b, CProjectileGOC, SLdrProjectile),
    LOAD_ENTRY(0x8f472283, CFrontEndManagerGOC, SLdrFrontEndManager),
    LOAD_ENTRY(0x455285e2, CRelayFrameDelayGOC, SLdrRelayFrameDelay),
    LOAD_ENTRY(0x46b12081, CGameFlowHubGOC, SLdrGameFlowHub),
    LOAD_ENTRY(0x676a5ac4, CNavigationAreaLinkGOC, SLdrNavigationAreaLink),
    LOAD_ENTRY(0x736dd919, CDamageResponderVulnerabilityGOC, SLdrDamageResponderVulnerability),
    LOAD_ENTRY(0x10be69f9, CGameFlowProxyGOC, SLdrGameFlowProxy),
    LOAD_ENTRY(0xed02de02, CObjectSelectorGOC, SLdrObjectSelector),
    LOAD_ENTRY(0x55960d16, CAIGeneratorSelectorGOC, SLdrAIGeneratorSelector),
    LOAD_ENTRY_CONSTRUCT(0xac073df4, CAIGeneratorGOC, LoadAIGeneratorGOC, SLdrAIGenerator),
    LOAD_ENTRY(0x78add45f, CLabelGOC, SLdrLabel),
    LOAD_ENTRY(0xf20f2698, CRelayAttackTypePayloadGOC, SLdrRelayAttackTypePayload),
    LOAD_ENTRY(0xafd50f72, CFactionGOC, SLdrFaction),
    LOAD_ENTRY(0x3fcf5a88, CParticleVolumeGOC, SLdrParticleVolume),
    LOAD_ENTRY(0xb793d90a, CPeriodicAdditiveAnimationDriverGOC, SLdrPeriodicAdditiveAnimationDriver),
    LOAD_ENTRY(0xd34ab306, CAnimVisibilityStateGroupManagerGOC, SLdrAnimVisibilityStateGroupManager),
    LOAD_ENTRY(0xcba2fc47, CPlayerDeathFallGOC, SLdrPlayerDeathFall),
    LOAD_ENTRY(0x8b306e38, CSaveSlotGOC, SLdrSaveSlot),
    LOAD_ENTRY(0x8666855a, CCameraAdditiveFOVGOC, SLdrCameraAdditiveFOV),
    LOAD_ENTRY(0xfd46f49e, CTriggerDeathFallGOC, SLdrTriggerDeathFall),
    LOAD_ENTRY(0x5959db91, CRelayOriginatorFilterGOC, SLdrRelayOriginatorFilter),
    LOAD_ENTRY(0xe1c825c9, CObjectTeleportGOC, SLdrObjectTeleport),
    LOAD_ENTRY(0x238467f5, CPlayerTeleportGOC, SLdrPlayerTeleport),
    LOAD_ENTRY(0x514043dd, CCameraPredictivePitchHintGOC, SLdrCameraPredictivePitchHint),
    LOAD_ENTRY(0xc338fd04, CPlayerInventoryEffectsGOC, SLdrPlayerInventoryEffects),
    LOAD_ENTRY(0x322f85e1, CCameraPredictiveYawHintGOC, SLdrCameraPredictiveYawHint),
    LOAD_ENTRY(0x67598be, CToneDataGOC, SLdrToneData),
    LOAD_ENTRY(0x7edf6b2, CUIMenuGOC, SLdrUIMenu),
    LOAD_ENTRY(0x3cfffc01, CUIWidgetGOC, SLdrUIWidget),
    LOAD_ENTRY(0x3dfd89f7, CRhythmMatcherGOC, SLdrRhythmMatcher),
    LOAD_ENTRY(0x8f4a3a35, CToneSelectorSequenceGOC, SLdrToneSelectorSequence),
    LOAD_ENTRY(0xd0e99272, CToneSelectorScriptDrivenGOC, SLdrToneSelectorScriptDriven),
    LOAD_ENTRY(0xd298fc35, CCinematicActorGOC, SLdrCinematicActor),
    LOAD_ENTRY(0x7a6ed813, CSlideShowGOC, SLdrSlideShow),
    LOAD_ENTRY(0x854924d1, CBoostPadGOC, SLdrBoostPad),
    LOAD_ENTRY(0x7a38cc26, CSetInventoryGOC, SLdrSetInventory),
    LOAD_ENTRY(0x4adc88b7, CToneSelectorHintGOC, SLdrToneSelectorHint),
    LOAD_ENTRY(0xb3b55602, CPathGeneratorGOC, SLdrPathGenerator),
    LOAD_ENTRY(0x5445f685, CUIListViewGOC, SLdrUIListView),
    LOAD_ENTRY(0x84bb17fa, CMIDINoteAdaptorGOC, SLdrMIDINoteAdaptor),
    LOAD_ENTRY(0x3536e079, CNavigationMeshDynamicObstructionGOC, SLdrNavigationMeshDynamicObstruction),
    LOAD_ENTRY(0xc16b7565, CCameraPointOfInterestGOC, SLdrCameraPointOfInterest),
    LOAD_ENTRY(0x41ad2545, CAITeleportProxyGOC, SLdrAITeleportProxy),
    LOAD_ENTRY(0xc9eebc83, CCinematicGOC, SLdrCinematic),
    LOAD_ENTRY(0xd09fbbe7, CAABoxMagnetGOC, SLdrAABoxMagnet),
    LOAD_ENTRY(0xf9f62fd4, CFlowPathGOC, SLdrFlowPath),
    LOAD_ENTRY(0x18e10190, CMIDISequenceGOC, SLdrMIDISequence),
    LOAD_ENTRY(0x76aac155, CMIDIRetronomeGOC, SLdrMIDIRetronome),
    LOAD_ENTRY(0x49d039cd, CToneSelectorMIDIGOC, SLdrToneSelectorMIDI),
    LOAD_ENTRY(0xa10baa67, CDockGOC, SLdrDock),
    LOAD_ENTRY(0xf190a097, CNavigationMeshDockGOC, SLdrNavigationMeshDock),
    LOAD_ENTRY(0x6221a411, CGibManagerGOC, SLdrGibManager),
    LOAD_ENTRY(0xd3e0d14, CScreenShotGOC, SLdrScreenShot),
    LOAD_ENTRY(0x2249de78, CMIDIMatcherGOC, SLdrMIDIMatcher),
    LOAD_ENTRY(0xae579212, CControllerMotionDriverGOC, SLdrControllerMotionDriver),
    LOAD_ENTRY(0xd2bcb71a, CSetAnimVisibilityStateGOC, SLdrSetAnimVisibilityState),
    LOAD_ENTRY(0x21a978d3, CRenderClipPlaneGOC, SLdrRenderClipPlane),
    LOAD_ENTRY(0x1955e30c, CIncandescenceModulatorGOC, SLdrIncandescenceModulator),
    LOAD_ENTRY(0x5f0fa37c, CUISliderGOC, SLdrUISlider),
    LOAD_ENTRY(0xcf9e2373, CSampleBankHintGOC, SLdrSampleBankHint),
    LOAD_ENTRY(0xfc397b56, CAudioSamplerProxyGOC, SLdrAudioSamplerProxy),
    LOAD_ENTRY(0x57ab06b5, CSubtitleSequenceGOC, SLdrSubtitleSequence),
    LOAD_ENTRY(0x921362, CPhaseToEventsGOC, SLdrPhaseToEvents),
    LOAD_ENTRY(0xc6c04116, CSplineMotionPhaseResponderGOC, SLdrSplineMotionPhaseResponder),
    LOAD_ENTRY(0x35fa03a6, CActorKeyframePhaseResponderGOC, SLdrActorKeyframePhaseResponder),
    LOAD_ENTRY(0xf3bc4ee8, CSimpleSoundPhaseResponderGOC, SLdrSimpleSoundPhaseResponder),
    LOAD_ENTRY(0x4ca2e586, CMIDINoteEmitterGOC, SLdrMIDINoteEmitter),
    LOAD_ENTRY(0x5dd288e, CBooleanGOC, SLdrBoolean),
    LOAD_ENTRY(0x9340932c, CLogicGateGOC, SLdrLogicGate),
    LOAD_ENTRY(0xd7b10efd, CRenderDecalGOC, SLdrRenderDecal),
    LOAD_ENTRY(0xdf279c9b, CPatternMatcherGOC, SLdrPatternMatcher),
    LOAD_ENTRY(0x9d97d9c1, CMIDIControllerMessageEmitterGOC, SLdrMIDIControllerMessageEmitter),
    LOAD_ENTRY(0xc03cd39d, CSoundVolumeModifierGOC, SLdrSoundVolumeModifier),
    LOAD_ENTRY(0xf75add4d, CReactivatorGOC, SLdrReactivator),
    LOAD_ENTRY(0x8be6648a, CSampleBankDataGOC, SLdrSampleBankData),
    LOAD_ENTRY(0xe795d2b1, CActionControlPointGOC, SLdrActionControlPoint),
    LOAD_ENTRY(0xa86001c4, CMusicStateTransitionDataGOC, SLdrMusicStateTransitionData),
    LOAD_ENTRY(0x74bd547a, CFootprintGOC, SLdrFootprint),
    LOAD_ENTRY(0x61ef47c6, CSamplerVoiceBankDataGOC, SLdrSamplerVoiceBankData),
    LOAD_ENTRY(0x916f072f, CPlayerSpawnTeleporterGOC, SLdrPlayerSpawnTeleporter),
    LOAD_ENTRY(0x17982019, CAudioSampleBankGOC, SLdrAudioSampleBank),
    LOAD_ENTRY(0xdc777c06, CAudioSamplerGOC, SLdrAudioSampler),
    LOAD_ENTRY(0xea6d58e8, CHardwareProxyGOC, SLdrHardwareProxy),
    LOAD_ENTRY(0xb2da6936, CRoomPreloaderGOC, SLdrRoomPreloader),
    LOAD_ENTRY(0xef9abe4, CBroadcastSpatialListenerGOC, SLdrBroadcastSpatialListener),
    LOAD_ENTRY(0x9aafcb03, CBroadcastSpatialGOC, SLdrBroadcastSpatial),
    LOAD_ENTRY(0xd515e89d, CAudioBusDriverGOC, SLdrAudioBusDriver),
    LOAD_ENTRY(0x2c9918ae, CAudioBusDriverInteractorGOC, SLdrAudioBusDriverInteractor),
    LOAD_ENTRY(0x1a4bc6bd, CCombatStateProxyGOC, SLdrCombatStateProxy),
    LOAD_ENTRY(0xe6a64862, CMIDITransmitterGOC, SLdrMIDITransmitter),
    LOAD_ENTRY(0x4f10becb, CMIDIReceiverGOC, SLdrMIDIReceiver),
    LOAD_ENTRY(0xf12e9c71, CMIDIResponderSamplerGOC, SLdrMIDIResponderSampler),
    LOAD_ENTRY(0x3325a532, CRuleSetManagerGOC, SLdrRuleSetManager),
    LOAD_ENTRY(0xd9c9a3f5, CMIDIResponderArpeggiatorGOC, SLdrMIDIResponderArpeggiator),
    LOAD_ENTRY(0xba249e78, CMIDIResponderChordMakerGOC, SLdrMIDIResponderChordMaker),
    LOAD_ENTRY(0xd645278a, CTemplateManagerGOC, SLdrTemplateManager),
    LOAD_ENTRY(0x11f81321, CMIDIResponderPatternMatcherGOC, SLdrMIDIResponderPatternMatcher),
    LOAD_ENTRY(0xd813a35a, CAddActorEntityFlagGOC, SLdrAddActorEntityFlag),
    LOAD_ENTRY(0x12931ce3, CColorSamplerGOC, SLdrColorSampler),
    LOAD_ENTRY(0x57dc20f, CPickupManagerGOC, SLdrPickupManager),
    LOAD_ENTRY(0xd3fd952c, CSoundPitchModifierGOC, SLdrSoundPitchModifier),
    LOAD_ENTRY(0x75560ce3, CActorVertexAnimationPlayListGOC, SLdrActorVertexAnimationPlayList),
    LOAD_ENTRY(0x412e0d82, CActorVertexAnimationPhaseResponderGOC, SLdrActorVertexAnimationPhaseResponder),
    LOAD_ENTRY(0x5cb0de9c, CBGMHintGOC, SLdrBGMHint),
    LOAD_ENTRY(0x37e758da, CLightShaftsGOC, SLdrLightShafts),
    LOAD_ENTRY(0x8ce59f27, CChoreographerGOC, SLdrChoreographer),
    LOAD_ENTRY(0xd7c7e6f9, CRelayChoreographyGOC, SLdrRelayChoreography),
    LOAD_ENTRY(0xd54b0dcc, CAudioSamplerPhaseResponderGOC, SLdrAudioSamplerPhaseResponder),
    LOAD_ENTRY(0x8ce6e4f6, CPhaseLooperGOC, SLdrPhaseLooper),
    LOAD_ENTRY(0x945e0902, CCameraLetterBoxGOC, SLdrCameraLetterBox),
    LOAD_ENTRY(0x27807e39, CReflectionProbeGOC, SLdrReflectionProbe),
    LOAD_ENTRY(0xd008829f, CHeatDistortionHintGOC, SLdrHeatDistortionHint),
    LOAD_ENTRY(0x5e3f39ee, CCameraProxyGOC, SLdrCameraProxy),
    LOAD_ENTRY(0xf75ea7ef, CLavaFlowSurfaceGOC, SLdrLavaFlowSurface),
    LOAD_ENTRY(0x92561a4a, CFogShapeGOC, SLdrFogShape),
    LOAD_ENTRY(0xae371a20, CDockDoorGOC, SLdrDockDoor),
    LOAD_ENTRY(0xcc8f9ff2, CGenericSplineControlGOC, SLdrGenericSplineControl),
    LOAD_ENTRY(0x682591, CControlSplineMappingsDefinitionGOC, SLdrControlSplineMappingsDefinition),
    LOAD_ENTRY(0x157533dd, CScannableGOC, SLdrScannable),
    LOAD_ENTRY(0xc04d4753, CPhaseRelayGOC, SLdrPhaseRelay),
    LOAD_ENTRY(0x5112a065, CSkyboxGOC, SLdrSkybox),
    LOAD_ENTRY(0x637e29a, CControlSchemesDefinitionGOC, SLdrControlSchemesDefinition),
    LOAD_ENTRY(0x60e107e0, CControlSchemeAccessorGOC, SLdrControlSchemeAccessor),
    LOAD_ENTRY(0xece8e32e, CAudioObstructionGOC, SLdrAudioObstruction),
    LOAD_ENTRY(0xa482e214, CBroadcastGlobalGOC, SLdrBroadcastGlobal),
    LOAD_ENTRY(0x3e9f6170, CBroadcastGlobalListenerGOC, SLdrBroadcastGlobalListener),
    LOAD_ENTRY(0x986ad9ea, CCreatureBaseGOC, SLdrCreatureBase),
    LOAD_ENTRY(0x720a3ac5, CPickupDropperGOC, SLdrPickupDropper),
    LOAD_ENTRY(0xbca078f7, CAnimationControllerGOC, SLdrAnimationController),
    LOAD_ENTRY(0x8f6c4769, CFSMControllerGOC, SLdrFSMController),
    LOAD_ENTRY(0x4368e960, CCollisionLogicGOC, SLdrCollisionLogic),
    LOAD_ENTRY(0xa3b4fd2, CPhysicsDriverGOC, SLdrPhysicsDriver),
    LOAD_ENTRY(0xa60a6693, CCreatureMovementGOC, SLdrCreatureMovement),
    LOAD_ENTRY(0x81519976, CCreatureHealthGOC, SLdrCreatureHealth),
    LOAD_ENTRY(0xcb54e84d, CRegisterEntityGOC, SLdrRegisterEntity),
    LOAD_ENTRY(0x6654ca01, CProxyRegisteredEntityGOC, SLdrProxyRegisteredEntity),
    LOAD_ENTRY(0x6548cfcc, CCharacterPrimitivesGOC, SLdrCharacterPrimitives),
    LOAD_ENTRY(0x2c9d30b, CSteeringGOC, SLdrSteering),
    LOAD_ENTRY(0x564dee0f, CWorldTransitionGOC, SLdrWorldTransition),
    LOAD_ENTRY(0x4a8d8e14, CCreatureRulesGOC, SLdrCreatureRules),
    LOAD_ENTRY(0x2095a979, CCreatureTargetingGOC, SLdrCreatureTargeting),
    LOAD_ENTRY(0x2d0f036c, CTerrainAlignmentGOC, SLdrTerrainAlignment),
    LOAD_ENTRY(0xe9b9f6ee, CCreatureLeashBehaviorGOC, SLdrCreatureLeashBehavior),
    LOAD_ENTRY(0x97422c3f, CCreatureChangePostureBehaviorGOC, SLdrCreatureChangePostureBehavior),
    LOAD_ENTRY(0x8bb84eb1, CCreatureTurnBehaviorGOC, SLdrCreatureTurnBehavior),
    LOAD_ENTRY(0x228a335d, CCreatureNavigateBehaviorGOC, SLdrCreatureNavigateBehavior),
    LOAD_ENTRY(0xfc76d74c, CCreaturePatrolBehaviorGOC, SLdrCreaturePatrolBehavior),
    LOAD_ENTRY(0x949e5bbe, CCreatureDeployActionBehaviorGOC, SLdrCreatureDeployActionBehavior),
    LOAD_ENTRY(0x24eb1a32, CCreatureWanderBehaviorGOC, SLdrCreatureWanderBehavior),
    LOAD_ENTRY(0xc1c02476, CCreatureSpawnBehaviorGOC, SLdrCreatureSpawnBehavior),
    LOAD_ENTRY(0x834cf41d, CCreatureRangedCombatBehaviorGOC, SLdrCreatureRangedCombatBehavior),
    LOAD_ENTRY(0x45924f80, CCreatureMeleeCombatBehaviorGOC, SLdrCreatureMeleeCombatBehavior),
    LOAD_ENTRY(0xcdb24fad, CCreatureHitReactionBehaviorGOC, SLdrCreatureHitReactionBehavior),
    LOAD_ENTRY(0x2e8a5117, CCreatureHecklerBehaviorGOC, SLdrCreatureHecklerBehavior),
    LOAD_ENTRY(0x52bfd9ad, CCreatureDespawnBehaviorGOC, SLdrCreatureDespawnBehavior),
    LOAD_ENTRY(0x1b1ebdd, CCreatureFallBehaviorGOC, SLdrCreatureFallBehavior),
    LOAD_ENTRY(0xa3fe9467, CCreatureActionBroadcasterGOC, SLdrCreatureActionBroadcaster),
    LOAD_ENTRY(0xf3133cdf, CCreatureAttackPathBehaviorGOC, SLdrCreatureAttackPathBehavior),
    LOAD_ENTRY(0xabe969d, CCreatureScriptedAnimationBehaviorGOC, SLdrCreatureScriptedAnimationBehavior),
    LOAD_ENTRY(0x6b3cdb28, CCreatureAmbushBehaviorGOC, SLdrCreatureAmbushBehavior),
    LOAD_ENTRY(0xc062fd1a, CCreatureEvadeBehaviorGOC, SLdrCreatureEvadeBehavior),
    LOAD_ENTRY(0x2bc6608a, CCameraTargetProxyGOC, SLdrCameraTargetProxy),
    LOAD_ENTRY(0x1b9cd84f, CVolumetricFogGOC, SLdrVolumetricFog),
    LOAD_ENTRY(0x874aa246, CCreatureFlinchGOC, SLdrCreatureFlinch),
    LOAD_ENTRY(0xaffe9cf9, CVolumetricFogRegionGOC, SLdrVolumetricFogRegion),
    LOAD_ENTRY(0x7db10f4c, CResetObjectGOC, SLdrResetObject),
    LOAD_ENTRY(0x7d3512d7, CScoringGOC, SLdrScoring),
    LOAD_ENTRY(0x3254e042, CScorableTargetGOC, SLdrScorableTarget),
    LOAD_ENTRY(0x40f9629d, CDynamicControlScriptedRealDefinitionGOC, SLdrDynamicControlScriptedRealDefinition),
    LOAD_ENTRY(0x24d8fdd0, CInventoryInitializerGOC, SLdrInventoryInitializer),
    LOAD_ENTRY(0xb28e4996, CGameOptionsDefinitionGOC, SLdrGameOptionsDefinition),
    LOAD_ENTRY(0xa190eaa2, CGameOptionsAccessorGOC, SLdrGameOptionsAccessor),
    LOAD_ENTRY(0xa38743d1, CCreatureWaitAtPositionBehaviorGOC, SLdrCreatureWaitAtPositionBehavior),
    LOAD_ENTRY(0x81718106, CCreatureContextInteractionBehaviorGOC, SLdrCreatureContextInteractionBehavior),
    LOAD_ENTRY(0x931b692f, CCreatureContextInteractionGOC, SLdrCreatureContextInteraction),
    LOAD_ENTRY(0xde3024e9, CBoolToRealMapGOC, SLdrBoolToRealMap),
    LOAD_ENTRY(0x69504acb, CEnumToRealMapGOC, SLdrEnumToRealMap),
    LOAD_ENTRY(0x8c9b8856, CIntToRealMapGOC, SLdrIntToRealMap),
    LOAD_ENTRY(0xecffb88f, CRealToRealMapGOC, SLdrRealToRealMap),
    LOAD_ENTRY(0xc0366dc7, CCoverPointGOC, SLdrCoverPoint),
    LOAD_ENTRY(0x9e73eb5d, CCreatureCoverCombatBehaviorGOC, SLdrCreatureCoverCombatBehavior),
    LOAD_ENTRY(0x1f969d66, CCreatureArmorGOC, SLdrCreatureArmor),
    LOAD_ENTRY(0x2cdaf986, CRealNumberFunctionGOC, SLdrRealNumberFunction),
    LOAD_ENTRY(0xd855b36e, CRealNumberGOC, SLdrRealNumber),
    LOAD_ENTRY(0xbc121d69, CRealNumberComparisonGOC, SLdrRealNumberComparison),
    LOAD_ENTRY_CONSTRUCT(0x5a82703d, CDebugMenuItemsDefinitionGOC, LoadDebugMenuItemsDefinitionGOC,
                         SLdrDebugMenuItemsDefinition),
    LOAD_ENTRY(0x2ab5ef6f, CCreatureFleeBehaviorGOC, SLdrCreatureFleeBehavior),
    LOAD_ENTRY(0x3ec5d79a, CTimeDilationGOC, SLdrTimeDilation),
    LOAD_ENTRY(0x5904644c, CCreatureFireDamageGOC, SLdrCreatureFireDamage),
    LOAD_ENTRY(0xdb0310b9, CCreatureHeadTrackingGOC, SLdrCreatureHeadTracking),
    LOAD_ENTRY(0x9e219714, COriginatorProxyGOC, SLdrOriginatorProxy),
    LOAD_ENTRY(0xc55dc4e, CFleePointGOC, SLdrFleePoint),
    LOAD_ENTRY(0x528c1159, CEnumerationGOC, SLdrEnumeration),
    LOAD_ENTRY(0x87cf06df, CCreatureAimingGOC, SLdrCreatureAiming),
    LOAD_ENTRY(0xfda2465a, CProjectileIntersectionHintGOC, SLdrProjectileIntersectionHint),
    LOAD_ENTRY(0x86692789, CCreatureIceDamageGOC, SLdrCreatureIceDamage),
    LOAD_ENTRY(0x71a1c997, CAIPostOwnerGOC, SLdrAIPostOwner),
    LOAD_ENTRY(0xe262f4af, CWanderPointGOC, SLdrWanderPoint),
    LOAD_ENTRY(0xb1a9eced, CLineOfSightGOC, SLdrLineOfSight),
    LOAD_ENTRY(0xd73ebb11, CCreatureThunderDamageGOC, SLdrCreatureThunderDamage),
    LOAD_ENTRY(0xde991e1e, CCreatureProjectileLauncherGOC, SLdrCreatureProjectileLauncher),
    LOAD_ENTRY(0x6027b2ce, CChainLightningGOC, SLdrChainLightning),
    LOAD_ENTRY(0x16169aea, CCreatureSecondaryAnimationGOC, SLdrCreatureSecondaryAnimation),
    LOAD_ENTRY(0xd1bbf0e7, CCreatureSecondaryActionsGOC, SLdrCreatureSecondaryActions),
    LOAD_ENTRY(0x57312ed0, CAudioPluginEffectGOC, SLdrAudioPluginEffect),
    LOAD_ENTRY(0x97947f1e, CAnimationRateModifierGOC, SLdrAnimationRateModifier),
    LOAD_ENTRY(0x27568f71, CCollisionWithWorldGOC, SLdrCollisionWithWorld),
    LOAD_ENTRY(0x51422a18, CCreatureScriptedJumpBehaviorGOC, SLdrCreatureScriptedJumpBehavior),
    LOAD_ENTRY(0x331613d1, CScriptedJumpDataGOC, SLdrScriptedJumpData),
    LOAD_ENTRY(0xbc5eb9d5, CSniperPointGOC, SLdrSniperPoint),
    LOAD_ENTRY(0xd8a9f583, CCreatureSniperBehaviorGOC, SLdrCreatureSniperBehavior),
    LOAD_ENTRY(0xfa73d359, CGenericAimTargetGOC, SLdrGenericAimTarget),
    LOAD_ENTRY(0x65823457, CControlCommandMappingPhysicalGOC, SLdrControlCommandMappingPhysical),
    LOAD_ENTRY(0xecdce2e3, CControlCommandMappingNodeGOC, SLdrControlCommandMappingNode),
    LOAD_ENTRY(0x7cdfbc83, CControlCommandMappingsDefinitionGOC, SLdrControlCommandMappingsDefinition),
    LOAD_ENTRY(0x712755e8, CReverbFieldNodeGOC, SLdrReverbFieldNode),
    LOAD_ENTRY(0x6467b289, CInputMacroPlayerGOC, SLdrInputMacroPlayer),
    LOAD_ENTRY(0x83eb0628, CInputMacroRecorderGOC, SLdrInputMacroRecorder),
    LOAD_ENTRY(0x98aacf09, CControlCommandMappingOneGOC, SLdrControlCommandMappingOne),
    LOAD_ENTRY(0x48c1cef7, CControlCommandMappingZeroGOC, SLdrControlCommandMappingZero),
    LOAD_ENTRY(0xe33f78b, CControlCommandMappingScriptedRealGOC, SLdrControlCommandMappingScriptedReal),
    LOAD_ENTRY(0x66ad5099, CControlCommandMappingAddGOC, SLdrControlCommandMappingAdd),
    LOAD_ENTRY(0xdaee1aad, CControlCommandMappingDebugMenuBooleanGOC, SLdrControlCommandMappingDebugMenuBoolean),
    LOAD_ENTRY(0xcc5ae725, CControlCommandMappingDebugMenuIntGOC, SLdrControlCommandMappingDebugMenuInt),
    LOAD_ENTRY(0xab505eab, CControlCommandMappingDebugMenuRealEvaluatorGOC,
               SLdrControlCommandMappingDebugMenuRealEvaluator),
    LOAD_ENTRY(0x8b123910, CControlCommandMappingDebugMenuRealMultiplierGOC,
               SLdrControlCommandMappingDebugMenuRealMultiplier),
    LOAD_ENTRY(0xee0426d8, CControlCommandMappingMultiplyGOC, SLdrControlCommandMappingMultiply),
    LOAD_ENTRY(0xac392770, CControlCommandMappingAndGOC, SLdrControlCommandMappingAnd),
    LOAD_ENTRY(0xdb4ab61d, CControlCommandMappingNotGOC, SLdrControlCommandMappingNot),
    LOAD_ENTRY(0x81ec3bb6, CControlCommandMappingOrGOC, SLdrControlCommandMappingOr),
    LOAD_ENTRY(0x94147bd8, CControlCommandMappingSplineGOC, SLdrControlCommandMappingSpline),
    LOAD_ENTRY(0x571f8fd2, CControlCommandMappingNegateGOC, SLdrControlCommandMappingNegate),
    LOAD_ENTRY(0x7b8db9c7, CControlCommandMappingNegativeOneGOC, SLdrControlCommandMappingNegativeOne),
    LOAD_ENTRY(0xe7c5ba34, CHealthPhasesGOC, SLdrHealthPhases),
    LOAD_ENTRY(0x88e7782, CAiTargetManagerGOC, SLdrAiTargetManager),
    LOAD_ENTRY(0x12d9053f, CRumbleEffectsDefinitionGOC, SLdrRumbleEffectsDefinition),
    LOAD_ENTRY(0x1f0afab0, CRumbleSensoryDefinitionGOC, SLdrRumbleSensoryDefinition),
    LOAD_ENTRY(0x224f782c, CRumbleEmitterGOC, SLdrRumbleEmitter),
    LOAD_ENTRY(0x3bbbe401, CFactionManagerGOC, SLdrFactionManager),
    LOAD_ENTRY(0x7fcbc2ad, CCreatureTurnProceduralGOC, SLdrCreatureTurnProcedural),
    LOAD_ENTRY(0x3713fd4f, CRealNumberPhaseResponderGOC, SLdrRealNumberPhaseResponder),
    LOAD_ENTRY(0xa619d230, CCreatureActionPatternBehaviorGOC, SLdrCreatureActionPatternBehavior),
    LOAD_ENTRY(0x1a828893, CPathMovementGOC, SLdrPathMovement),
    LOAD_ENTRY(0xd36b0797, CCreatureProneBehaviorGOC, SLdrCreatureProneBehavior),
    LOAD_ENTRY(0x9c7df587, CPathMovementMagnetizationPointGOC, SLdrPathMovementMagnetizationPoint),
    LOAD_ENTRY(0x46033f8d, CDistanceCompareGOC, SLdrDistanceCompare),
    LOAD_ENTRY(0xefed81f1, CCreatureTargetableGOC, SLdrCreatureTargetable),
    LOAD_ENTRY(0x53744d89, CWindWakerGOC, SLdrWindWaker),
    LOAD_ENTRY(0xc3ccc605, CAnimationEventListenerGOC, SLdrAnimationEventListener),
    LOAD_ENTRY(0xd5dcb013, CCreaturePositioningGOC, SLdrCreaturePositioning),
    LOAD_ENTRY(0xa9584c89, CTriggerDamageGOC, SLdrTriggerDamage),
    LOAD_ENTRY(0x5ba03233, CCreaturePositioningManagerGOC, SLdrCreaturePositioningManager),
    LOAD_ENTRY(0x3da7da05, CAttackManagerGOC, SLdrAttackManager),
    LOAD_ENTRY(0x6acaa7da, CAttackManagerTestGOC, SLdrAttackManagerTest),
    LOAD_ENTRY(0x2ce325, CFSMHotSwapperGOC, SLdrFSMHotSwapper),
    LOAD_ENTRY(0x80b94fcd, CScriptedAnimationDataGOC, SLdrScriptedAnimationData),
    LOAD_ENTRY(0x3a080954, CHeightfieldSurfaceDescriptionGOC, SLdrHeightfieldSurfaceDescription),
    LOAD_ENTRY(0x44ed3d2, CAnchorPointGOC, SLdrAnchorPoint),
    LOAD_ENTRY(0xfc7d9a11, CCreatureScriptedActionBehaviorGOC, SLdrCreatureScriptedActionBehavior),
    LOAD_ENTRY(0xfb26fd7d, CCreatureSplineFollowBehaviorGOC, SLdrCreatureSplineFollowBehavior),
    LOAD_ENTRY(0xa7ee9c33, CLavaRenderVolumeGOC, SLdrLavaRenderVolume),
    LOAD_ENTRY(0xf33fd0c8, CCreatureGrabTargetGOC, SLdrCreatureGrabTarget),
    LOAD_ENTRY(0xd4ac7206, CBossMeterStateGOC, SLdrBossMeterState),
    LOAD_ENTRY(0xce2470cb, CPlayerSpawnPoint_InputMacroRelayGOC, SLdrPlayerSpawnPoint_InputMacroRelay),
    LOAD_ENTRY(0xeea718b9, CAudioEmitterGOC, SLdrAudioEmitter),
    LOAD_ENTRY(0x20c7601e, CNavigationMeshIncludeExcludeHintGOC, SLdrNavigationMeshIncludeExcludeHint),
    LOAD_ENTRY(0x1f8ca08e, CAnimationVariableRealGOC, SLdrAnimationVariableReal),
    LOAD_ENTRY(0x47e7ee64, CCounterPhaseResponderGOC, SLdrCounterPhaseResponder),
    LOAD_ENTRY(0x98694074, CAutoExposureHintGOC, SLdrAutoExposureHint),
    LOAD_ENTRY(0xcd85a847, CShockWaveGOC, SLdrShockWave),
    LOAD_ENTRY(0x6b091e44, CColorGradeGOC, SLdrColorGrade),
    LOAD_ENTRY(0x84fb5798, CVolumetricFogHintGOC, SLdrVolumetricFogHint),
    LOAD_ENTRY(0xafb53a8c, CPointOfInterestGOC, SLdrPointOfInterest),
    LOAD_ENTRY(0xa36cd908, CColorGradeHintGOC, SLdrColorGradeHint),
    LOAD_ENTRY(0xfd5075f3, CEffectVariableDriverGOC, SLdrEffectVariableDriver),
    LOAD_ENTRY(0xef5e0348, CTimerProgressionGOC, SLdrTimerProgression),
    LOAD_ENTRY(0x414d77ff, CProjectedShadowBlobGOC, SLdrProjectedShadowBlob),
    LOAD_ENTRY(0x444959ad, CCreatureCollisionAvoidanceGOC, SLdrCreatureCollisionAvoidance),
    LOAD_ENTRY(0x512a3ee4, CSoundFilterModifierGOC, SLdrSoundFilterModifier),
    LOAD_ENTRY(0x9f61cd7f, CDistanceCompareGroupGOC, SLdrDistanceCompareGroup),
    LOAD_ENTRY(0xb9fac2df, CPhaseCombinatorGOC, SLdrPhaseCombinator),
    LOAD_ENTRY(0x536567, CCollisionAvoidanceManagerGOC, SLdrCollisionAvoidanceManager),
    LOAD_ENTRY(0xf66b9100, CBloomEffectHintGOC, SLdrBloomEffectHint),
    LOAD_ENTRY(0xdae5d368, CAngleCompareGOC, SLdrAngleCompare),
    LOAD_ENTRY(0xc3049839, CAudioOcclusionVolumeGOC, SLdrAudioOcclusionVolume),
    LOAD_ENTRY(0x917fd37d, CAnimationUserEventRouterGOC, SLdrAnimationUserEventRouter),
    LOAD_ENTRY(0xe493532f, CAnimatedMeterPhaseResponderGOC, SLdrAnimatedMeterPhaseResponder),
    LOAD_ENTRY(0x190d20d7, CBacklightGOC, SLdrBacklight),
    LOAD_ENTRY(0xce69684b, CNavigationPathPointGOC, SLdrNavigationPathPoint),
    LOAD_ENTRY(0x37b90174, CNavigationPathPointOffMeshLinkGOC, SLdrNavigationPathPointOffMeshLink),
    LOAD_ENTRY(0x2b854b47, CChromaticAberrationGOC, SLdrChromaticAberration),
    LOAD_ENTRY(0x99dc9c6e, CSoundLevelMeterPhaseDriverGOC, SLdrSoundLevelMeterPhaseDriver),
    LOAD_ENTRY(0x8e881c85, CAudioPluginEffectCrossfadePhaseResponderGOC, SLdrAudioPluginEffectCrossfadePhaseResponder),
    LOAD_ENTRY(0x56cf02a6, CLightHintGOC, SLdrLightHint),
    LOAD_ENTRY(0x135c010e, CAudioObstructionOcclusionOverrideGOC, SLdrAudioObstructionOcclusionOverride),
    LOAD_ENTRY(0x62fc6e51, CBroadcastAudioEventGOC, SLdrBroadcastAudioEvent),
    LOAD_ENTRY(0x458501cf, CBroadcastAudioEventListenerGOC, SLdrBroadcastAudioEventListener),
    LOAD_ENTRY(0xea33d242, CGameVariableAccessGOC, SLdrGameVariableAccess),
    LOAD_ENTRY(0x6f5a20be, CPerformanceHintGOC, SLdrPerformanceHint),
    LOAD_ENTRY(0x62c5d8c7, CAudioBusPhaseResponderGOC, SLdrAudioBusPhaseResponder),
    LOAD_ENTRY(0x4812e080, CCounterAdapterGOC, SLdrCounterAdapter),
    LOAD_ENTRY(0xd81587e0, CTimerStopwatchGOC, SLdrTimerStopwatch),
    LOAD_ENTRY(0x7e394ff2, CHealthDisplayGOC, SLdrHealthDisplay),
    LOAD_ENTRY(0xad67f77f, CHealthDisplaySourceGOC, SLdrHealthDisplaySource),
    LOAD_ENTRY(0x4eebaad3, CSurfaceGeneratorGOC, SLdrSurfaceGenerator),
    LOAD_ENTRY(0xa41fc3a9, CBlackboardBooleanGOC, SLdrBlackboardBoolean),
    LOAD_ENTRY(0x13d0f71d, CBlackboardRealNumberGOC, SLdrBlackboardRealNumber),
    LOAD_ENTRY(0x25e4d42f, CBlackboardPhaseRelayGOC, SLdrBlackboardPhaseRelay),
    LOAD_ENTRY(0xc8a56ecc, CBlackboardBooleanWriterGOC, SLdrBlackboardBooleanWriter),
    LOAD_ENTRY(0xbfb2c3ae, CBlackboardPhaseRelayWriterGOC, SLdrBlackboardPhaseRelayWriter),
    LOAD_ENTRY(0x12a1d49f, CBlackboardRealNumberWriterGOC, SLdrBlackboardRealNumberWriter),
    LOAD_ENTRY(0x7c9b685c, CFSMMessageGOC, SLdrFSMMessage),
    LOAD_ENTRY(0xcf272bd6, CCreatureHurlBehaviorGOC, SLdrCreatureHurlBehavior),
    LOAD_ENTRY(0xc5bfd655, CAudioPluginEffectCrossfadeSendGOC, SLdrAudioPluginEffectCrossfadeSend),
    LOAD_ENTRY(0xa623afa1, CTimerSequencePhaseResponderGOC, SLdrTimerSequencePhaseResponder),
    LOAD_ENTRY(0xcbe2042d, CAmbientParticleEffectGOC, SLdrAmbientParticleEffect),
    LOAD_ENTRY(0x63dd6841, CRealValueRelayGOC, SLdrRealValueRelay),
    LOAD_ENTRY(0xd81ef16f, CRealNumberDriverGOC, SLdrRealNumberDriver),
    LOAD_ENTRY(0x392dcdf1, CBeamGOC, SLdrBeam),
    LOAD_ENTRY(0x1d4532db, CSnapToPathGOC, SLdrSnapToPath),
    LOAD_ENTRY(0xf78649c8, CScriptedMotionGOC, SLdrScriptedMotion),
    LOAD_ENTRY(0x75c4e493, CDamageRelayGOC, SLdrDamageRelay),
    LOAD_ENTRY(0x5b5fb670, CPOIRoomControllerGOC, SLdrPOIRoomController),
    LOAD_ENTRY(0x12c9e761, CScreenCoverageTriggerGOC, SLdrScreenCoverageTrigger),
    LOAD_ENTRY(0xdf95ac1a, CVolumetricFogRegionTransitionGOC, SLdrVolumetricFogRegionTransition),
    LOAD_ENTRY(0xf6559cea, CAudioOutputEffectsGOC, SLdrAudioOutputEffects),
    LOAD_ENTRY(0xeb5b364d, CAnimationPlaybackRateGOC, SLdrAnimationPlaybackRate),
    LOAD_ENTRY(0x76025bb8, CConditionGOC, SLdrCondition),
    LOAD_ENTRY(0x50b4f3d7, CScriptedMotionPhaseResponderGOC, SLdrScriptedMotionPhaseResponder),
    LOAD_ENTRY(0x7fae7590, CPlayerRoomTeleporterGOC, SLdrPlayerRoomTeleporter),
    LOAD_ENTRY(0x2a7e80cc, CCreaturePositionLogic_WaypointScriptingGOC, SLdrCreaturePositionLogic_WaypointScripting),
    LOAD_ENTRY(0xa60583cc, CCreditsGOC, SLdrCredits),
}, false, false};

namespace {

typedef rstl::reserved_vector< rstl::ncrc_ptr< SLoadEntryListInfo >, 3 > TExtendedLoadLists;
TExtendedLoadLists sExtendedLoadLists;

struct SEntryLess {
  inline bool operator()(const SLoadEntry& entry, uint type) const { return entry.mType < type; }
  inline bool operator()(uint type, const SLoadEntry& entry) const { return type < entry.mType; }
};

inline const SLoadEntry* FindLoadEntry(uint type) {
  if (!sLoadEntries.mSorted) {
    rstl::sort(sLoadEntries.mEntries, sLoadEntries.mEntries + 478);
    sLoadEntries.mSorted = true;
  }
  const SLoadEntry* const first = sLoadEntries.mEntries;
  const SLoadEntry* const last = sLoadEntries.mEntries + 478;
  const SLoadEntry* entry = rstl::binary_find(first, last, type, SEntryLess());
  if (entry != last) {
    return entry;
  }
  for (const rstl::ncrc_ptr< SLoadEntryListInfo >& list : sExtendedLoadLists) {
    const SLoadEntry* const extended = list->mEntries;
    const SLoadEntry* const extendedEnd = extended + list->mCount;
    entry = rstl::binary_find(extended, extendedEnd, type, SEntryLess());
    if (entry != extendedEnd) {
      return entry;
    }
  }
  return nullptr;
}

// A component that is about to be made. The names are guesses.
struct SToConstruct {
  SGOComponentInstanceData* mInstance;
  rstl::auto_ptr< const SGOComponentProperties > mProperties; // the cache's
  const SLoadEntry* mEntry;
  rstl::memory_description mSize; // of all up to this one

  inline SToConstruct(SGOComponentInstanceData* instance, const SGOComponentProperties* properties,
                      const SLoadEntry* entry, const rstl::memory_description& size)
  : mInstance(instance), mProperties(properties, false), mEntry(entry), mSize(size) {}
};
CHECK_SIZEOF(SToConstruct, 0x30);

const uint skEntity = 0x749749f1;

} // namespace

template void rstl::sort< SLoadEntry* >(SLoadEntry* first, SLoadEntry* last);

void NScriptLoader::RegisterExtendedLoadList(rstl::ncrc_ptr< SLoadEntryListInfo >& list) {
  for (const rstl::ncrc_ptr< SLoadEntryListInfo >& known : sExtendedLoadLists) {
    if (known.get() == list.get()) {
      return;
    }
  }
  rstl::sort(list->mEntries, list->mEntries + list->mCount);
  sExtendedLoadLists.push_back(list);
}

void NScriptLoader::UnregisterExtendedLoadList(rstl::ncrc_ptr< SLoadEntryListInfo >& list) {
  for (TExtendedLoadLists::iterator it = sExtendedLoadLists.begin(); it != sExtendedLoadLists.end(); ++it) {
    if (it->get() == list.get()) {
      sExtendedLoadLists.erase(it, it + 1);
      return;
    }
  }
}

bool NScriptLoader::HasComponentLoaderForScriptType(EGOComponentType type) {
  const SLoadEntry* const entry = FindLoadEntry(uint(type));
  return entry != nullptr && entry->mSize != nullptr && entry->mConstruct != nullptr;
}

SGOComponentProperties* NScriptLoader::LoadComponentScriptData(CInputStream& in, CScriptLoadContext& context) {
  const CChunkDescriptor chunk(in);
  const ulong start = in.GetReadPosition();
  const SLoadEntry* const entry = FindLoadEntry(in.ReadUint32());
  SGOComponentProperties* properties = nullptr;
  if (entry != nullptr && entry->mConstructProperties != nullptr) {
    properties = entry->mConstructProperties(context.GetArena());
    properties->Load(in, context);
  }
  const ulong rest = start + chunk.GetSize() - in.GetReadPosition();
  if (rest != 0) {
    in.SkipAhead(rest);
  }
  return properties;
}

rstl::memory_description NScriptLoader::ComputeSizeForComponentProperties(rstl::memory_description size,
                                                                          CInputStream& in, ulong count) {
  for (ulong i = 0; i != count; ++i) {
    const CChunkDescriptor chunk(in);
    const ulong start = in.GetReadPosition();
    const SLoadEntry* const entry = FindLoadEntry(in.ReadUint32());
    if (entry != nullptr && entry->mPropertiesSize != nullptr) {
      size = entry->mPropertiesSize(in, size);
    }
    const ulong rest = start + chunk.GetSize() - in.GetReadPosition();
    if (rest != 0) {
      in.SkipAhead(rest);
    }
  }
  return size;
}

void NScriptLoader::ConstructComponentFromStream(const CScriptDataCache& cache, const CObjectId& area,
                                                 CScriptLayer::TIdManager& ids, CInputStream& in, ulong count,
                                                 ECloneInstanceData clone, SGOComponentInfo::EActiveOnConstruction active,
                                                 CScriptLayer::TObjects& out) {
  rstl::vector< SToConstruct > components;
  components.reserve(count);
  rstl::memory_description size;
  for (ulong i = 0; i != count; ++i) {
    const uint type = in.ReadUint32();
    const uint propertiesIndex = in.ReadUint32();
    const uint instanceIndex = in.ReadUint32();
    SGOComponentInstanceData* const instance =
        const_cast< SGOComponentInstanceData* >(cache.InstanceDataByIndex(instanceIndex));
    if (instance == nullptr) {
      continue;
    }
    const SGOComponentProperties* const properties =
        cache.GetComponentPropertiesByIndex(instance->mEditorId, propertiesIndex);
    if (properties == nullptr) {
      continue;
    }
    const SLoadEntry* const entry = FindLoadEntry(type);
    if (entry == nullptr) {
      continue;
    }
    // Whom they lead to is found again for the new objects.
    for (SConnection& connection : instance->mConnections) {
      connection.mTarget.mUniqueId = kInvalidUniqueId;
    }
    for (SScriptLink& link : instance->mLinks) {
      link.mTarget.mUniqueId = kInvalidUniqueId;
    }
    if (clone == kCID_Yes) {
      size = SGOComponentInstanceData::ComputeSizeForClone(size, *instance);
    }
    const rstl::memory_description total = entry->mSize(size, *instance, *properties);
    if (total.mSize != size.mSize) {
      components.push_back(SToConstruct(instance, properties, entry, total));
    }
    size = total;
  }

  rstl::ncrc_ptr< rstl::owned_memory_arena_allocator > arena;
  if (size.mSize != 0) {
    arena = rstl::make_ncrc_ptr< rstl::owned_memory_arena_allocator >(rstl::owned_memory_arena_allocator(size));
  }
  out.reserve(out.size() + components.size());
  for (const SToConstruct& component : components) {
    const TUniqueId id = ids.AllocateValueVersionId();
    CMemoryInStream rest(component.mInstance->mRest.get(), component.mInstance->mRestSize);
    rstl::auto_ptr< SGOComponentInstanceData > instance =
        clone == kCID_No ? rstl::auto_ptr< SGOComponentInstanceData >(component.mInstance, false)
                         : component.mInstance->Clone(arena);
    SGOComponentInfo info(arena, &cache.GetStrings(), id, area,
                          component.mEntry->mType == skEntity ? active : SGOComponentInfo::kAOC_Yes,
                          rstl::move(instance), component.mProperties);
    CGameObjectComponent* const object = component.mEntry->mConstruct(rest, info);
    if (object == nullptr) {
      ids.DeallocateValueVersionId(id);
    } else {
      out.push_back(object);
    }
  }
}
