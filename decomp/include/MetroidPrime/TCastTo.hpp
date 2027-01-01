#pragma once

#include "types.h"

class CEntityMP1;
class CGameObjectComponent;

// The type ids TypesMatch takes, one per class. A class answers to its own and to those of the
// classes it derives from. Entities and components share the numbers after the first four.
#define TCAST_ENTITY_TYPES(X) \
  X(CEntityMP1, 0) \
  X(CActorMP1, 2) \
  X(CGameCameraMP1, 3) \
  X(CPhysicsActorMP1, 4) \
  X(CWeaponMP1, 5) \
  X(CAiMP1, 6) \
  X(CEffectMP1, 7) \
  X(CPatternedMP1, 8) \
  X(CGameProjectileMP1, 9) \
  X(CAnimatedCameraMP1, 10) \
  X(CBallCameraMP1, 11) \
  X(CBombMP1, 12) \
  X(CCinematicCameraMP1, 13) \
  X(CCollisionActorMP1, 14) \
  X(CDestroyableRockMP1, 15) \
  X(CEnergyProjectileMP1, 16) \
  X(CExplosionMP1, 17) \
  X(CFirstPersonCameraMP1, 18) \
  X(CFishCloudMP1, 19) \
  X(CHUDBillboardEffectMP1, 20) \
  X(CMetroidPrimeRelayMP1, 21) \
  X(CPathCameraMP1, 22) \
  X(CPlayerMP1, 23) \
  X(CRepulsorMP1, 24) \
  X(CScriptActorMP1, 25) \
  X(CScriptActorKeyframeMP1, 26) \
  X(CScriptAiJumpPointMP1, 27) \
  X(CScriptAmbientAIMP1, 28) \
  X(CScriptCameraHintMP1, 29) \
  X(CScriptCameraPitchVolumeMP1, 30) \
  X(CScriptCameraWaypointMP1, 31) \
  X(CScriptColorModulateMP1, 32) \
  X(CScriptCounterMP1, 33) \
  X(CScriptCoverPointMP1, 34) \
  X(CScriptDebugCameraWaypointMP1, 35) \
  X(CScriptDistanceFogMP1, 36) \
  X(CScriptDockMP1, 37) \
  X(CScriptDoorMP1, 38) \
  X(CScriptEffectMP1, 39) \
  X(CScriptGrapplePointMP1, 40) \
  X(CScriptGunTurretMP1, 41) \
  X(CScriptMazeNodeMP1, 42) \
  X(CScriptPickupMP1, 43) \
  X(CScriptPlatformMP1, 44) \
  X(CControlledPlatformMP1, 45) \
  X(CScriptPlayerActorMP1, 46) \
  X(CScriptPlayerHintMP1, 47) \
  X(CScriptPointOfInterestMP1, 48) \
  X(CScriptRoomAcousticsMP1, 49) \
  X(CScriptSoundMP1, 50) \
  X(CScriptSpawnPointMP1, 51) \
  X(CScriptSpecialFunctionMP1, 52) \
  X(CScriptSpiderBallAttractionSurfaceMP1, 53) \
  X(CScriptSpiderBallWaypointMP1, 54) \
  X(CScriptStreamedMusicMP1, 55) \
  X(CScriptTargetingPointMP1, 56) \
  X(CScriptTeamAiMgrMP1, 57) \
  X(CScriptTimerMP1, 58) \
  X(CScriptTriggerMP1, 59) \
  X(CScriptVisorFlareMP1, 60) \
  X(CScriptWaterMP1, 61) \
  X(CScriptSteamMP1, 62) \
  X(CScriptVisorGooMP1, 63) \
  X(CScriptWaypointMP1, 64) \
  X(CSnakeWeedSwarmMP1, 65) \
  X(CSpindleCameraMP1, 66) \
  X(CTargetableProjectileMP1, 67) \
  X(CWallCrawlerSwarmMP1, 68) \
  X(CWallCrawlerMP1, 69) \
  X(CAtomicAlphaMP1, 70) \
  X(CAtomicBetaMP1, 71) \
  X(CBabygothMP1, 72) \
  X(CBeetleMP1, 73) \
  X(CBloodFlowerMP1, 74) \
  X(CBurrowerMP1, 75) \
  X(CChozoGhostMP1, 76) \
  X(CDroneMP1, 77) \
  X(CElitePirateMP1, 78) \
  X(CElitePirateGrenadeLauncherMP1, 79) \
  X(CEnergyBallMP1, 80) \
  X(CEyeBallMP1, 81) \
  X(CFireFleaMP1, 82) \
  X(CFlaahgraMP1, 83) \
  X(CFlaahgraTentacleMP1, 84) \
  X(CFlickerBatMP1, 85) \
  X(CFlyingPirateMP1, 86) \
  X(CIceSheegothMP1, 87) \
  X(CJellyZapMP1, 88) \
  X(CMagdoliteMP1, 89) \
  X(CMetareeMP1, 90) \
  X(CMetroidMP1, 91) \
  X(CMetroidBetaMP1, 92) \
  X(CMetroidPrimeMP1, 93) \
  X(CMetroidPrimeStage2MP1, 94) \
  X(CNewIntroBossMP1, 95) \
  X(CParasiteMP1, 96) \
  X(CPuddleSporeMP1, 97) \
  X(CPuddleToadGammaMP1, 98) \
  X(CPufferMP1, 99) \
  X(CRipperMP1, 100) \
  X(CRidleyMP1, 101) \
  X(CSeedlingMP1, 102) \
  X(CSpacePirateMP1, 103) \
  X(CSpankWeedMP1, 104) \
  X(CThardusMP1, 105) \
  X(CThardusRockProjectileMP1, 106) \
  X(CPoisonProjectileMP1, 107) \
  X(CBeamProjectileMP1, 108) \
  X(CPlasmaProjectileMP1, 109) \
  X(CTryclopsMP1, 110) \
  X(CWarWaspMP1, 111) \
  X(CScriptCameraShakerMP1, 112)

#define TCAST_COMPONENT_TYPES(X) \
  X(CGameObjectComponent, 0) \
  X(CEntityGOC, 1) \
  X(CGameCamera, 2) \
  X(CCinematicCamera, 3) \
  X(IMP1EntityBaseGOC, 113) \
  X(CActorMP1GOC, 114) \
  X(CExplosionMP1GOC, 115) \
  X(CNotSTD_DockMP1GOC, 116) \
  X(CPathCameraMP1GOC, 117) \
  X(CSpawnPointMP1GOC, 118)

#define TCAST_DECLARE(Class, id) class Class;
TCAST_ENTITY_TYPES(TCAST_DECLARE)
TCAST_COMPONENT_TYPES(TCAST_DECLARE)
#undef TCAST_DECLARE

enum ETypeIdMP1 {
#define TCAST_DECLARE(Class, id) kTI_##Class = id,
  TCAST_ENTITY_TYPES(TCAST_DECLARE)
  TCAST_COMPONENT_TYPES(TCAST_DECLARE)
#undef TCAST_DECLARE
};

// The object as a T if it is one, else null: the GameCube game's TCastToPtr<T>(ent), without its
// visitor. Only the classes above have one, each written out in TCastTo.cpp.
template < typename T >
T* TCastToPtr(CEntityMP1& entity);
template < typename T >
T* TCastToPtr(CEntityMP1* entity);
template < typename T >
T* TCastToPtr(CGameObjectComponent& component);
template < typename T >
T* TCastToPtr(CGameObjectComponent* component);

#define TCAST_DECLARE(Class, Base)                                                                 \
  template <>                                                                                      \
  Class* TCastToPtr< Class >(Base & object);                                                       \
  template <>                                                                                      \
  Class* TCastToPtr< Class >(Base * object);
#define TCAST_DECLARE_ENTITY(Class, id) TCAST_DECLARE(Class, CEntityMP1)
#define TCAST_DECLARE_COMPONENT(Class, id) TCAST_DECLARE(Class, CGameObjectComponent)
TCAST_ENTITY_TYPES(TCAST_DECLARE_ENTITY)
TCAST_COMPONENT_TYPES(TCAST_DECLARE_COMPONENT)
#undef TCAST_DECLARE_COMPONENT
#undef TCAST_DECLARE_ENTITY
#undef TCAST_DECLARE

// The game's const casts are inline; the name is the GameCube game's.
template < typename T >
inline const T* TCastToConstPtr(const CEntityMP1& entity) {
  return TCastToPtr< T >(const_cast< CEntityMP1& >(entity));
}
template < typename T >
inline const T* TCastToConstPtr(const CEntityMP1* entity) {
  return TCastToPtr< T >(const_cast< CEntityMP1* >(entity));
}
