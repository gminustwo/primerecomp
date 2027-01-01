#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "Reprimed.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollidableSphereMP1.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Collision/NCollisionBoolean.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "GuiSys/CGuiOccludedSpriteSceneNodeProxy.hpp"
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Input/CIIRFilter.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsSimulationObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "Kyoto/Physics/NPhysicsSimulationUtils.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEnvFxManagerMP1.hpp"
#include "MetroidPrime/CFluidPlaneMP1.hpp"
#include "MetroidPrime/CFluidPlaneManagerMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CMotionStateMP1.hpp"
#include "MetroidPrime/CPerformanceHintManager.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CSteeringBehaviorsMP1.hpp"
#include "MetroidPrime/CStringTableMPT.hpp"
#include "MetroidPrime/CTerrainSurfaceIterator.hpp"
#include "MetroidPrime/CVisorEffectManagerMP1.hpp"
#include "MetroidPrime/Cameras/CBallCameraMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Cameras/CCinematicCameraMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Factories/CScannableObjectInfoMP1.hpp"
#include "MetroidPrime/HUD/CHUDMemoParmsMP1.hpp"
#include "MetroidPrime/HUD/CSamusHudMP1.hpp"
#include "MetroidPrime/NBlendUtils.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NSharedPlayerControls.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CGameOptionsMP1.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CGrappleArmMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerCameraBobMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerStuckTrackerMP1.hpp"
#include "MetroidPrime/Player/CSystemStateMP1.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "MetroidPrime/SPerformanceHint.hpp"
#include "MetroidPrime/ScriptObjects/CHUDBillboardEffectMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptAreaAttributesMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptGrapplePointMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlatformMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlayerHintMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptSteamMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakBallMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerGunMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerResMP1.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"
#include "rstl/functional.hpp"
#include "rstl/pair.hpp"

extern const float gkFirstPersonDeathTime;
extern const float gkBallDeathTime;
const float gkFirstPersonDeathTime = 2.5f;
const float gkBallDeathTime = 6.f;
const float CPlayerMP1::skDefaultHudEnabledFactor = 1.f;

const float CPlayerMP1::skMaxInteractionTime = 2.f;
extern const bool gkAutoAim;
extern const bool gkAutoAimAtOrbitedObject;
const bool gkAutoAim = false;
const bool gkAutoAimAtOrbitedObject = false;
const float gkSpiderBallControllerActivationPercentage = 0.5f;

struct SVisorSelect { // guess
  CPlayerStateMP1::EItemType mItem;
  CPlayerStateMP1::EPlayerVisorMP1 mVisor;
  NControlCommands::ECommand mCommand;
};
static const SVisorSelect skVisorSelects[4] = {
    {CPlayerStateMP1::kIT_CombatVisor, CPlayerStateMP1::kPV_Combat, NControlCommands::kC_NoVisor},
    {CPlayerStateMP1::kIT_XRayVisor, CPlayerStateMP1::kPV_XRay, NControlCommands::kC_XrayVisor},
    {CPlayerStateMP1::kIT_ScanVisor, CPlayerStateMP1::kPV_Scan, NControlCommands::kC_EnviroVisor},
    {CPlayerStateMP1::kIT_ThermalVisor, CPlayerStateMP1::kPV_Thermal, NControlCommands::kC_ThermoVisor}};

// By material.
static const CObjectId* kLandSounds[33] = {
    &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_landgras_00_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_landdirt_00_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_landglass_00_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_landgras_00_oneshot, &NMP1AudioSounds::SFXsam_b_landice_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_landlava_00_oneshot, &NMP1AudioSounds::SFXsam_b_landcrus_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_landgras_00_oneshot, &NMP1AudioSounds::SFXsam_b_landmetl_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_landgrat_00_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_landmud_00_oneshot, &NMP1AudioSounds::SFXsam_b_landorg_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_landphaz_00_oneshot, &NMP1AudioSounds::SFXsam_b_landglass_00_oneshot,
    &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_landmetl_00_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_landsand_00_oneshot, &gkInvalidAssetId, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_landsnow_00_oneshot, &NMP1AudioSounds::SFXsam_b_landmetl_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_landston_00_oneshot, &NMP1AudioSounds::SFXsam_b_landwood_00_oneshot,
    &gkInvalidAssetId, &gkInvalidAssetId, &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_landwood_00_oneshot};
static const CObjectId* kHeavyLandSounds[33] = {
    &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_landgras_02_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_landdirt_02_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_landglass_01_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_landgras_02_oneshot, &NMP1AudioSounds::SFXsam_b_landice_02_oneshot,
    &NMP1AudioSounds::SFXsam_b_landlava_02_oneshot, &NMP1AudioSounds::SFXsam_b_landcrus_02_oneshot,
    &NMP1AudioSounds::SFXsam_b_landgras_02_oneshot, &NMP1AudioSounds::SFXsam_b_landmetl_02_oneshot,
    &NMP1AudioSounds::SFXsam_b_landgrat_02_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_landmud_02_oneshot, &NMP1AudioSounds::SFXsam_b_landorg_02_oneshot,
    &NMP1AudioSounds::SFXsam_b_landphaz_02_oneshot, &NMP1AudioSounds::SFXsam_b_landglass_01_oneshot,
    &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_landmetl_02_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_landsand_02_oneshot, &gkInvalidAssetId, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_landsnow_02_oneshot, &NMP1AudioSounds::SFXsam_b_landmetl_02_oneshot,
    &NMP1AudioSounds::SFXsam_b_landston_02_oneshot, &NMP1AudioSounds::SFXsam_b_landwood_02_oneshot,
    &gkInvalidAssetId, &gkInvalidAssetId, &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_landwood_02_oneshot};
static const CObjectId* kLeftFootstepSounds[33] = {
    &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_wlkgrass_00_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_wlkdirt_00_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_wlkglass_00_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_wlkgrass_00_oneshot, &NMP1AudioSounds::SFXsam_b_wlkice_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_wlklava_00_oneshot, &NMP1AudioSounds::SFXsam_b_wlkcrust_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_wlkgrass_00_oneshot, &NMP1AudioSounds::SFXsam_b_wlkmetal_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_wlkgrate_00_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_wlkmud_00_oneshot, &NMP1AudioSounds::SFXsam_b_wlkorg_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_wlkphaz_00_oneshot, &NMP1AudioSounds::SFXsam_b_wlkglass_00_oneshot,
    &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_wlkmetal_00_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_wlksand_00_oneshot, &gkInvalidAssetId, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_wlksnow_00_oneshot, &NMP1AudioSounds::SFXsam_b_wlkmetal_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_wlkstone_00_oneshot, &NMP1AudioSounds::SFXsam_b_wlkwood_00_oneshot,
    &gkInvalidAssetId, &gkInvalidAssetId, &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_wlkwood_00_oneshot};
static const CObjectId* kRightFootstepSounds[33] = {
    &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_wlkgrass_01_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_wlkdirt_01_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_wlkglass_01_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_wlkgrass_01_oneshot, &NMP1AudioSounds::SFXsam_b_wlkice_01_oneshot,
    &NMP1AudioSounds::SFXsam_b_wlklava_01_oneshot, &NMP1AudioSounds::SFXsam_b_wlkcrust_01_oneshot,
    &NMP1AudioSounds::SFXsam_b_wlkgrass_01_oneshot, &NMP1AudioSounds::SFXsam_b_wlkmetal_01_oneshot,
    &NMP1AudioSounds::SFXsam_b_wlkgrate_01_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_wlkmud_01_oneshot, &NMP1AudioSounds::SFXsam_b_wlkorg_01_oneshot,
    &NMP1AudioSounds::SFXsam_b_wlkphaz_01_oneshot, &NMP1AudioSounds::SFXsam_b_wlkglass_01_oneshot,
    &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_wlkmetal_01_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_wlksand_01_oneshot, &gkInvalidAssetId, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_wlksnow_01_oneshot, &NMP1AudioSounds::SFXsam_b_wlkmetal_01_oneshot,
    &NMP1AudioSounds::SFXsam_b_wlkstone_01_oneshot, &NMP1AudioSounds::SFXsam_b_wlkwood_01_oneshot,
    &gkInvalidAssetId, &gkInvalidAssetId, &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_wlkwood_01_oneshot};

static inline float GetAnalogInput(const CStateManager& mgr, const CFinalInput& input,
                                   NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetAnalogInput(NControlCommands::GetDataEnumValueForCommand(command),
                                              input, CCommandFrame::kFM_Filtered);
}

static inline bool GetDigitalHeldInput(const CStateManager& mgr, const CFinalInput& input,
                                       NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalHeldInput(
      NControlCommands::GetDataEnumValueForCommand(command), input, CCommandFrame::kFM_Filtered);
}

static inline bool GetDigitalPressedInput(const CStateManager& mgr, const CFinalInput& input,
                                          NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalPressedInput(
      NControlCommands::GetDataEnumValueForCommand(command), input, CCommandFrame::kFM_Filtered);
}

CAnimResMPT CPlayerMP1::MakePlayerAnimres(CObjectId resId, const CVector3f& scale) {
  return CAnimResMPT(resId, CScale3f(scale.GetX(), scale.GetY(), scale.GetZ()),
                     CAnimResMPT::skDefaultCharacter.GetString(), CAnimResMPT::skDefaultAnimation.GetString(), true);
}

const CPlayerMP1::TModelPtr& CPlayerMP1::GetMorphBallTransitionAdditiveShell(const CPlayerStateMP1& state) const {
  if (state.HasPowerUp(CPlayerStateMP1::kIT_SpiderBall)) {
    if (state.HasPowerUp(CPlayerStateMP1::kIT_PhazonSuit)) {
      return mMorphBall->GetTransitionShell(4);
    }
    return mMorphBall->GetTransitionShell(state.HasPowerUp(CPlayerStateMP1::kIT_GravitySuit) ? 3 : 2);
  }
  if (state.HasPowerUp(CPlayerStateMP1::kIT_VariaSuit) && mMorphBall->GetTransitionShell(1).get() != nullptr) {
    return mMorphBall->GetTransitionShell(1);
  }
  return mMorphBall->GetTransitionShell(0);
}

void* CPlayerMP1::TypesMatch(int type) const {
  return type == kTI_CPlayerMP1 ? const_cast< CPlayerMP1* >(this) : CPhysicsActorMP1::TypesMatch(type);
}

CPlayerMP1::CPlayerMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf, const CAABox& box,
                       CObjectId resId, CVector3f playerScale, float mass, float stepUp, float stepDown,
                       float ballRadius, const CMaterialListMP1& material)
: CPhysicsActorMP1(info, xf,
                   CModelDataMP1(mgr, *info.GetOwner(), MakePlayerAnimres(resId, playerScale),
                                 CAnimDataMP1::ETransformMode(0), CModelLightingDataMP1::Default()),
                   material, box, SMoverData(mass), CActorParametersMP1(), stepUp, stepDown)
, mParticleData(mgr, *GetOwnerGOC())
, mMovementState(NPlayer::kMS_OnGround)
, mAttachedActor(kInvalidUniqueId)
, mAttachedActorTime(0.f)
, mEnergyDrain(4)
, mStartingJumpTimeout(0.f)
, mSjTimer(0.f)
, mMinJumpTimeout(0.f)
, mCameraPitchAtJump(0.f)
, mJumpCameraTimer(0.f)
, x43c_(0.f)
, mFallCameraTimer(0.f)
, x444_(0.f)
, x448_(0.f)
, mCancelCameraPitch(false)
, mTimeSinceJump(1000.f)
, mSurfaceNormal(0.f, 1.f, 0.f)
, x460_(0.f)
, mSurfaceRestraint(kSR_Normal)
, mOutOfWaterTicks(2)
, mCurAcceleration(1)
, mAccelerationChangeTimer(0.f)
, mFpBounds(box)
, mBallTransHeight(1.f)
, mFirstPersonBox(rstl::make_ncrc_ptr< CCollidableAABox >(
      info.GetOwner()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(material), box))
, mCameraState(kCS_FirstPerson)
, mMorphBallState(kMS_Unmorphed)
, mSpawnedMorphBallState(kMS_Unmorphed)
, mFallingTime(0.f)
, mOrbitState(kOS_NoOrbit)
, mOrbitType(kOT_Close)
, mOrbitBrokenType(kOB_Default)
, mOrbitTargetId(kInvalidUniqueId)
, mOrbitPoint(0.f, 0.f, 0.f)
, mOrbitVector(0.f, 0.f, 0.f)
, mOrbitModeTimer(0.f)
, mOrbitZoneMode(kZI_Targeting)
, mOrbitZoneType(kZT_Ellipse)
, x514_(1)
, mOrbitNextTargetId(kInvalidUniqueId)
, x51c_(0.f)
, mOrbitLockEstablished(false)
, mOrbitPreventionTimer(0.f)
, mSidewaysDashing(false)
, mStrafeInputAtDash(0.f)
, mDashTimer(0.f)
, mDashButtonHoldTime(0.f)
, mDoneSidewaysDashing(false)
, mOrbitSource(2)
, mOrbitingEnemy(false)
, mDashSpeedMultiplier(1.5f)
, mNoStrafeDashBlend(false)
, mDashDuration(0.5f)
, mStrafeDashBlendDuration(0.45f)
, mScanState(kSS_NotScanning)
, mScanningTime(0.f)
, mCurScanTime(0.f)
, x590_(0.f)
, mScanningObject(kInvalidUniqueId)
, mGrappleState(kGS_None)
, mGrappleSwingTimer(0.f)
, mGrappleSwingAxis(0.f, 1.f, 0.f)
, x5ac_(0.f)
, x5b0_(0.f)
, x5b4_(0.f)
, mGrappleJumpTimeout(0.f)
, mInFreeLook(false)
, mLookButtonHeld(false)
, mLookAnalogHeld(false)
, mCurFreeLookCenteredTime(0.f)
, mFreeLookYawAngle(CRelAngle::FromRadians(0.f))
, mHorizFreeLookAngleVel(CRelAngle::FromRadians(0.f))
, mFreeLookPitchAngle(CRelAngle::FromRadians(0.f))
, mVertFreeLookAngleVel(CRelAngle::FromRadians(0.f))
, mFreeLookGyroState()
, mAimTarget(kInvalidUniqueId)
, mTargetAimPosition(0.f, 0.f, 0.f)
, mAimTargetAverage()
, mAssistedTargetAim(0.f, 0.f, 0.f)
, mAimTargetTimer(0.f)
, mGun(new CPlayerGunMP1(mgr, *info.GetOwner(), mParticleData.mData))
, mGunAlpha(1.f)
, mGunHolsterState(kGH_Drawn)
, x6a0_(0.f)
, mGunHolsterRemTime(gpTweakPlayerGun->GetGunNotFiringTime())
, mPlayerStuckTracker(NEW CPlayerStuckTrackerMP1())
, mMoveSpeedAvg()
, mMoveSpeed(0.f)
, mFlatMoveSpeed(0.f)
, mLookDir(GetTransform().GetColumn(2))
, mMoveDir(GetTransform().GetColumn(2))
, mLeaveMorphDir(GetTransform().GetColumn(2))
, mLastPosForDirCalc(GetTranslation())
, mGunDir(GetTransform().GetColumn(2))
, mTimeMoving(0.f)
, mControlDir(GetTransform().GetColumn(2))
, mControlDirFlat(GetTransform().GetColumn(2))
, mWasDamaged(false)
, mDamageAmt(0.f)
, mPrevDamageAmt(0.f)
, mDamageLocation(0.f, 0.f, 0.f)
, mImmuneTimer(0.f)
, x794_(0.f)
, mMorphTime(0.f)
, mMorphDuration(0.f)
, mBallTransitionStage(0)
, x7a4_(0)
, mBallTransitionAnim(-1)
, mAlpha(1.f)
, mTransitionVel(0.f)
, mLeaveMorphballAllowed(true)
, mTransitionBeamTransforms()
, mTransitionModelTransforms()
, mTransitionAlphas()
, mStaticTimer(0.f)
, mStaticOutSpeed(0.f)
, mStaticInSpeed(0.f)
, mHudDisableType(kHD_Invalid)
, mVisorStaticAlpha(1.f)
, mFrozenTimeout(0.f)
, mIceBreakJumps(0)
, mFrozenTimeoutBias(0.f)
, mAdditionalIceBreakJumps(0)
, mFrozenSfx(CAudioHandle::NullHandle())
, mControlsFrozen(false)
, mControlsFrozenTimeout(0.f)
, mCameraBob(new CPlayerCameraBobMP1(CPlayerCameraBobMP1::kCBT_One))
, mDamageLoopSfx(CAudioHandle::NullHandle())
, mSamusVoiceTimeout(0.f)
, mSamusVoicePriority(0)
, mDamageSfxTimer(0.f)
, mDamageLoopSfxId(CObjectId::Invalid())
, mFootstepSfxTimer(0.f)
, mFootstepSfxSel(kFS_None)
, mLastVelocity(0.f, 0.f, 0.f)
, mVisorSteam(0.f, 0.f, 0.f, CObjectTag::Invalid())
, mTransitionSuit(CPlayerStateMP1::EPlayerSuit(-1))
, mAnimRes(resId, CScale3f(playerScale.GetX(), playerScale.GetY(), playerScale.GetZ()),
           CAnimResMPT::skDefaultCharacter.GetString(), CAnimResMPT::skDefaultAnimation.GetString(), true)
, mBeam(CPlayerStateMP1::kBI_Power)
, mGunWorldXf(CTransform4f::skIdentity)
, mTransitionFilterTimer(0.f)
, mDistanceUnderWater(0.f)
, mInLava(false)
, mUnderWaterBubblesDesc(static_cast< CGenDescription* >(nullptr))
, mUnderWaterBubblesTimer(0.f)
, mRidingPlatform(kInvalidUniqueId)
, mPlayerHint(kInvalidUniqueId)
, mPlayerHintPriority(1000)
, mVisorChangeRequested(false)
, mShowCrosshairs(false)
, x1074_2_(true)
, mCanEnterMorphBall(true)
, mCanLeaveMorphBall(true)
, mSpiderBallControlXY(false)
, mControlDirOverride(false)
, mInWaterMovement(false)
, x1075_0_(false)
, mSplashUpdated(false)
, x1075_2_(false)
, mCamSubmerged(false)
, mSlidingOnWall(false)
, mHitWall(false)
, mStepCameraZBiasDirty(true)
, mExtendTargetDistance(false)
, mInterpolatingControlDir(false)
, mOutOfBallLookAtHint(false)
, mAimingAtProjectile(false)
, mAligningGrappleSwingTurn(false)
, mDisableInput(false)
, mNewScanScanning(false)
, mOverrideRadarRadius(false)
, mNoDamageLoopSfx(false)
, mOutOfBallLookAtHintActor(false)
, x1077_2_(false)
, mEyeOffset(0.f)
, mStepCameraOffset(0.f)
, mBombJumpCount(0)
, mBombJumpCheckDelayFrames(0)
, mControlDirOverrideDir(0.f, 1.f, 0.f)
, mDeathTime(0.f)
, mControlDirInterpTime(0.f)
, mControlDirInterpDur(0.f)
, mDeathPowerBomb(kInvalidUniqueId)
, mPreThinkDt(0.f)
, mFrozenRequester(CObjectId::Invalid())
, mFrozenEffectId(kInvalidUniqueId)
, mFrozenEffectAmount(0.f)
, mSustainedDamageCount(0)
, mSustainedDamageTime(0.f)
, x1120_(0.f)
, x1124_(0.f)
, mPhazonDamageIndex(0)
, x1148_(1.f)
, x114c_(1.f)
, mAttachedActorStruggle(0.f)
, mDamageLoopSfxDelayTicks(2)
, mSamusExhaustedVoiceTimer(4.f)
, x115c_(false)
, x115d_(false)
, mAimingCursor(false, 0)
, mLastInput(CFinalInput::NoInput(0, 0.16f, nullptr))
, x1608_(0.f)
, x160c_(0.f)
, x1610_0_(false)
, x1610_1_(false)
, mInteractionTime(skMaxInteractionTime)
, mMaxInteractionTime(skMaxInteractionTime)
, mBallJump(false)
, mBallJumpFromPlatform(false)
, x161c_2_(false)
, x161c_3_(true)
, mBallJumpPlatform(kInvalidUniqueId)
, mFreeLookFilter(NEW CIIRFilter(CIIRFilter::kFT_IIR, IFilter::EFilterResponse(4), 0, 0.1f))
, x1630_(CRelAngle::FromRadians(0.f))
, x1634_(0.f)
, x1638_(0.f)
, x163c_(0.f)
, x1640_(false)
, mAllowGunFidgets(true)
, mPhazonDamageHack(false)
, mTripleBombJumpHack(false)
, mFrozenPerformanceHint(NEW SPerformanceHint())
, mDeathSfx(CAudioHandle::NullHandle())
, mNearPlaneOffset(0.f)
, mEnvironmentalRumble(false)
, x16e1_(false)
, x16e2_(false)
, x16e3_(false) {
  const CModelDataMP1 beamModel(*GetOwnerGOC(),
                                CStaticResMPT(gpTweakPlayerRes->GetBallTransitionBeamResId(mBeam),
                                              CScale3f(playerScale.GetX(), playerScale.GetY(), playerScale.GetZ())),
                                CModelLightingDataMP1::Default());
  mBallTransitionBeamModel.reset(beamModel.HasModel() ? NEW CModelDataMP1(beamModel) : nullptr);
  mTransitionModels.reserve(3);
  const rstl::ncrc_ptr< CSceneProxy >& scene = info.GetOwner()->EntityGOC()->GetArea()->GetSceneProxy();
  mMorphBall.reset(new CMorphBallMP1(mgr, *this, ballRadius, scene));
  const CAABox ballBox = mMorphBall->GetCollidableSphere().GetAABox();
  mMorphBallBox = rstl::make_ncrc_ptr< CCollidableAABox >(
      info.GetOwner()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(material),
      CAABox(CVector3f(ballBox.GetMinPoint().GetX(), box.GetMinPoint().GetY(), ballBox.GetMinPoint().GetZ()),
             CVector3f(ballBox.GetMaxPoint().GetX(), box.GetMaxPoint().GetY(), ballBox.GetMaxPoint().GetZ())));
  SetLastNonCollidingState(
      CMotionStateMP1(GetTranslation(),
                      CNUQuaternion::BuildFromQuaternion(CQuaternion::FromMatrix(GetTransform())),
                      CVector3f(0.f, 0.f, 0.f), CAxisAngle(CVector3f(0.f, 0.f, 0.f))));
  mGun->SetTransform(GetTransform());
  mGun->GrappleArm().SetTransform(GetTransform());
  InitialiseAnimation();
  if (HasModelData()) {
    const CAABox bounds = ModelData()->GetBounds(CTransform4f::skIdentity);
    mBallTransHeight = bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY();
  }
  mMoveDir.SetY(0.f);
  if (mMoveDir.IsNormalizable()) {
    mMoveDir.Normalize();
  }
  mAccelerationTable.push_back(20.f);
  mAccelerationTable.push_back(80.f);
  mAccelerationTable.push_back(80.f);
  mAccelerationTable.push_back(270.f);
  SetMaxVelocityAfterCollision(25.f);
  for (int& damage : mPhazonDamageHistory) {
    damage = 0;
  }
  mNearbyOrbitObjects.reserve(64);
  mOnScreenOrbitObjects.reserve(64);
  mOffScreenOrbitObjects.reserve(64);
  mScanAndGrappleQueries.reset(CGuiOccludedSpriteSceneNodeProxy::Build(
      scene,
      CGuiOccludedSpriteSceneNodeCreateData(CRenderSceneNodeCreateData("CPlayerMP1_Scan_Grapple_Occlusion"), 64),
      true));
  mScanAndGrappleQueries->SetActive(true);
  if (HasModelData()) {
    CModelDataMP1& model = *ModelData();
    if (!close_enough(playerScale, model.GetScale(), 0.0001f)) {
      model.SetScale(playerScale);
    }
  }
  if (CModelDataMP1* const model = mBallTransitionBeamModel.get()) {
    if (!close_enough(playerScale, model->GetScale(), 0.0001f)) {
      model->SetScale(playerScale);
    }
  }
  if (const CObjectTag* const tag = gpResourceFactory->GetResourceIdByName("UnderWaterRotationBubbles")) {
    mUnderWaterBubblesDesc = gpResourceStore->GetObj(*tag);
    NScriptEffect::STransformEffectInfo effect;
    effect.mTransformType = 2;
    effect.x4_0_ = false;
    mUnderWaterBubbles.reset(
        new (CMemoryPooled::AllocPooled(sizeof(CManagedEmitterEffectModule), true, IAllocator::ECategory(0xf), nullptr))
            CManagedEmitterEffectModule(mUnderWaterBubblesDesc, effect, nullptr));
  }
  mFrozenPerformanceHint->mDynamicResolution.mMode = NDynamicResolution::kM_Explicit;
  mFrozenPerformanceHint->mDynamicResolution.mExplicit.mScale = 0.8f;
  mFrozenPerformanceHint->mDynamicResolution.mExplicit.mTransition = 0;
}

CPlayerMP1::~CPlayerMP1() {}

bool CPlayerMP1::GetMorphBallTransitionState() const { return IsMorphBallTransitioning(); }

void CPlayerMP1::HolsterGun(CStateManager& mgr) {
  if (mGunHolsterState == kGH_Holstered || mGunHolsterState == kGH_Holstering) {
    return;
  }
  float holsterTime = mMorphBallState == kMS_Morphing ? 0.1f : gpTweakPlayerGun->GetGunHolsterTime();
  if (mGunHolsterState == kGH_Drawing) {
    holsterTime *= 1.f - mGunHolsterRemTime / 0.45f;
  }
  mGunHolsterRemTime = holsterTime;
  mGunHolsterState = kGH_Holstering;
  mGun->CancelFiring(mgr, *this);
  x6a0_ = 0.f;
  SetAimTargetId(kInvalidUniqueId);
}

void CPlayerMP1::SetAimTargetId(TUniqueId target) {
  if (target == kInvalidUniqueId || mAimTarget != target) {
    mAimTargetAverage.clear();
  }
  mAimTarget = target;
}

void CPlayerMP1::HolsterGunNow(CStateManager& mgr) {
  mGunHolsterState = kGH_Holstered;
  x6a0_ = 0.f;
  mGunHolsterRemTime = 0.f;
  mGun->CancelFiring(mgr, *this);
  SetAimTargetId(kInvalidUniqueId);
}

void CPlayerMP1::DrawGun(CStateManager& mgr) {
  if (mGunHolsterState != kGH_Holstered || CheckPostGrapple()) {
    return;
  }
  mGunHolsterState = kGH_Drawing;
  x6a0_ = 0.f;
  mGunHolsterRemTime = 0.45f;
  mGun->ResetIdle(mgr, *this);
}

void CPlayerMP1::UpdateGunState(const CFinalInput& input, CStateManager& mgr) {
  const float dt = input.GetDeltaTime();
  x6a0_ += dt;
  switch (mGunHolsterState) {
  case kGH_Holstered: {
    const bool grappling = !GetDigitalHeldInput(mgr, input, NControlCommands::kC_FireOrBomb) &&
                           !GetDigitalHeldInput(mgr, input, NControlCommands::kC_MissileOrPowerBomb) &&
                           mGrappleState != kGS_None;
    const CPlayerStateMP1* const state = GameLogicMP1(mgr).GetPlayerState();
    if (mGrappleState == kGS_None && state->GetCurrentVisor() != CPlayerStateMP1::kPV_Scan &&
        state->GetTransitioningVisor() != CPlayerStateMP1::kPV_Scan && !grappling) {
      DrawGun(mgr);
    }
    break;
  }
  case kGH_Drawing:
    if (mGunHolsterRemTime > 0.f) {
      mGunHolsterRemTime -= dt;
    } else {
      mGunHolsterState = kGH_Drawn;
      mGunHolsterRemTime = gpTweakPlayerGun->GetGunNotFiringTime();
      x6a0_ = 0.f;
    }
    break;
  case kGH_Drawn:
    if (GetDigitalHeldInput(mgr, input, NControlCommands::kC_FireOrBomb) ||
        GetDigitalHeldInput(mgr, input, NControlCommands::kC_MissileOrPowerBomb) || !mGun->IsNotFidgeting()) {
      mGunHolsterRemTime = gpTweakPlayerGun->GetGunNotFiringTime();
    }
    break;
  case kGH_Holstering:
    if (mGunHolsterRemTime > 0.f) {
      mGunHolsterRemTime -= dt;
    } else {
      mGunHolsterState = kGH_Holstered;
      x6a0_ = 0.f;
    }
    break;
  }
}

void CPlayerMP1::UpdateAimTargetPrediction(const CTransform4f& xf, CStateManager& mgr) {
  if (mAimTarget == kInvalidUniqueId) {
    return;
  }
  const CActorMP1* const target = TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAimTarget));
  if (!target) {
    return;
  }
  mAimingAtProjectile = TCastToConstPtr< CGameProjectileMP1 >(target) != nullptr;
  const CVector3f instantTarget = target->GetAimPosition(mgr, 0.f);
  const CVector3f gunToTarget = instantTarget - xf.GetTranslation();
  const float timeToTarget = gunToTarget.Magnitude() / mGun->GetBeamVelocity();
  const CVector3f predictedTarget = target->GetAimPosition(mgr, timeToTarget);
  mTargetAimPosition = instantTarget;
  const CVector3f offset = predictedTarget - instantTarget;
  if (offset.Magnitude() < 0.1f) {
    mAimTargetAverage.push_front(CVector3f(0.f, 0.f, 0.f));
  } else {
    mAimTargetAverage.push_front(offset);
  }
  CVector3f assisted = predictedTarget;
  if (mAimTargetAverage.GetAverage().valid() && !mAimingAtProjectile) {
    assisted = instantTarget + *mAimTargetAverage.GetAverage();
  }
  mAssistedTargetAim = assisted;
}

void CPlayerMP1::UpdateAssistedAiming(const CTransform4f& xf, CStateManager& mgr) {
  CTransform4f assistXf = xf;
  if (TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAimTarget))) {
    CVector3f gunToTarget = mAssistedTargetAim - xf.GetTranslation();
    CVector3f gunToTargetFlat(gunToTarget.GetX(), 0.f, gunToTarget.GetZ());
    const float gunToTargetFlatMag = gunToTargetFlat.Magnitude();
    CVector3f gunDirFlat(xf.GetColumn(2).GetX(), 0.f, xf.GetColumn(2).GetZ());
    const float gunDirFlatMag = gunDirFlat.Magnitude();
    if (gunToTargetFlat.IsNormalizable() && gunDirFlat.IsNormalizable()) {
      gunToTargetFlat = gunToTargetFlat / gunToTargetFlatMag;
      gunDirFlat = gunDirFlat / gunDirFlatMag;
      float verticalAngle = atan2f(gunToTarget.GetY(), gunToTargetFlatMag);
      verticalAngle -= atan2f(xf.GetColumn(2).GetY(), gunDirFlatMag);
      bool tooFarUp = false;
      if (!mAimingAtProjectile && __builtin_fabsf(verticalAngle) > gpTweakPlayer->GetAimAssistVerticalAngle()) {
        verticalAngle = 0.f;
        tooFarUp = true;
      }
      const CVector3f cross = CVector3f::Cross(gunDirFlat, gunToTargetFlat);
      float horizontalAngle = acosf(CMath::Clamp(-1.f, CVector3f::Dot(gunDirFlat, gunToTargetFlat), 1.f));
      bool tooFarAside = false;
      if (!mAimingAtProjectile && __builtin_fabsf(horizontalAngle) > gpTweakPlayer->GetAimAssistHorizontalAngle()) {
        horizontalAngle = 0.f;
        tooFarAside = true;
      }
      if (cross.GetY() > 0.f) {
        horizontalAngle = -horizontalAngle;
      }
      if (tooFarUp || tooFarAside) {
        verticalAngle = 0.f;
        horizontalAngle = 0.f;
      }
      const float sinHorizontal = sinf(horizontalAngle);
      const float x = -sinHorizontal * cosf(verticalAngle);
      const float cosHorizontal = cosf(horizontalAngle);
      const float z = cosHorizontal * cosf(verticalAngle);
      gunToTarget = xf.Rotate(CVector3f(x, sinf(verticalAngle), z));
      assistXf = CTransform4f::LookAt(CVector3f::skZeroVector, gunToTarget, CVector3f::skUpVector, 1.9073486e-06f);
    }
  }
  mGun->SetAssistAimTransform(assistXf);
}

void CPlayerMP1::UpdateGunTransform(const CVector3f& gunPos, CStateManager& mgr) {
  const float eyeHeight = GetEyeHeight();
  const CTransform4f cameraXf = GameLogicMP1(mgr).GetCameraManager()->GetCurrentCameraTransform(mgr);
  CTransform4f gunXf = cameraXf;
  CVector3f viewGunPos;
  if (mMorphBallState == kMS_Morphing) {
    viewGunPos = cameraXf * CVector3f(gunPos.GetX(), gunPos.GetY() - eyeHeight, gunPos.GetZ());
  } else {
    const CVector3f eyePosition = GetEyePosition();
    viewGunPos =
        eyePosition + cameraXf.Rotate(CVector3f(gunPos.GetX(), gunPos.GetY() - eyeHeight, gunPos.GetZ()));
  }
  gunXf.SetTranslation(viewGunPos);
  const CUnitVector3f rightDir(-cameraXf.GetColumn(0));
  switch (mGunHolsterState) {
  case kGH_Drawing: {
    const float liftAngle = CMath::Clamp(-1.f, mGunHolsterRemTime / 0.45f, 1.f);
    if (liftAngle > 0.01f) {
      gunXf = CQuaternion::AxisAngle(rightDir, CRelAngle::FromRadians(-liftAngle *
                                                                      gpTweakPlayerGun->GetFixedVerticalAim()))
                  .BuildTransform4f() *
              cameraXf.GetRotation();
      gunXf.SetTranslation(viewGunPos);
    }
    break;
  }
  case kGH_Holstered:
    gunXf = CQuaternion::AxisAngle(rightDir, CRelAngle::FromRadians(-gpTweakPlayerGun->GetFixedVerticalAim()))
                .BuildTransform4f() *
            cameraXf.GetRotation();
    gunXf.SetTranslation(viewGunPos);
    break;
  case kGH_Holstering: {
    const float liftAngle =
        1.f - (mMorphBallState == kMS_Morphing
                   ? CMath::Clamp(-1.f, mGunHolsterRemTime / 0.1f, 1.f)
                   : CMath::Clamp(-1.f, mGunHolsterRemTime / gpTweakPlayerGun->GetGunHolsterTime(), 1.f));
    if (liftAngle > 0.01f) {
      gunXf = CQuaternion::AxisAngle(rightDir, CRelAngle::FromRadians(-liftAngle *
                                                                      gpTweakPlayerGun->GetFixedVerticalAim()))
                  .BuildTransform4f() *
              cameraXf.GetRotation();
      gunXf.SetTranslation(viewGunPos);
    }
    break;
  }
  default:
    break;
  }
  mGun->SetTransform(gunXf);
  UpdateAimTargetPrediction(gunXf, mgr);
  UpdateAssistedAiming(gunXf, mgr);
}

const CTransform4f& CPlayerMP1::GetFirstPersonCameraTransform(CStateManager& mgr) const {
  return GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera()->GetGunFollowTransform();
}

void CPlayerMP1::UpdateDebugCamera(CStateManager&) {}

void CPlayerMP1::UpdateArmAndGunTransforms(float dt, CStateManager& mgr) {
  CVector3f gunPos(0.f, 0.6f, 0.f);
  CVector3f grapplingArmPos(0.f, 0.f, 0.f);
  if (mMorphBallState != kMS_Morphed) {
    gunPos = gpTweakPlayerGun->GetGunPosition();
    grapplingArmPos = mGun->GetGrappleArm().IsArmMoving() ? CVector3f::skZeroVector
                                                          : gpTweakPlayerGun->GetGrapplingArmPosition();
    gunPos.SetY(gunPos.GetY() + GetEyeHeight());
    grapplingArmPos.SetY(GetEyeHeight() + grapplingArmPos.GetY());
  }
  const CTransform4f bobXf =
      mGun->GetNoGunBob() ? CTransform4f::skIdentity : mCameraBob->GetGunBobTransformation(mgr);
  UpdateGunTransform(gunPos + bobXf.GetTranslation(), mgr);
  UpdateGrappleArmTransform(grapplingArmPos, mgr, dt);
}

void CPlayerMP1::ForceGunOrientation(const CTransform4f& xf, CStateManager& mgr) {
  HolsterGunNow(mgr);
  mGunDir = xf.GetColumn(2);
  mGun->SetTransform(xf);
  UpdateArmAndGunTransforms(0.01f, mgr);
}

void CPlayerMP1::Update(float dt, CStateManager& mgr) {
  UpdateInteractionTimer(dt, mgr);
  SetCoefficientOfRestitutionModifier(0.f);
  UpdateMorphBallTransition(dt, mgr);
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (!logic.GetPlayerState()->IsPlayerAlive()) {
    const float lastDeathTime = mDeathTime;
    if (lastDeathTime == 0.f) {
      NMP1AudioUtils::CSfxManager::KillAll(NMP1AudioUtils::CSfxManager::kSC_Game);
      NMP1AudioUtils::CStreamAudioManager::StopAudio();
      if (mMorphBallState == kMS_Unmorphed) {
        DoSfxEffects(NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXsam_r_die_00_oneshot,
                                                           *GetOwnerGOC(), 0x7f, 0x40, false, 0x7f, false, 0));
      }
      if (!mDeathSfx.IsValid()) {
        mDeathSfx = NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXsam_r_damage_lp_00_looped, 0x7f, 0x40,
                                                          true, 0xff, true, 0);
      }
    }
    mDeathTime += dt;
    if (mMorphBallState == kMS_Unmorphed) {
      if (lastDeathTime < 2.f && mDeathTime >= 2.f && mDeathSfx.IsPlaying()) {
        mDeathSfx.Stop();
        mDeathSfx.SetNull();
      }
    } else {
      if (lastDeathTime < 1.f && mDeathTime >= 1.f) {
        mDeathPowerBomb = mGun->DropPowerBomb(mgr);
      }
      if (lastDeathTime < 4.f && mDeathTime >= 4.f) {
        DoSfxEffects(NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXsam_r_die_00_oneshot,
                                                           *GetOwnerGOC(), 0x7f, 0x40, false, 0x7f, false, 0));
      }
      if (lastDeathTime < 1.f && mDeathTime >= 1.f && mDeathSfx.IsValid()) {
        mDeathSfx.Stop();
        mDeathSfx.SetNull();
      }
    }
  }
  switch (mMorphBallState) {
  case kMS_Unmorphed:
  case kMS_Morphing:
  case kMS_Unmorphing:
    if (HasModelData()) {
      const CTransform4f locator = ModelData()->GetScaledLocatorTransform(rstl::string_l("GUN_LCTR"));
      mGunWorldXf = GetTransform() * locator;
    }
    break;
  default:
    break;
  }
  if (mMorphBallState == kMS_Unmorphed) {
    UpdateAimTargetTimer(dt);
    UpdateAimTarget(mgr);
    UpdateOrbitModeTimer(dt);
  }
  UpdateOrbitPreventionTimer(dt);
  if (mMorphBallState == kMS_Morphed) {
    mMorphBall->Update(dt, mgr, *GetOwnerGOC()->EntityGOC()->GetArea());
  } else {
    mMorphBall->StopRollingSounds();
  }
  if (IsMorphBallTransitioning()) {
    mMorphBall->UpdateEffects(dt, mgr);
  }
  UpdateGunAlpha();
  UpdateVisorTransition(dt, mgr);
  logic.SetEntityAreaId(*this, logic.GetCurrentAreaId());
  UpdatePlayerSounds(dt);
  if (mAttachedActor != kInvalidUniqueId) {
    mAttachedActorTime += dt;
  }
  if (mHudDisableType != kHD_Invalid) {
    mStaticTimer = CMath::NeonMax(mStaticTimer - dt, 0.f);
    if (mStaticTimer > 0.f) {
      mVisorStaticAlpha = CMath::NeonMax(mVisorStaticAlpha - dt * mStaticOutSpeed, 0.f);
    } else {
      mVisorStaticAlpha = CMath::NeonMin(mVisorStaticAlpha + dt * mStaticInSpeed, 1.f);
      if (mVisorStaticAlpha == 1.f) {
        mHudDisableType = kHD_Invalid;
      }
    }
  }
  mEnergyDrain.ProcessEnergyDrain(mgr, dt);
  mMoveSpeedAvg.push_front(mMoveSpeed);
  logic.PlayerState()->UpdateStaticInterference(mgr, dt);
  if (!IsPlayerMotionAllowed(mgr)) {
    Stop(mgr);
  }
  if (IsEnergyLow(mgr)) {
    mSamusExhaustedVoiceTimer -= dt;
  } else {
    mSamusExhaustedVoiceTimer = 4.f;
  }
  if (!logic.GetCameraManager()->IsInCinematicCamera() && mSamusExhaustedVoiceTimer <= 0.f) {
    PlayVocalSound(NMP1AudioSounds::SFXsam_r_neardeth_00_oneshot, 0x7f, 7);
    mSamusExhaustedVoiceTimer = 4.f;
  }
}

void CPlayerMP1::UpdateInteractionTimer(float dt, const CStateManager& mgr) {
  if (!GameLogicMP1(mgr).GetCameraManager()->IsInCinematicCamera()) {
    mInteractionTime = mInteractionTime > 0.f ? mInteractionTime - dt : 0.f;
  }
}

void CPlayerMP1::DoSfxEffects(CAudioHandle sfx) {
  sfx.SetSpatialUserFactor(NMP1AudioUtils::kUserFactor_UnderWater.GetId(), CheckSubmerged() ? 1.f : 0.f);
}

void CPlayerMP1::UpdateGunAlpha() { mGunAlpha = mGunHolsterState == kGH_Holstered ? 0.f : 1.f; }

void CPlayerMP1::UpdateVisorTransition(float dt, CStateManager& mgr) {
  CPlayerStateMP1* const state = GameLogicMP1(mgr).PlayerState();
  if (state->GetIsVisorTransitioning()) {
    state->UpdateVisorTransition(mgr, dt);
  }
}

void CPlayerMP1::UpdatePlayerSounds(float dt) {
  if (mDamageSfxTimer > 0.f) {
    mDamageSfxTimer -= dt;
    if (mDamageSfxTimer <= 0.f) {
      mDamageLoopSfx.Stop();
      mDamageLoopSfx.SetNull();
    }
  }
  if (mFrozenSfx.IsValid() && !mFrozenSfx.IsPlaying()) {
    mFrozenSfx.SetNull();
  }
}

bool CPlayerMP1::IsPlayerMotionAllowed(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CCinematicCameraMP1* const camera =
      TCastToConstPtr< CCinematicCameraMP1 >(logic.GetCameraManager()->GetCurrentCinematicCamera(mgr));
  return logic.GetPlayerState()->IsPlayerAlive() &&
         !(camera && mCameraState == kCS_Spawned && camera->GetFlags() & CCinematicCameraMP1::kF_StopPlayer);
}

bool CPlayerMP1::IsEnergyLow(const CStateManager& mgr) const {
  const float energy = CMath::NeonMax(CMath::CeilingF(GetHealthInfo(mgr)->GetHP()), 0.f);
  const float limit =
      GameLogicMP1(mgr).GetPlayerState()->GetItemCapacity(CPlayerStateMP1::kIT_EnergyTanks) < 4 ? 30.f : 99.f;
  return energy <= limit;
}

bool CPlayerMP1::PlayVocalSound(CObjectId sfx, short volume, int priority) {
  if (mMorphBallState == kMS_Morphed) {
    return false;
  }
  if (mSamusVoiceSfx.IsValid() && mSamusVoiceSfx.IsPlaying()) {
    if (mSamusVoicePriority >= priority) {
      return false;
    }
    mSamusVoiceSfx.Stop();
  }
  mSamusVoiceSfx =
      NMP1AudioUtils::CSfxManager::SfxStart(sfx, *GetOwnerGOC(), volume, 0x40, false, 0x7f, false, 0);
  mSamusVoicePriority = priority;
  return true;
}

void CPlayerMP1::UpdateVisorState(const CFinalInput& input, float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mVisorSteamShip1.Update(dt, mgr);
  CPlayerStateMP1* const state = logic.PlayerState();
  if (TCastToConstPtr< CScriptGrapplePointMP1 >(logic.GetObjectById(mOrbitTargetId))) {
    return;
  }
  if (mOrbitState == kOS_Grapple || !IsVisorSelectAllowed(*state)) {
    return;
  }
  const CPlayerStateMP1::EPlayerVisorMP1 activeVisor = state->GetTransitioningVisor();
  if (activeVisor == CPlayerStateMP1::kPV_Scan &&
      (GetDigitalPressedInput(mgr, input, NControlCommands::kC_FireOrBomb) ||
       GetDigitalPressedInput(mgr, input, NControlCommands::kC_MissileOrPowerBomb)) &&
      state->HasPowerUp(CPlayerStateMP1::kIT_CombatVisor)) {
    state->StartTransitionToVisor(mgr, CPlayerStateMP1::kPV_Combat);
    DrawGun(mgr);
  }
  CPlayerStateMP1::EPlayerVisorMP1 newVisor = activeVisor;
  if (NSharedPlayerControls::GetVisorSelectCommandPressed(mgr, NControlCommands::kC_NextVisor, x115c_, x115d_)) {
    const uint current = state->GetCurrentVisor();
    const SVisorSelect* next = nullptr;
    for (uint i = 0; i < 4; ++i) {
      const SVisorSelect& select = skVisorSelects[(current + i + 1) % 4];
      if (state->HasPowerUp(select.mItem)) {
        next = &select;
        break;
      }
    }
    if (!next) {
      return;
    }
    mVisorChangeRequested = true;
    newVisor = next->mVisor;
  } else {
    for (const SVisorSelect& select : skVisorSelects) {
      if (state->HasPowerUp(select.mItem) &&
          NSharedPlayerControls::GetVisorSelectCommandPressed(mgr, select.mCommand, x115c_, x115d_)) {
        newVisor = select.mVisor;
        mVisorChangeRequested = true;
      }
    }
  }
  if (activeVisor != newVisor) {
    state->StartTransitionToVisor(mgr, newVisor);
    if (newVisor == CPlayerStateMP1::kPV_Scan) {
      HolsterGun(mgr);
    } else {
      DrawGun(mgr);
    }
  }
}

bool CPlayerMP1::IsVisorSelectAllowed(const CPlayerStateMP1& state) const {
  return mHudDisableType != kHD_NoVisorSelect && mMorphBallState == kMS_Unmorphed &&
         !state.GetIsVisorTransitioning() && mScanState == kSS_NotScanning;
}

void CPlayerMP1::UpdateCrosshairsState(const CStateManager&, const CFinalInput&) { mShowCrosshairs = false; }

CObjectId CPlayerMP1::SfxIdFromMaterial(const CCollisionMaterial& material, const CObjectId* const* table,
                                        const CObjectId& defaultSfx) {
  if (material.GetMaterialType() != NCollisionMaterial::EMaterialType(-1)) {
    const CObjectId* const sfx = table[uint(material.GetMaterialType())];
    if (sfx != nullptr && *sfx != CObjectId::Invalid()) {
      return *sfx;
    }
  }
  return defaultSfx;
}

CObjectId CPlayerMP1::GetMaterialSoundUnderPlayer(CStateManager& mgr, const CObjectId* const* table,
                                                  const CObjectId& defaultSfx) {
  NPhysicsCollision::SRayResult result;
  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  if (NPhysicsCollision::RayIntersection(world, CFixedLengthRay(GetTranslation(), static_cast< const CUnitVector3f& >(CVector3f::skDownVector), 1.5f),
                                         CIncludeCollisionFilter(CCollisionFilterList(0x8000)),
                                         GetPhysicsObjectId(), result)) {
    return SfxIdFromMaterial(result.mMaterial, table, defaultSfx);
  }
  if (const CPhysicsObject* const object = GetPhysicsObject(mgr)) {
    for (const CCollisionImpact& impact : object->GetState().GetLastCollisionInfo().GetImpacts()) {
      const CCollisionContact& contact = impact.GetOtherContact(GetPhysicsObjectId());
      if (NCollisionUtils::is_floor(contact.GetMaterial(), contact.GetNormal()) && !(contact.GetMaterial().GetFilters() & 1)) {
        return SfxIdFromMaterial(contact.GetMaterial(), table, defaultSfx);
      }
    }
  }
  return defaultSfx;
}

void CPlayerMP1::UpdateFootstepSounds(const CFinalInput& input, CStateManager& mgr, float dt) {
  if (mMorphBallState != kMS_Unmorphed || mMovementState != NPlayer::kMS_OnGround) {
    return;
  }
  mFootstepSfxTimer += dt;
  const float turn = TurnInput(mgr, input);
  const float forward = ForwardInput(mgr, input, turn);
  short volume = 0x60;
  float delay = 0.f;
  if (__builtin_fabsf(forward) > 0.05f || mOrbitState != kOS_NoOrbit) {
    const CVector3f velocity = GetVelocityWR(mgr);
    const float speed = velocity.Magnitude();
    const float speedFactor = __builtin_fminf(speed / GetActualFirstPersonMaxVelocity(mgr, dt), 1.f);
    if (speedFactor > 0.05f) {
      delay = 0.85f - 0.47500002f * speedFactor;
      if (mFootstepSfxSel == kFS_None) {
        mFootstepSfxSel = kFS_Left;
      }
    } else {
      mFootstepSfxTimer = 0.f;
      mFootstepSfxSel = kFS_None;
    }
    if (mFootstepSfxSel == kFS_None) {
      return;
    }
    volume = short(int(speedFactor * 38.f + 89.f));
  } else {
    const float turnFactor = __builtin_fminf(__builtin_fabsf(turn), 1.f);
    if (turnFactor > 0.05f) {
      if (mFootstepSfxSel == kFS_Left) {
        delay = 1.f - 0.81299996f * turnFactor;
      } else {
        delay = 3.f - 2.438f * turnFactor;
      }
      if (mFootstepSfxSel == kFS_None) {
        mFootstepSfxSel = kFS_Left;
        delay = mFootstepSfxTimer;
      }
    } else {
      mFootstepSfxTimer = 0.f;
      mFootstepSfxSel = kFS_None;
      return;
    }
  }
  if (mFootstepSfxTimer > delay) {
    static const float skDeepWater = GetEyeHeight() - 0.1f;
    if (IsInFluid() && mDistanceUnderWater > 0.f && mDistanceUnderWater < skDeepWater) {
      const CObjectId& sfx = mInLava ? (mFootstepSfxSel == kFS_Left ? NMP1AudioSounds::SFXsam_b_wlklava_00_oneshot
                                                                    : NMP1AudioSounds::SFXsam_b_wlklava_01_oneshot)
                                     : (mFootstepSfxSel == kFS_Left ? NMP1AudioSounds::SFXsam_b_wlkwatr_00_oneshot
                                                                    : NMP1AudioSounds::SFXsam_b_wlkwatr_01_oneshot);
      DoSfxEffects(
          NMP1AudioUtils::CSfxManager::SfxStart(sfx, *GetOwnerGOC(), volume, 0x40, true, 0x7f, false, 0));
    } else {
      const CObjectId sfx = GetMaterialSoundUnderPlayer(
          mgr, mFootstepSfxSel == kFS_Left ? kLeftFootstepSounds : kRightFootstepSounds, CObjectId::Invalid());
      DoSfxEffects(
          NMP1AudioUtils::CSfxManager::SfxStart(sfx, *GetOwnerGOC(), volume, 0x40, true, 0x7f, false, 0));
    }
    mFootstepSfxTimer = 0.f;
    mFootstepSfxSel = mFootstepSfxSel == kFS_Left ? kFS_Right : kFS_Left;
  }
}

// The variables of the steam's effect.
static const CGuid skSteamAmountVariable("adaa0e6e-adc2-4798-8256-5bad55a79b51"); // names are guesses
static const CGuid skSteamTimeVariable("42cb395e-7a3a-4842-8b77-96779420664e");
static const CGuid skSteamActiveVariable("bbc89d9c-fb0b-4ba6-a621-7b7100ce24c3");
static const CGuid skSteamVectorVariable1("78453678-edc6-4311-96b7-b37621aedb25");
static const CGuid skSteamVectorVariable2("8e03e6e6-a4cf-412b-9f04-41a92158214e");
static const CGuid skSteamScaleVariable("5722cee3-18b0-4f50-8130-36c400f16744");
static const CGuid skSteamColorVariable("061627ff-4637-42e9-9daf-a634f4877128");
static const CGuid skFrozenAmountVariable("de3a3b53-9c80-43d7-9ff4-48291f47306a");

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

static const CDataEnumValue skEnvironmentRumble( // guesses
    NCOMPILE_TIME_CRC32::crc32guid("4825a36b-ff13-4fcf-be18-6cc33e900553"));
static const CDataEnumValue skLandRumble(NCOMPILE_TIME_CRC32::crc32guid("e136e2c3-c13c-4a88-939f-6c3433461623"));

static const CIncludeExcludeCollisionFilterMP1 skFluidFloorFilter(
    CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));
static const CIncludeExcludeCollisionFilterMP1 skNearPlaneFilter(
    CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_Player)));

static const CDataEnumValue skDamageRumble(NCOMPILE_TIME_CRC32::crc32guid("1c67f415-931d-49d0-be9d-d3026bfbb730"));
static const CIncludeExcludeCollisionFilterMP1 skCanSeeSolidOnly(CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid),
    CMaterialListMP1(kMT_ProjectilePassthrough, kMT_CameraPassthrough, kMT_Player, kMT_Character)));

// Without making its length one again.
static inline CUnitVector3f AsUnit(const CVector3f& v) { return CUnitVector3f(v.GetX(), v.GetY(), v.GetZ()); }

// Towards the target, a part of the way for each second.
static inline float Track(float current, float target, float dt) {
  return __builtin_fabsf(current - target) < 0.001f ? target : current + (target - current) * dt;
}

CPlayerMP1::CVisorSteamShip1::CVisorSteamShip1()
: mEffectId(uint(-1))
, mActive(false)
, x8_(0.f, 0.f, 0.f)
, mState(-1)
, x90_(0.f)
, x94_(0.f)
, x98_(0.f)
, x9c_(0)
, x9e_(0)
, xa0_(0)
, xa2_(0)
, xa4_(0)
, xa6_(0)
, xa8_(0) {}

CPlayerMP1::CVisorSteamShip1::~CVisorSteamShip1() {}

void CPlayerMP1::CVisorSteamShip1::Initialize(TUniqueId id, const SVisorSteamShip1Parameters& parameters,
                                              CHUDBillboardEffectMP1* effect) {
  mEffectId = id;
  mActive = false;
  x8_ = parameters.x14_;
  mCurrent = parameters;
  mTarget = parameters;
  mState = 0;
  x90_ = 0.f;
  x94_ = 0.f;
  x98_ = 0.f;
  if (effect != nullptr) {
    effect->SetRunIndefinitely(true);
    const CParticleVariablesDescription* const variables =
        effect->GetParticleGen()->mParticleVariables.GetDescription();
    if (variables != nullptr) {
      x9c_ = variables->GetReal32Handle(skSteamAmountVariable);
      x9e_ = variables->GetReal32Handle(skSteamTimeVariable);
      xa0_ = variables->GetReal32Handle(skSteamActiveVariable);
      xa2_ = variables->GetVector3Handle(skSteamVectorVariable1);
      xa4_ = variables->GetVector3Handle(skSteamVectorVariable2);
      xa6_ = variables->GetReal32Handle(skSteamScaleVariable);
      xa8_ = variables->GetColorHandle(skSteamColorVariable);
    }
  }
}

void CPlayerMP1::CVisorSteamShip1::Deactivate(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  logic.DeleteObjectRequest(mEffectId);
  mEffectId = TUniqueId(uint(-1));
  logic.GetVisorEffectManager()->SetManagedEffect(CVisorEffectManagerMP1::kME_SteamShip, TUniqueId(uint(-1)), mgr);
}

void CPlayerMP1::CVisorSteamShip1::Update(float dt, CStateManager& mgr) {
  if (mEffectId == TUniqueId(uint(-1))) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPlayerMP1* const player = logic.GetPlayer();
  CVisorEffectManagerMP1* const visorEffects = logic.GetVisorEffectManager();
  if (mActive && visorEffects->HasActiveManagedEffect(CVisorEffectManagerMP1::kME_Steam)) {
    mCurrent.x2c_ = 2.f;
    mCurrent.x38_ = 2.f;
    mActive = false;
    mState = 1;
  }

  if (mCurrent.x0_) {
    mCurrent.mColor = close_enough(mCurrent.mColor, mTarget.mColor, 0.001f)
                          ? mTarget.mColor
                          : CColor4f::Lerp(mCurrent.mColor, mTarget.mColor, dt);
  }
  mCurrent.x14_ = close_enough(mCurrent.x14_, mTarget.x14_, 0.001f) ? mTarget.x14_
                                                                    : CVector3f::Lerp(mCurrent.x14_, mTarget.x14_, dt);
  mCurrent.x20_ = Track(mCurrent.x20_, mTarget.x20_, dt);
  mCurrent.x24_ = Track(mCurrent.x24_, mTarget.x24_, dt);
  mCurrent.x28_ = Track(mCurrent.x28_, mTarget.x28_, dt);
  mCurrent.x2c_ = Track(mCurrent.x2c_, mTarget.x2c_, dt);
  mCurrent.x30_ = Track(mCurrent.x30_, mTarget.x30_, dt);
  mCurrent.x34_ = Track(mCurrent.x34_, mTarget.x34_, dt);
  mCurrent.x38_ = Track(mCurrent.x38_, mTarget.x38_, dt);

  if (mState == 0) {
    const float step = mCurrent.x28_ * dt;
    if (mActive || !(x90_ < 0.25f)) {
      x90_ += step;
      x98_ += mCurrent.x34_ * dt;
    } else {
      x90_ -= step;
      x98_ -= mCurrent.x34_ * dt;
    }
    x94_ += step;
  } else if (mState == 1) {
    x90_ -= mCurrent.x2c_ * dt;
    x94_ += mCurrent.x2c_ * dt;
    x98_ -= mCurrent.x38_ * dt;
  }
  x90_ = CMath::Clamp(0.f, x90_, 1.f);
  x98_ = CMath::Clamp(0.f, x98_, 1.f);
  if (!mActive && x90_ == 1.f) {
    mState = 1;
  }

  CPostFXManager* const postFx = mgr.SceneManager()->PostFXManager();
  float visorScale = 1.f;
  if (player->GetMorphballTransitionState() == kMS_Unmorphed && !logic.GetCameraManager()->IsInCinematicCamera()) {
    visorScale = CMath::FastMax(0.f, (mCurrent.x30_ - 1.f) * x98_ + 1.f);
  }
  postFx->BloomEffectManager().SetVisorEffectScale(visorScale);
  logic.mThermalColdScale2 += CMath::Clamp(0.f, x90_ * mCurrent.x20_, 1.f);

  if (CHUDBillboardEffectMP1* const effect = TCastToPtr< CHUDBillboardEffectMP1 >(logic.ObjectById(mEffectId))) {
    CParticleVariables& variables = effect->GetParticleGen()->mParticleVariables;
    if (variables.GetDescription() != nullptr) {
      if (CParticleVariablesDescription::IsHandleValidInternal(x9c_.mIdx)) {
        variables.BindReal32(x9c_, (mState != 0 ? 1.f - x90_ * 0.5f : x90_ * 0.5f) * 100.f);
      }
      if (CParticleVariablesDescription::IsHandleValidInternal(x9e_.mIdx)) {
        variables.BindReal32(x9e_, x94_);
      }
      if (CParticleVariablesDescription::IsHandleValidInternal(xa0_.mIdx)) {
        variables.BindReal32(xa0_, mActive ? 1.f : 0.f);
      }
      if (CParticleVariablesDescription::IsHandleValidInternal(xa2_.mIdx)) {
        variables.BindVector3(xa2_, mCurrent.x14_);
      }
      if (CParticleVariablesDescription::IsHandleValidInternal(xa4_.mIdx)) {
        variables.BindVector3(xa4_, x8_);
      }
      if (CParticleVariablesDescription::IsHandleValidInternal(xa6_.mIdx)) {
        variables.BindReal32(xa6_, mCurrent.x24_);
      }
      if (mCurrent.x0_ && CParticleVariablesDescription::IsHandleValidInternal(xa8_.mIdx)) {
        variables.BindColor(xa8_, CColor4f16::FromColor4f(mCurrent.mColor));
      }
    }
  }

  if (!mActive && x90_ == 0.f && x98_ == 0.f) {
    logic.DeleteObjectRequest(mEffectId);
    mEffectId = TUniqueId(uint(-1));
    postFx->BloomEffectManager().SetVisorEffectScale(1.f);
    logic.mThermalColdScale2 += 0.f;
    visorEffects->SetManagedEffect(CVisorEffectManagerMP1::kME_SteamShip, TUniqueId(uint(-1)), mgr);
  }
  mActive = false;
}

void CPlayerMP1::SetVisorSteamShip1(TUniqueId id, const SVisorSteamShip1Parameters& parameters, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CScriptSteamMP1* const steam = TCastToConstPtr< CScriptSteamMP1 >(logic.GetObjectById(id));
  if (steam != nullptr && steam->GetParticle().valid()) {
    const TUniqueId effectId = CHUDBillboardEffectMP1::CreateHUDBillboardEffect(
        mgr, *steam->GetParticle(), rstl::optional_object< TToken< CElectricDescription > >(),
        rstl::optional_object< TToken< CParticleElectric2Description > >(), skWhite,
        CHUDBillboardEffectMP1::kST_Unknown0);
    mVisorSteamShip1.Initialize(effectId, parameters,
                                TCastToPtr< CHUDBillboardEffectMP1 >(logic.ObjectById(effectId)));
    logic.GetVisorEffectManager()->SetManagedEffect(CVisorEffectManagerMP1::kME_SteamShip, effectId, mgr);
  }
}

CPlayerMP1::CVisorSteam::CVisorSteam(float targetAlpha, float alphaInDur, float alphaOutDur, const CObjectTag& txtr)
: mCurTargetAlpha(targetAlpha)
, mCurAlphaInDur(alphaInDur)
, mCurAlphaOutDur(alphaOutDur)
, mTexture(txtr)
, mNextTargetAlpha(0.f)
, mNextAlphaInDur(0.f)
, mNextAlphaOutDur(0.f)
, mNextTexture(CObjectTag::Invalid())
, mAlpha(0.f)
, mDelayTimer(0.f)
, mAffectsThermal(false) {}

static const float skDelayBeforeFade = 0.1f; // guess

void CPlayerMP1::CVisorSteam::Update(float dt) {
  if (mNextTexture.GetId() == CObjectId::Invalid()) {
    mCurTargetAlpha = 0.f;
  } else {
    mCurTargetAlpha = mNextTargetAlpha;
    mCurAlphaInDur = mNextAlphaInDur;
    mCurAlphaOutDur = mNextAlphaOutDur;
    mTexture = mNextTexture;
  }
  mNextTexture = CObjectTag::Invalid();
  if (close_enough(mAlpha, 0.f) && close_enough(mAlpha, mCurTargetAlpha)) {
    mTexture = CObjectTag::Invalid();
  } else if (mAlpha > mCurTargetAlpha) {
    if (mDelayTimer <= 0.f) {
      mAlpha -= dt / mCurAlphaOutDur;
      if (mAlpha < mCurTargetAlpha) {
        mAlpha = mCurTargetAlpha;
      }
    } else {
      mDelayTimer -= dt;
      if (mDelayTimer < 0.f) {
        mDelayTimer = 0.f;
      }
    }
  } else if (gpResourceStore->ObjectIsLive(mTexture)) {
    mAlpha += dt / mCurAlphaInDur;
    if (mAlpha > mCurTargetAlpha) {
      mAlpha = mCurTargetAlpha;
    }
    mDelayTimer = skDelayBeforeFade;
  }
}

void CPlayerMP1::CVisorSteam::SetSteam(float targetAlpha, float alphaInDur, float alphaOutDur, const CObjectTag& txtr,
                                       bool affectsThermal) {
  if (mNextTexture.GetId() == CObjectId::Invalid() || mNextTargetAlpha < targetAlpha) {
    mNextTargetAlpha = targetAlpha;
    mNextAlphaInDur = alphaInDur;
    mNextAlphaOutDur = alphaOutDur;
    mNextTexture = txtr;
  }
  mAffectsThermal = affectsThermal;
}

void CPlayerMP1::SetVisorSteam(float targetAlpha, float alphaInDur, float alphaOutDur, const CObjectTag& txtr,
                               bool affectsThermal) {
  mVisorSteam.SetSteam(targetAlpha, alphaInDur, alphaOutDur, txtr, affectsThermal);
}

// Water that runs down the visor when it comes out of a pool.
static inline void StartVisorRunoff(CStateManager& mgr,
                                    const rstl::optional_object< TLockedToken< CGenDescription > >& effect,
                                    CHUDBillboardEffectMP1::EScaleType scale) {
  CVisorEffectManagerMP1* const visorEffects = GameLogicMP1(mgr).GetVisorEffectManager();
  if (effect.valid() && !visorEffects->HasActiveManagedEffect(CVisorEffectManagerMP1::kME_WaterRunoff)) {
    const TUniqueId effectId = CHUDBillboardEffectMP1::CreateHUDBillboardEffect(
        mgr, *effect, rstl::optional_object< TToken< CElectricDescription > >(),
        rstl::optional_object< TToken< CParticleElectric2Description > >(), skWhite, scale);
    visorEffects->SetManagedEffect(CVisorEffectManagerMP1::kME_WaterRunoff, effectId, mgr);
  }
}

void CPlayerMP1::SetMorphBallState(EPlayerMorphBallStateMP1 state, CStateManager& mgr) {
  if (state != kMS_Morphed && mMorphBallState == kMS_Morphed) {
    x1075_2_ = mInWaterMovement;
  }
  mMorphBallState = state;
  mEnteredMorphBallState.Send(mgr, state);
  switch (mMorphBallState) {
  case kMS_Morphed:
  case kMS_Morphing:
    mMorphBall->SetMorphBallType(mgr);
    break;
  case kMS_Unmorphed: {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    if (x1075_2_ && !logic.GetCameraManager()->GetInsideFluid(mgr)) {
      if (const CScriptWaterMP1* const water =
              TCastToConstPtr< CScriptWaterMP1 >(logic.GetObjectById(InFluidId()))) {
        StartVisorRunoff(mgr, water->GetUnmorphVisorRunoffEffect(), CHUDBillboardEffectMP1::kST_Unknown0);
        DoSfxEffects(NMP1AudioUtils::CSfxManager::SfxStart(water->GetUnmorphVisorRunoffSfx(), *water->GetOwnerGOC(), 0x7f,
                                                           0x40, false, 0x7f, false, 0));
      }
    }
    break;
  }
  default:
    break;
  }
  SetDrawShadow(mMorphBallState == kMS_Morphing || mMorphBallState == kMS_Unmorphing);
}

void CPlayerMP1::SetSpawnedMorphBallState(EPlayerMorphBallStateMP1 state, CStateManager& mgr) {
  mSpawnedMorphBallState = state;
  SetCameraState(kCS_Spawned, mgr);
  if (mSpawnedMorphBallState == kMS_Morphed) {
    mMorphBall->UpdateEffects(mgr.TimeDilation()->GetTimeStep(), mgr);
  }
  if (mSpawnedMorphBallState != mMorphBallState) {
    CCameraManagerMP1* const cameras = GameLogicMP1(mgr).GetCameraManager();
    Stop(mgr);
    BreakOrbit(kOB_Respawn, mgr);
    if (mSpawnedMorphBallState == kMS_Morphed) {
      EnterMorphBallState(mgr);
      ResetBallCamera(mgr);
      cameras->ResetCameraHint(mgr);
      cameras->GetBallCamera()->Reset(CreateTransformFromMovementDirection(), mgr);
    } else if (mSpawnedMorphBallState == kMS_Unmorphed) {
      CVector3f offset(0.f, 0.f, 0.f);
      if (CanFailsafeLeaveMorphBallState(mgr, offset)) {
        SetTranslation(GetTranslation() + offset);
        LeaveMorphBallState(mgr, false);
        ForceGunOrientation(GetTransform(), mgr);
        DrawGun(mgr);
      }
    }
  }
}

void CPlayerMP1::SetCameraState(EPlayerCameraState state, CStateManager& mgr) {
  if (mCameraState == state) {
    return;
  }
  CCameraManagerMP1* const cameras = GameLogicMP1(mgr).GetCameraManager();
  mCameraState = state;
  switch (state) {
  case kCS_FirstPerson:
    cameras->SetCurrentCamera(cameras->GetFirstPersonCamera()->GetUniqueId());
    mMorphBall->SetBallLightActive(mgr, false);
    break;
  case kCS_Ball:
    cameras->SetCurrentCamera(cameras->GetBallCamera()->GetUniqueId());
    mMorphBall->SetBallLightActive(mgr, true);
    break;
  case kCS_Transitioning:
    cameras->SetCurrentCamera(cameras->GetBallCamera()->GetUniqueId());
    break;
  case kCS_Spawned: {
    const CCinematicCameraMP1* const camera =
        TCastToConstPtr< CCinematicCameraMP1 >(cameras->GetCurrentCinematicCamera(mgr));
    mMorphBall->SetBallLightActive(mgr, camera != nullptr && mMorphBallState == kMS_Morphed &&
                                            (camera->GetFlags() & CCinematicCameraMP1::kF_BallLight) != 0);
    break;
  }
  default:
    break;
  }
}

bool CPlayerMP1::CanFailsafeLeaveMorphBallState(CStateManager& mgr, CVector3f& pos) {
  if (CanLeaveMorphBallState(mgr, pos)) {
    return true;
  }
  const CIncludeCollisionFilter filter(CCollisionFilterList(0x8000));
  SetCollisionObject(mgr, mFirstPersonBox);
  const rstl::optional_object< CVector3f > offset = NPhysicsCollision::CalculateOffsetToSafeCollisionPoint(
      *mgr.PhysicsWorld(), GetPhysicsObjectId(), *mFirstPersonBox, GetTransform(), filter, 3.f);
  if (offset.valid()) {
    pos = *offset;
    return true;
  }
  pos = CVector3f(0.f, 0.f, 0.f);
  return false;
}

void CPlayerMP1::UpdateCinematicState(CStateManager& mgr) {
  CCameraManagerMP1* const cameras = GameLogicMP1(mgr).GetCameraManager();
  if (cameras->IsInCinematicCamera()) {
    if (mGrappleState != kGS_None) {
      BreakGrapple(kOB_Respawn, mgr);
    }
    if (mCameraState != kCS_Spawned) {
      mSpawnedMorphBallState = mMorphBallState == kMS_Unmorphing ? kMS_Unmorphed : mMorphBallState;
      if (mSpawnedMorphBallState == kMS_Morphing) {
        mSpawnedMorphBallState = kMS_Morphed;
      }
      SetCameraState(kCS_Spawned, mgr);
    }
  } else if (mCameraState == kCS_Spawned) {
    if (mSpawnedMorphBallState == mMorphBallState) {
      if (mSpawnedMorphBallState == kMS_Unmorphed) {
        SetCameraState(kCS_FirstPerson, mgr);
        if (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() != CPlayerStateMP1::kPV_Scan) {
          ForceGunOrientation(GetTransform(), mgr);
          DrawGun(mgr);
        }
      } else if (mSpawnedMorphBallState == kMS_Morphed) {
        SetCameraState(kCS_Ball, mgr);
      }
    } else {
      Stop(mgr);
      BreakOrbit(kOB_Respawn, mgr);
      if (mSpawnedMorphBallState == kMS_Morphed) {
        EnterMorphBallState(mgr);
        ResetBallCamera(mgr);
        cameras->ResetCameraHint(mgr);
        cameras->GetBallCamera()->Reset(CreateTransformFromMovementDirection(), mgr);
      } else if (mSpawnedMorphBallState == kMS_Unmorphed) {
        CVector3f offset(0.f, 0.f, 0.f);
        if (CanLeaveMorphBallState(mgr, offset)) {
          SetTranslation(GetTranslation() + offset);
          LeaveMorphBallState(mgr, false);
          SetCameraState(kCS_FirstPerson, mgr);
          ForceGunOrientation(GetTransform(), mgr);
          DrawGun(mgr);
        }
      }
    }
  }
}

bool CPlayerMP1::CanLeaveMorphBallState(CStateManager& mgr, CVector3f& pos) const {
  if (mMorphBall->IsProjectile() || !mLeaveMorphballAllowed ||
      ((mAttachedActor != kInvalidUniqueId || IsUnderBetaMetroidAttack(mgr)) && mMorphBallState == kMS_Morphed) ||
      !mCanLeaveMorphBall) {
    return false;
  }
  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  const CVector3f position = GetTranslation();
  const CAABox box(position + (mFpBounds.GetMinPoint() - CVector3f(1.f, 1.f, 1.f)),
                   position + (mFpBounds.GetMaxPoint() + CVector3f(1.f, 1.f, 1.f)));
  const CIncludeCollisionFilter filter(CCollisionFilterList(0x8000));
  NPhysicsTypes::CPhysicsNearList nearList;
  NPhysicsCollision::FindOverlap(world, box, GetPhysicsObjectId(), nearList);
  const CAABox& base = GetBaseBoundingBox();
  const CCollidableAABox collidable(kInvalidUniqueId, CCollisionMaterial::DefaultCollisionMaterial(),
                                    CAABox(position + base.GetMinPoint(), position + base.GetMaxPoint()));
  pos = CVector3f(0.f, 0.f, 0.f);
  for (int i = 0; i < 8; ++i) {
    if (!NPhysicsCollision::GetCollision_Boolean(world, collidable, CTransform4f::Translate(pos), nearList, filter)) {
      return true;
    }
    pos.SetY(pos.GetY() + 0.1f);
  }
  return false;
}

void CPlayerMP1::UpdateCameraState(CStateManager& mgr) { UpdateCinematicState(mgr); }

void CPlayerMP1::UpdateFreeLookState(const CFinalInput& input, float dt, CStateManager& mgr) {
  const bool grappling = NSharedPlayerControls::GetGunFollowsPointer(mgr) ? mGrappleState != kGS_None
                                                                          : mGrappleState >= kGS_Pull;
  if (!grappling && mOrbitState != kOS_ForcedOrbitObject && mMorphBallState == kMS_Unmorphed) {
    const CSharedAimingCursor& cursor = mAimingCursor.GetShared();
    mLookAnalogHeld =
        __builtin_fabsf(NSharedPlayerControls::GetAnalogInput(mgr, cursor, NControlCommands::kC_TurnLeft, input,
                                                              CCommandFrame::kFM_Filtered)) >= 0.1f ||
        __builtin_fabsf(NSharedPlayerControls::GetAnalogInput(mgr, cursor, NControlCommands::kC_TurnRight, input,
                                                              CCommandFrame::kFM_Filtered)) >= 0.1f ||
        __builtin_fabsf(NSharedPlayerControls::GetAnalogInput(mgr, cursor, NControlCommands::kC_LookUp, input,
                                                              CCommandFrame::kFM_Filtered)) >= 0.1f ||
        __builtin_fabsf(NSharedPlayerControls::GetAnalogInput(mgr, cursor, NControlCommands::kC_LookDown, input,
                                                              CCommandFrame::kFM_Filtered)) >= 0.1f ||
        __builtin_fabsf(NSharedPlayerControls::GetAnalogInput(mgr, cursor, NControlCommands::kC_LookPitch, input,
                                                              CCommandFrame::kFM_Filtered)) >= 0.01f ||
        __builtin_fabsf(NSharedPlayerControls::GetAnalogInput(mgr, cursor, NControlCommands::kC_LookYaw, input,
                                                              CCommandFrame::kFM_Filtered)) >= 0.01f;
    if (NSharedPlayerControls::GetGameCubeFreelookControl(mgr)) {
      UpdateFreeLookState_Classic(input, dt, mgr);
    } else if (NSharedPlayerControls::GetGyroFreelookControl(mgr)) {
      UpdateFreeLookState_Gyro(input, dt, mgr);
    } else {
      UpdateFreeLookState_Default(input, dt, mgr);
    }
  } else {
    mInFreeLook = false;
    mLookButtonHeld = false;
    mLookAnalogHeld = false;
    mVertFreeLookAngleVel = CRelAngle::FromRadians(0.f);
    mHorizFreeLookAngleVel = CRelAngle::FromRadians(0.f);
  }
  mShowCrosshairs = false;
}

// Makes the free look go on from the view's pitch now; it stays as it is when the view is straight up or down.
static inline void StartFromCameraPitch(CRelAngle& pitch, const CFirstPersonCameraMP1& camera) {
  const CVector3f forward = camera.GetTransform().GetColumn(2);
  CVector3f flat(forward.GetX(), 0.f, forward.GetZ());
  if (flat.IsNormalizable()) {
    flat.Normalize();
    pitch = CRelAngle::FromRadians(acosf(CMath::Clamp(-1.f, CVector3f::Dot(forward, flat), 1.f)));
    if (forward.GetY() < 0.f) {
      pitch = CRelAngle::FromRadians(-pitch.AsRadians());
    }
  }
}

void CPlayerMP1::UpdateFreeLookState_Classic(const CFinalInput&, float, CStateManager& mgr) {
  if (GetDigitalHeldInput(mgr, mgr.GetFinalInput(), NControlCommands::kC_FreeLook)) {
    if (!mLookButtonHeld) {
      mFreeLookYawAngle = CRelAngle::FromRadians(0.f);
      const CCameraManagerMP1& cameras = *GameLogicMP1(mgr).GetCameraManager();
      StartFromCameraPitch(mFreeLookPitchAngle, *cameras.GetFirstPersonCamera());
      if (cameras.GetFirstPersonCamera()->GetPitchId() != kInvalidUniqueId) {
        mFreeLookPitchAngle = CRelAngle::FromRadians(mFreeLookPitchAngle.AsRadians() -
                                                     cameras.GetFirstPersonCamera()->GetPitch());
      }
    }
    mInFreeLook = true;
    mLookButtonHeld = true;
    mAllowGunFidgets = false;
    x163c_ = 0.f;
  } else {
    mInFreeLook = false;
    mLookButtonHeld = false;
    mAllowGunFidgets = true;
    mVertFreeLookAngleVel = CRelAngle::FromRadians(0.f);
    mHorizFreeLookAngleVel = CRelAngle::FromRadians(0.f);
  }
}

void CPlayerMP1::UpdateFreeLookState_Gyro(const CFinalInput&, float, CStateManager& mgr) {
  if (GetDigitalHeldInput(mgr, mgr.GetFinalInput(), NControlCommands::kC_FreeLook)) {
    if (!mLookButtonHeld) {
      mFreeLookYawAngle = CRelAngle::FromRadians(0.f);
      const CCameraManagerMP1& cameras = *GameLogicMP1(mgr).GetCameraManager();
      StartFromCameraPitch(mFreeLookPitchAngle, *cameras.GetFirstPersonCamera());
      if (cameras.GetFirstPersonCamera()->GetPitchId() != kInvalidUniqueId) {
        mFreeLookPitchAngle = CRelAngle::FromRadians(mFreeLookPitchAngle.AsRadians() -
                                                     cameras.GetFirstPersonCamera()->GetPitch());
      }
    }
    mInFreeLook = true;
    mLookButtonHeld = true;
    mAllowGunFidgets = false;
    x163c_ = 0.f;
  } else {
    mInFreeLook = false;
    mLookButtonHeld = false;
    mAllowGunFidgets = true;
  }
}

void CPlayerMP1::UpdateFreeLookState_Default(const CFinalInput& input, float dt, CStateManager& mgr) {
  const CSharedAimingCursor& cursor = mAimingCursor.GetShared();
  const auto look = [&](NControlCommands::ECommand command) {
    return NSharedPlayerControls::GetAnalogInput(mgr, cursor, command, input, CCommandFrame::kFM_Filtered);
  };
  const bool movementPitch = NSharedPlayerControls::GetDoMovementAutoPitch(mgr);
  const bool jumpPitch = NSharedPlayerControls::GetDoJumpAutoPitch(mgr);
  mLookButtonHeld = false;
  if (!movementPitch && !jumpPitch) {
    mInFreeLook = true;
    mLookButtonHeld = false;
    mAllowGunFidgets = false;
    return;
  }

  if (movementPitch) {
    bool held = __builtin_fabsf(look(NControlCommands::kC_LookUp)) >= 0.3f ||
                __builtin_fabsf(look(NControlCommands::kC_LookDown)) >= 0.3f;
    if (mFreeLookGyroState.x0_ == 1) {
      held |= __builtin_fabsf(look(NControlCommands::kC_LookPitch)) >= 0.5f;
    }
    if (held) {
      mInFreeLook = true;
      x1640_ = false;
      mAllowGunFidgets = false;
      x163c_ = 0.f;
    } else {
      x163c_ += dt;
      mInFreeLook = !(x163c_ >= 1.f);
      mAllowGunFidgets = x163c_ >= 1.f;
      if (look(NControlCommands::kC_LookUp) >= 0.1f || look(NControlCommands::kC_LookDown) >= 0.1f) {
        mInFreeLook = true;
        mAllowGunFidgets = false;
      } else if (jumpPitch && mMovementState != NPlayer::kMS_OnGround &&
                 mJumpCameraTimer > gpTweakPlayer->GetJumpCameraPitchDownStart()) {
        mInFreeLook = false;
        mAllowGunFidgets = false;
      }
    }
  } else if (__builtin_fabsf(look(NControlCommands::kC_LookUp)) >= 0.1f ||
             __builtin_fabsf(look(NControlCommands::kC_LookDown)) >= 0.1f) {
    mInFreeLook = true;
    mAllowGunFidgets = false;
    if (__builtin_fabsf(look(NControlCommands::kC_LookUp)) >= 0.3f ||
        __builtin_fabsf(look(NControlCommands::kC_LookDown)) >= 0.3f) {
      x1640_ = false;
    }
  } else if ((mMovementState != NPlayer::kMS_OnGround &&
              mJumpCameraTimer > gpTweakPlayer->GetJumpCameraPitchDownStart()) ||
             x1640_) {
    mInFreeLook = false;
    mAllowGunFidgets = false;
  } else {
    mInFreeLook = true;
    mAllowGunFidgets = true;
  }
  if (jumpPitch && mMovementState != NPlayer::kMS_OnGround &&
      mJumpCameraTimer > gpTweakPlayer->GetJumpCameraPitchDownStart() && mInFreeLook) {
    PreventFallingCameraPitch();
  }
}

void CPlayerMP1::UpdateCameraTimers(const CStateManager& mgr, float dt, const CFinalInput& input) {
  if (GetDigitalPressedInput(mgr, input, NControlCommands::kC_JumpOrBoost)) {
    ++x43c_;
  }
  if (GetDigitalHeldInput(mgr, input, NControlCommands::kC_JumpOrBoost) && mJumpCameraTimer > 0.f &&
      !mCancelCameraPitch && x43c_ < 3) {
    mJumpCameraTimer += dt;
  }
  if (mFallCameraTimer > 0.f && !mCancelCameraPitch) {
    mFallCameraTimer += dt;
  }
}

bool CPlayerMP1::GroundCheckForOffGroundMoverCollider(const CPhysicsWorld& world,
                                                      const CPhysicsSimulationObject& object,
                                                      const CPhysicsState& state, const CPhysicsMotionState& from,
                                                      const CPhysicsMotionState& to,
                                                      const CCollisionInfoList& list) const {
  if (mMovementState == NPlayer::kMS_OnGround || mMorphBallState == kMS_Morphed) {
    return true;
  }
  if (mFallingTime > 0.4f) {
    CTransform4f xf = to.GetTargetTransform();
    const CAABox box = state.GetCollisionObject()->GetTransformedAABox(xf);
    CCollisionInfoList floors;
    const float bottom = xf.GetTranslation().GetY() - GetStepDownHeight();
    CVector3f position = xf.GetTranslation();
    position.SetY(CMath::FastMin(CMath::FastMax(bottom, from.GetTranslation().GetY()), position.GetY() - 0.002f));
    xf.SetTranslation(position);
    if (NPhysicsSimulationUtils::CheckCollision(world, object, xf, floors)) {
      bool onFloor = false;
      float highest = bottom - 0.002f;
      for (const CCollisionInfo& info : floors.GetInfos()) {
        const int impactCount = info.GetImpactCount();
        for (int i = 0; i < impactCount; ++i) {
          const CCollisionContact& contact =
              info.GetImpact(floors, i).GetOtherContact(object.GetId());
          CVector3f normal = contact.GetNormal();
          if (contact.HasX38()) {
            normal = contact.GetX38();
          }
          const CCollisionMaterial& material = contact.GetMaterial();
          const bool floor =
              (material.GetBehaviors() & 0x10) == 0 && NCollisionUtils::is_floor(material, AsUnit(normal));
          const bool stepFloor = (material.GetFilters() & 2) != 0 && NCollisionUtils::is_floor(material, AsUnit(normal));
          const int pointCount = contact.GetPointCount();
          for (int j = 0; j < pointCount; ++j) {
            const float y = contact.GetContactPoint(floors, j).GetY();
            if (y > highest && y <= box.GetMinPoint().GetY()) {
              onFloor = floor || stepFloor;
              highest = y;
            }
          }
        }
      }
      return onFloor;
    }
  }
  return false;
}

void CPlayerMP1::ImpactResponseForOffGroundMoverCollider(const CPhysicsWorld& world, const TPhysicsObjectId& id,
                                                         const CPhysicsState& state, const CTransform4f& xf,
                                                         const CCollisionInfoList& list, const CCollisionImpact& impact,
                                                         CVector3f& a, CVector3f& b, CVector3f& c) const {
  const CCollisionContact& contact = impact.GetOtherContact(id);
  const CUnitVector3f normal = contact.GetNormal();
  const TPhysicsObjectId otherId = contact.GetPhysicsObjectId();
  const CCollisionMaterial& material = contact.GetMaterial();
  const uint behaviors = material.GetBehaviors();
  const CCollidableObject::EObjectType type =
      world.GetPhysicsObjectById(otherId)->GetState().GetCollisionObject()->GetObjectType();
  bool upright = type == CCollidableObject::kOT_AABox;
  if (type == CCollidableObject::kOT_OBBox) {
    const CVector3f& up = CVector3f::skUpVector;
    upright = __builtin_fabsf(__builtin_fabsf(CVector3f::Dot(up, xf.GetColumn(1))) - 1.f) < 1e-5f ||
              __builtin_fabsf(__builtin_fabsf(CVector3f::Dot(up, xf.GetColumn(0))) - 1.f) < 1e-5f ||
              __builtin_fabsf(__builtin_fabsf(CVector3f::Dot(up, xf.GetColumn(2))) - 1.f) < 1e-5f;
  }
  // The flat top of a box that the player isn't on yet.
  if (upright && (behaviors & 0x100) == 0 && __builtin_fabsf(1.f - normal.GetY()) < 1e-5f &&
      (c.GetY() > 0.f || contact.GetCollisionPoint(list).GetY() >= xf.GetTranslation().GetY())) {
    return;
  }

  CVector3f surfaceNormal = normal;
  bool wallOnly = true;
  if (contact.HasX38()) {
    surfaceNormal = contact.GetX38();
    if (normal.GetY() > 0.866025f || surfaceNormal.GetY() > 0.866025f ||
        NCollisionUtils::is_ceiling_normal(normal) || NCollisionUtils::is_ceiling_normal(AsUnit(surfaceNormal))) {
      wallOnly = false;
    }
  }
  const CUnitVector3f surface = AsUnit(surfaceNormal);
  const bool floor = NCollisionUtils::is_floor(material, normal);
  if ((behaviors & 0x100) != 0 || !floor) {
    b += surface * (((behaviors & 0x100) != 0 ? 0.025f : 0.0025f) / world.GetScaledTimeStep()) * state.GetMass();
  }
  const CVector3f velocity = c;
  b += NPhysicsUtils::calculate_surface_momentumless_impulse(surface, b);
  const float friction = NPhysicsUtils::get_surface_friction(state, material, surface);
  const float restitution = NPhysicsUtils::get_surface_restitution(state, material, surface);
  CVector3f response =
      velocity + NPhysicsUtils::calculate_surface_collision_impulse_with_static(surface, c, restitution, friction);
  if (mMovementState == NPlayer::kMS_ApplyJump && mMorphBallState != kMS_Morphed) {
    if (NCollisionUtils::is_wall(material, normal) && surface.GetY() < -0.1f && response.GetY() > 0.f) {
      response.SetY(response.GetY() * 0.5f);
    }
    if (wallOnly) {
      float limit = 0.37f;
      float fallingLimit = 0.25f;
      float scale = 1.f;
      float factor = 1.f;
      float least = 0.f;
      if (CheckSubmerged() && !gpGameState->GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_GravitySuit)) {
        limit = 0.05f;
        fallingLimit = 0.01f;
        scale = 0.8f;
        factor = 35.f;
        least = 5.f;
      }
      const float slope = __builtin_fabsf(surface.GetY());
      if (slope > limit || (slope > fallingLimit && c.GetY() < 0.f)) {
        const float mass = state.GetMass();
        const float strength = rstl::max_val(least, factor * slope) + 1.f;
        a = CVector3f::skUpVector * (strength * (mass * GetGravity()));
        response *= scale;
      }
    }
  }
  c = response;
}

void CPlayerMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId id, CStateManager& mgr) {
  switch (msg) {
  case kSM_OnFloor: {
    x161c_3_ = true;
    const EPlayerMorphBallStateMP1 morphState = mMorphBallState;
    if (mMovementState == NPlayer::kMS_OnGround) {
      x448_ = 0.f;
    } else if ((morphState == kMS_Unmorphing || morphState == kMS_Unmorphed) && mFallingTime > 0.3f) {
      if (mMovementState != NPlayer::kMS_Falling) {
        const float hardLanding = FastSqrtF(gpTweakPlayer->GetNormalGravAccel() * -2.f * 30.f);
        const float volume =
            CMath::FastMin(CMath::FastMax(95.f, mLastVelocity.GetY() * -1.6f + 95.f), 127.f);
        CObjectId sound = CObjectId::Invalid();
        if (!(hardLanding > -mLastVelocity.GetY())) {
          sound = GetMaterialSoundUnderPlayer(mgr, kHeavyLandSounds, CObjectId::Invalid());
          PlayVocalSound(NMP1AudioSounds::SFXsam_b_voxland_02_oneshot, 0x7f, 5);
          mDamageAmt = 0.f;
          mPrevDamageAmt = 10.f;
          mDamageLocation = GetTranslation();
          mWasDamaged = true;
          GameLogicMP1(mgr).GetCameraManager()->AddCameraShaker(
              mgr, CCameraShakeDataMP1::HardBothAxesShake(0.3f, 1.25f), false, true);
          StartControlLostState();
        } else {
          sound = GetMaterialSoundUnderPlayer(mgr, kLandSounds, CObjectId::Invalid());
        }
        DoSfxEffects(NMP1AudioUtils::CSfxManager::SfxStart(sound, *GetOwnerGOC(), short(int(volume)), 0x40, true, 0x7f,
                                                           false, 0));
        const float rumble = mLastVelocity.GetY() * -0.0090909091f;
        if (rumble > 0.f) {
          mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, skLandRumble,
                                                 CMath::Clamp(-0.8f, rumble, 0.8f));
        }
        x444_ = 0.f;
        if (morphState != kMS_Unmorphing) {
          x448_ = 0.f;
        }
      }
      if (mJumpCameraTimer > gpTweakPlayer->GetJumpCameraPitchDownStart()) {
        const CTransform4f& camera = GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera()->GetTransform();
        x1640_ = CVector3f::Dot(camera.GetColumn(2), CVector3f::skUpVector) < 0.f;
      }
    } else if (morphState != kMS_Unmorphing && morphState != kMS_Unmorphed) {
      if (mLastVelocity.GetY() < -40.f && !mMorphBall->GetIsInHalfPipeMode() &&
          mMovementState == NPlayer::kMS_ApplyJump && mFallingTime > 0.75f) {
        SetCoefficientOfRestitutionModifier(0.2f);
      }
      mMorphBall->Land(mgr);
      if (mLastVelocity.GetY() < -5.f) {
        mgr.RumbleManagers()->QueueRumbleEvent(
            mgr, CRumbleManager::kRET_Default, skLandRumble,
            CMath::Clamp(-0.8f, mLastVelocity.GetY() * -0.0090909091f * 0.5f, 0.8f));
        x444_ = 0.f;
        x448_ = 0.f;
      }
      if (mLastVelocity.GetY() < -30.f) {
        mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, skLandRumble,
                                               CMath::Clamp(-0.8f, mLastVelocity.GetY() * -0.0090909091f, 0.8f));
        x444_ = 0.f;
        x448_ = 0.f;
      }
    }
    mFallingTime = 0.f;
    SetMoveState(NPlayer::kMS_OnGround, mgr);
    if (mRidingPlatform == kInvalidUniqueId) {
      mBallJumpFromPlatform = false;
      mBallJumpPlatform = kInvalidUniqueId;
    }
    break;
  }
  case kSM_Falling:
    if (mMorphBallState != kMS_Morphed) {
      SetMoveState(NPlayer::kMS_Falling, mgr);
    } else if (mMorphBall->GetSpiderBallState() != CMorphBallMP1::kSBS_Active &&
               mMovementState == NPlayer::kMS_OnGround) {
      SetMoveState(NPlayer::kMS_FallingMorphed, mgr);
    }
    break;
  case kSM_LandOnNotFloor:
    if (mMorphBallState == kMS_Morphed && mMorphBall->GetSpiderBallState() == CMorphBallMP1::kSBS_Active &&
        mMovementState != NPlayer::kMS_ApplyJump) {
      SetMoveState(NPlayer::kMS_ApplyJump, mgr);
    }
    break;
  case kSM_OnIceSurface:
    mSurfaceRestraint = kSR_Ice;
    break;
  case kSM_OnMudSlowSurface:
    mSurfaceRestraint = kSR_Organic;
    break;
  case kSM_OnNormalSurface:
    mSurfaceRestraint = kSR_Normal;
    break;
  case kSM_InSnakeWeed:
    mSurfaceRestraint = kSR_Shrubbery;
    break;
  case kSM_AddSplashInhabitant: {
    SetInFluid(true, id);
    UpdateSubmerged(mgr);
    const float reach = GetEyeHeight() * 0.5f;
    if (!GameLogicMP1(mgr)
             .RayStaticIntersection(GetTranslation(), CVector3f::skDownVector, reach, skFluidFloorFilter)
             .IsValid()) {
      SetVelocityWR(mgr, GetVelocityWR(mgr) * 0.095f);
      SetMomentumWR(mgr, GetMomentumWR(mgr) * 0.095f);
    }
    break;
  }
  case kSM_UpdateSplashInhabitant: {
    UpdateSubmerged(mgr);
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    if (CheckSubmerged() && !logic.GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_GravitySuit)) {
      if (const CScriptWaterMP1* const water =
              TCastToConstPtr< CScriptWaterMP1 >(logic.GetObjectById(InFluidId()))) {
        switch (water->FluidPlane().GetFluidType()) {
        case CFluidPlaneMP1::kFT_NormalWater:
        case CFluidPlaneMP1::kFT_PoisonWater:
          mOutOfWaterTicks = 0;
          break;
        case CFluidPlaneMP1::kFT_Lava:
        case CFluidPlaneMP1::kFT_ThickLava:
          mSurfaceRestraint = kSR_Lava;
          break;
        case CFluidPlaneMP1::kFT_PhazonFluid:
          mSurfaceRestraint = kSR_Phazon;
          break;
        default:
          break;
        }
      }
    }
    mSplashUpdated = true;
    break;
  }
  case kSM_RemoveSplashInhabitant:
    SetInFluid(false, id);
    UpdateSubmerged(mgr);
    break;
  case kSM_ProjectileCollide:
    mOrbitPreventionTimer = gpTweakPlayer->GetOrbitPreventionTime();
    BreakOrbit(kOB_ProjectileCollide, mgr);
    break;
  case kSM_AddPlatformRider:
    mRidingPlatform = id;
    break;
  case kSM_Damage: {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    if (const CEnergyProjectileMP1* const projectile =
            TCastToConstPtr< CEnergyProjectileMP1 >(logic.GetObjectById(id))) {
      if (projectile->HasAttrib(CWeaponMP1::kPA_StaticInterference)) {
        logic.PlayerState()->StaticInterference().AddSource(GetUniqueId(), 0.3f,
                                                            projectile->GetInterferenceDuration());
      }
    }
    break;
  }
  case kSM_Registered:
    SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid),
                                                                  CMaterialListMP1(kMT_Debris)));
    break;
  case kSM_Deleted:
    GameLogicMP1(mgr).PlayerState()->ResetVisor(CPlayerStateMP1::kPV_Combat);
    mTransitionModels.clear();
    if (mEnvironmentalRumble) {
      mEnvironmentalRumble = false;
      mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Stopped, skEnvironmentRumble, 1.f);
    }
    if (mFrozenPerformanceHint.get() != nullptr) {
      mgr.GameData()->PerformanceHintManager().RemovePerformanceHint(*mFrozenPerformanceHint);
    }
    break;
  default:
    break;
  }
  mGun->AcceptScriptMsg(msg, id, mgr);
  mMorphBall->AcceptScriptMsg(msg, id, mgr);
  CPhysicsActorMP1::AcceptScriptMsg(msg, id, mgr);
  if (msg == kSM_InitializedInArea) {
    SetInertiaTensorScalar(mgr, GetMass(mgr));
  }
}

void CPlayerMP1::StartControlLostState() {
  mControlsFrozen = true;
  mControlsFrozenTimeout = 0.75f;
}

void CPlayerMP1::OnAreaIdChanged(CStateManager& mgr, TAreaId area) {
  CPhysicsActorMP1::OnAreaIdChanged(mgr, area);
  mGun->SetCurrentAreaId(mgr, area);
  mBallTransitionBeamModel->SetCurrentAreaId(mgr, area);
  mMorphBall->SetCurrentAreaId(mgr, area);
  for (rstl::auto_ptr< CModelDataMP1 >& model : mTransitionModels) {
    model->SetCurrentAreaId(mgr, area);
  }
}

void CPlayerMP1::PreThink(float dt, CStateManager& mgr) {
  mWasDamaged = false;
  mDamageAmt = 0.f;
  mPrevDamageAmt = 0.f;
  mDamageLocation = CVector3f(0.f, 0.f, 0.f);
  x16e2_ = x16e1_;
  x16e1_ = false;
  UpdateEnvironmentalDamageRumble(mgr);
  mPreThinkDt = dt;
  // Falling out of the world.
  if (x448_ > 10.f) {
    const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetArea(GetAreaId());
    if (area.get() != nullptr) {
      const float lowest = area->GetStaticCollisionBounds().GetMinPoint().GetY() + -1000.f;
      if (GetTranslation().GetY() < lowest) {
        GameLogicMP1(mgr).PlayerState()->Kill(mgr);
      }
    }
  }
}

void CPlayerMP1::UpdateEnvironmentalDamageRumble(CStateManager& mgr) {
  const bool rumbling = mEnvironmentalRumble;
  mEnvironmentalRumble = x1120_ > 0.65f || mSustainedDamageCount > 0 || x16e2_;
  if (rumbling != mEnvironmentalRumble) {
    mgr.RumbleManagers()->QueueRumbleEvent(
        mgr, mEnvironmentalRumble ? CRumbleManager::kRET_Default : CRumbleManager::kRET_Stopped, skEnvironmentRumble,
        1.f);
  }
}

// Keeps the eye out of the water's surface.
void CPlayerMP1::AdjustEyeOffset(CStateManager& mgr) {
  const CScriptWaterMP1* const water =
      TCastToConstPtr< CScriptWaterMP1 >(GameLogicMP1(mgr).GetObjectById(InFluidId()));
  if (water == nullptr) {
    return;
  }
  const CAABox bounds = water->GetTriggerBoundsWR();
  const float surface = bounds.GetMaxPoint().GetY();
  const float eye = GetEyePosition().GetY() - mEyeOffset;
  const float above = eye - surface;
  float away;
  if (eye >= surface && above <= 0.25f) {
    away = 0.25f;
  } else if (eye < surface && above >= -0.25f) {
    away = -0.25f;
  } else {
    return;
  }
  SetEyeOffset(surface + mEyeOffset + away - eye);
}

void CPlayerMP1::Think(float dt, CStateManager& mgr) {
  UpdateStepUpSmoothing(mgr, dt);
  AdjustEyeOffset(mgr);
  TestNearPlaneCollision(mgr);
  UpdateSustainedDamage(dt, mgr);
  UpdatePhazonDamage(dt, mgr);
  UpdateFreeLook(dt, mgr);
  UpdatePlayerHints(mgr);
  if (mOutOfWaterTicks < 2) {
    ++mOutOfWaterTicks;
  }
  x1075_0_ = mInWaterMovement;
  mInWaterMovement = mSplashUpdated;
  mSplashUpdated = false;
  UpdateBombJumpStuff(mgr);
  if (mStartingJumpTimeout > 0.f) {
    mStartingJumpTimeout -= dt;
    if (mStartingJumpTimeout <= 0.f) {
      SetMoveState(NPlayer::kMS_ApplyJump, mgr);
    }
  }
  if (x444_ > 0.f) {
    x444_ += dt;
  }
  if (x448_ > 0.f) {
    x448_ += dt;
  }
  if (mSamusVoiceTimeout > 0.f) {
    mSamusVoiceTimeout -= dt;
  }
  if (mSjTimer > 0.f) {
    mSjTimer -= dt;
  }
  mFallingTime += dt;
  if (mFallingTime > 0.4f && mMovementState == NPlayer::kMS_FallingMorphed) {
    SetMoveState(NPlayer::kMS_ApplyJump, mgr);
  }
  if (mImmuneTimer > 0.f) {
    mImmuneTimer -= dt;
  }
  Update(dt, mgr);
  UpdateTransitionFilter(dt, mgr);
  CalculatePlayerMovementDirection(dt);
  UpdatePlayerControlDirection(dt, mgr);
  UpdateSurfaceNormal(mgr);

  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mMorphBallState == kMS_Unmorphed && mCamSubmerged && !logic.GetCameraManager()->GetInsideFluid(mgr)) {
    if (const CScriptWaterMP1* const water =
            TCastToConstPtr< CScriptWaterMP1 >(logic.GetObjectById(InFluidId()))) {
      StartVisorRunoff(mgr, water->GetVisorRunoffEffect(), CHUDBillboardEffectMP1::kST_Unknown1);
      DoSfxEffects(NMP1AudioUtils::CSfxManager::SfxStart(water->GetVisorRunoffSfx(), *water->GetOwnerGOC(), 0x7f, 0x40,
                                                         false, 0x7f, false, 0));
    }
  }
  mCamSubmerged = logic.GetCameraManager()->GetInsideFluid(mgr);

  if (mMorphBallState != kMS_Morphed && (__builtin_fabsf(GetTransform().GetColumn(0).GetY()) > 1.1920929e-07f ||
                                         __builtin_fabsf(GetTransform().GetColumn(2).GetY()) > 1.1920929e-07f)) {
    const CVector3f position = GetTranslation();
    const CVector3f forward = GetTransform().GetColumn(2);
    const CVector3f flat(forward.GetX(), 0.f, forward.GetZ());
    if (flat.IsNormalizable()) {
      SetTransform(CTransform4f::LookAt(CVector3f::skZeroVector, CUnitVector3f(flat.AsNormalized()),
                                        CVector3f::skUpVector, 1.9073486e-06f));
    } else {
      SetTransform(CTransform4f::skIdentity);
    }
    SetTranslation(position);
  }
  mLastVelocity = GetVelocityWR(mgr);

  bool visible = true;
  if (mCameraState == kCS_Spawned) {
    const CCinematicCameraMP1* const camera =
        TCastToConstPtr< CCinematicCameraMP1 >(logic.GetCameraManager()->GetCurrentCinematicCamera(mgr));
    visible = camera != nullptr && mMorphBallState == kMS_Morphed &&
              (camera->GetFlags() & CCinematicCameraMP1::kF_BallLight) != 0;
  }
  SetEnableRender(visible && mCameraState != kCS_FirstPerson);
}

// How far the camera must stay back for the floor not to be cut open when looking down.
void CPlayerMP1::TestNearPlaneCollision(const CStateManager& mgr) {
  mNearPlaneOffset = 0.f;
  if (mFreeLookPitchAngle.AsDegrees() < 31.f) {
    return;
  }
  const CCameraManagerMP1& cameras = *GameLogicMP1(mgr).GetCameraManager();
  if (!cameras.IsInFPCamera()) {
    return;
  }
  const CVector3f eye = GetEyePosition() - mEyeOffset * CVector3f::skUpVector;
  const CFirstPersonCameraMP1& camera = *cameras.GetFirstPersonCamera();
  const SProjectionState projection =
      SProjectionState::BuildPerspective(CAbsAngle::FromDegrees(camera.GetFov()), camera.GetAspectRatio(),
                                         camera.GetNearClipDistance(), camera.GetFarClipDistance());
  const float radius = CVector3f(projection.mRight, projection.mTop, projection.mNear).Magnitude();
  const float height = eye.GetY() + radius - (GetTranslation().GetY() + mFpBounds.GetMaxPoint().GetY());
  const CSphere sphere(eye - height * CVector3f::skUpVector, radius);
  CVector3f direction = eye - sphere.GetCenter();
  float distance = direction.NormalizeWithMagnitude();
  CCollisionInfoList list;
  if (NPhysicsCollision::GetSweptCollision(*mgr.PhysicsWorld(), sphere, skNearPlaneFilter, AsUnit(direction), distance,
                                           list) != NCollisionRayCast::kRR_Miss) {
    mNearPlaneOffset = height * -(1.f - NBlendUtils::LinearInterpolant(0.f, distance, height));
  }
}

void CPlayerMP1::UpdateSustainedDamage(float dt, CStateManager& mgr) {
  mDamageLoopSfxDelayTicks = rstl::min_val(mDamageLoopSfxDelayTicks, 1) + 1;
  if (mSustainedDamageCount == 0) {
    return;
  }
  if (mSustainedDamageTime == 0.f) {
    GameLogicMP1(mgr).GetCameraManager()->AddCameraShaker(mgr, CCameraShakeDataMP1::SoftBothAxesShake(1.f, 0.075f),
                                                          false, false);
  }
  mSustainedDamageTime = mSustainedDamageTime + dt > 2.f ? 0.f : mSustainedDamageTime + dt;
}

namespace {
// What hurts by touching it, unless it is marked as harmless.
class CPhazonCollisionFilter : public ICollisionFilter {
public:
  bool Passes(const CCollidableObject&, const CCollisionMaterial& material) const override {
    return material.GetMaterialType() == NCollisionMaterial::kMT_Phazon && (material.GetFilterList().GetValue() & 4) == 0;
  }
  bool SurfaceCollisionPasses(const CCollidableObject&, const CCollisionMaterial& material,
                              const CUnitVector3f&) const override {
    return material.GetMaterialType() == NCollisionMaterial::kMT_Phazon && (material.GetFilterList().GetValue() & 4) == 0;
  }
  void PutTo(COutputStream&) const override {}
};
} // namespace

// Around Samus the distance to phazon is tried with a different radius each frame; the damage meter rises
// on contact, and hovers at a level that depends on the distance when it is only near.
void CPlayerMP1::UpdatePhazonDamage(float dt, CStateManager& mgr) {
  static const float skNearRadii[7] = {5.5f, 6.25f, 7.f, 7.75f, 8.5f, 9.25f, 10.f};
  static const float skNearLevels[7] = {0.9f, 0.7875f, 0.675f, 0.5625f, 0.45f, 0.3375f, 0.225f};

  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const TAreaId areaId = GetAreaId();
  const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetArea(areaId);
  if (areaId == kInvalidAreaUniqueId || !area->IsFullyLoaded()) {
    return;
  }
  const rstl::ncrc_ptr< CAreaGameLogicMP1 > areaLogic = logic.AreaGameLogic(GetAreaId());
  const CScriptAreaAttributesMP1* const attributes = areaLogic->GetAreaAttributes();
  const CScriptAreaAttributesMP1::EPhazonDamageType type =
      attributes != nullptr ? attributes->GetPhazonType() : CScriptAreaAttributesMP1::kPDT_None;

  bool isNear = false;
  bool touching = false;
  bool orange = type == CScriptAreaAttributesMP1::kPDT_Orange;
  if (orange || (!logic.GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_PhazonSuit) &&
                 type == CScriptAreaAttributesMP1::kPDT_Blue)) {
    mPhazonDamageIndex = (mPhazonDamageIndex + 1) % 7;
    const CPhazonCollisionFilter filter;
    const CMaterialListMP1 material(kMT_Solid, kMT_Player);
    if (mMorphBallState == kMS_Morphed) {
      const CCollidableSphereMP1 sphere(
          CSphere(GetTranslation() + mMorphBall->GetBallRadius() * CVector3f::skUpVector, 2.9f), material);
      touching = NPhysicsCollision::GetCollisionWithWorld_Boolean(*mgr.PhysicsWorld(), sphere.GetSphere(), filter);
    } else {
      const float radius = skNearRadii[mPhazonDamageIndex];
      const CCollidableSphereMP1 nearSphere(
          CSphere(GetCollisionPrimitive()->GetTransformedAABox(GetTransform()).GetCenterPoint(), radius), material);
      isNear = NPhysicsCollision::GetCollisionWithWorld_Boolean(*mgr.PhysicsWorld(), nearSphere.GetSphere(), filter);
      if (isNear) {
        mPhazonDamageHistory[mPhazonDamageIndex] = 7;
        const CCollidableSphereMP1 sphere(
            CSphere(GetCollisionPrimitive()->GetTransformedAABox(GetTransform()).GetCenterPoint(), 4.25f), material);
        touching = NPhysicsCollision::GetCollisionWithWorld_Boolean(*mgr.PhysicsWorld(), sphere.GetSphere(), filter);
      }
    }
  } else {
    for (int i = 0; i < 7; ++i) {
      mPhazonDamageHistory[i] = 0;
    }
    mPhazonDamageIndex = 0;
  }

  int nearest = 0;
  for (int i = 0; i < 7; ++i) {
    if (mPhazonDamageHistory[i] != 0) {
      nearest = i;
      isNear = true;
      break;
    }
  }
  for (int i = 0; i < 7; ++i) {
    if (mPhazonDamageHistory[i] != 0) {
      --mPhazonDamageHistory[i];
    }
  }

  if (touching) {
    x1120_ = CMath::NeonMin(x1120_ + dt, 3.f);
    if (x1120_ > 0.65f) {
      float damage = (x1120_ - 0.65f) / 3.f * 60.f * dt;
      if (mPhazonDamageHack) {
        float multiplier = 1.f;
        if (gpGameState->GetDamageMultiplier() > 0.f) {
          multiplier = gpGameState->GetDamageMultiplier();
        }
        damage *= 7.6f / multiplier;
      }
      const CDamageInfoMP1 info(CWeaponModeMP1(orange ? kWT_OrangePhazon : kWT_Phazon), damage, 0.f, 0.f,
                                CObjectId::Invalid(), 1.f, CDataEnumValue::Invalid(), true);
      logic.ApplyDamage(mgr, kInvalidUniqueId, GetUniqueId(), kInvalidUniqueId, info,
                        NStateManagerLogicDefaults::default_damage_filter(),
                        NStateManagerLogicDefaults::default_knockback_dir(), rstl::optional_object< CVector3f >(),
                        false);
    }
  } else if (isNear) {
    const float level = CMath::NeonMin(x1120_, 0.65f);
    const float target = skNearLevels[nearest] * 0.65f;
    const float step = target - level >= 0.f ? dt : -dt;
    x1120_ = __builtin_fabsf(target - level) < dt ? target : level + step;
  } else {
    x1120_ = CMath::NeonMax(CMath::NeonMin(x1120_ - dt, 0.65f), 0.f);
  }
  UpdateEnvironmentalDamageRumble(mgr);
  x1124_ = __builtin_fminf(x1120_ / 0.65f, 1.f);
}

void CPlayerMP1::UpdateFreeLook(float dt, const CStateManager& mgr) {
  if ((!x1610_0_ || mOrbitState == kOS_Grapple) && !(mFrozenTimeout > 0.f) &&
      !GameLogicMP1(mgr).GetCameraManager()->IsInCinematicCamera()) {
    const float speed = NSharedPlayerControls::GetFreeLookSpeed(mgr, gpTweakPlayer->GetFreeLookSpeed());
    if (NSharedPlayerControls::GetGameCubeFreelookControl(mgr)) {
      UpdateFreeLook_Classic(mFreeLookPitchAngle, x1630_, mVertFreeLookAngleVel, speed,
                             gpTweakPlayer->GetFreeLookSnapSpeed(), dt);
    } else if (NSharedPlayerControls::GetGyroFreelookControl(mgr)) {
      NSharedPlayerControls::UpdateLookUp_Gyro(mFreeLookPitchAngle, mVertFreeLookAngleVel);
    } else {
      NSharedPlayerControls::UpdateLookUp(mgr, mFreeLookPitchAngle, x1630_, mVertFreeLookAngleVel, speed, dt);
    }
    mFreeLookYawAngle = CRelAngle::FromRadians(0.f);
  } else {
    NSharedPlayerControls::UpdateDisabledLookUp(x1630_, mFreeLookPitchAngle, mVertFreeLookAngleVel);
  }
}

void CPlayerMP1::SetFrozenState(CStateManager& mgr, const SPlayerFrozenStateDataShip1& data,
                                const CObjectId& requester) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetCameraManager()->IsInCinematicCamera() || mFrozenTimeout > 0.f) {
    return;
  }
  const CSystemStateMP1& systemState = gpGameState->GetSystemState();
  if (mMorphBallState == kMS_Unmorphed ? systemState.AreFreezeInstructionsStillEnabledFirstPerson()
                                       : systemState.AreFreezeInstructionsStillEnabledMorphBall()) {
    const char* const memo = mMorphBallState == kMS_Morphed || mMorphBallState == kMS_Morphing
                                 ? "[0552A456]_FrozenPlayerMorphBall"
                                 : "[0552A456]_FrozenPlayerFirstPerson";
    CSamusHudMP1::DisplayHudMemo(CStringTableMPT::GetString(memo), memo, CHUDMemoParmsMP1(5.f, true));
  }
  mFrozenTimeout = gpTweakPlayer->GetFrozenTimeout() + mFrozenTimeoutBias;
  mIceBreakJumps = -mAdditionalIceBreakJumps;
  Stop(mgr);
  ClearForcesAndTorques(mgr);
  if (mGrappleState == kGS_None) {
    BreakOrbit(kOB_Freeze, mgr);
  } else {
    BreakGrapple(kOB_Freeze, mgr);
  }
  AddMaterial(kMT_Immovable, mgr);
  mFrozenData = data;
  mFrozenRequester = requester;
  mVertFreeLookAngleVel = mFreeLookPitchAngle;
  CreateFrozenVFXShip1(mgr);
  if (mMorphBallState == kMS_Unmorphed) {
    mgr.GameData()->PerformanceHintManager().AddPerformanceHint(*mFrozenPerformanceHint);
  }
  DoSfxEffects(NMP1AudioUtils::CSfxManager::SfxStart(mFrozenData.x20_, *GetOwnerGOC(), mFrozenRequester, 0x7f, 0x40,
                                                     false, 0x7f, false, 0));
  CancelControlLostState();
  mFrozenStateChanged.Send(mgr, true);
}

bool CPlayerMP1::GetFrozenState() const { return mFrozenTimeout > 0.f; }

void CPlayerMP1::CreateFrozenVFXShip1(CStateManager& mgr) {
  if (mFrozenEffectId != TUniqueId(uint(-1))) {
    ClearFrozenVFXShip1(mgr);
  }
  if (mFrozenData.x10_ != CObjectId::Invalid()) {
    mFrozenEffectId = CHUDBillboardEffectMP1::CreateHUDBillboardEffect(
        mgr, NParticleUtilsMP1::build_unlocked_gen_description(mFrozenData.x10_, mFrozenRequester),
        rstl::optional_object< TToken< CElectricDescription > >(),
        rstl::optional_object< TToken< CParticleElectric2Description > >(), skWhite,
        CHUDBillboardEffectMP1::kST_Unknown0);
    PushFrozenVFXShip1Variables(mgr);
  }
}

void CPlayerMP1::CancelControlLostState() {
  mControlsFrozen = false;
  mControlsFrozenTimeout = 0.f;
}

void CPlayerMP1::BreakFrozenState(CStateManager& mgr) {
  if (!(mFrozenTimeout > 0.f)) {
    return;
  }
  mFrozenTimeout = 0.f;
  mIceBreakJumps = 0;
  Stop(mgr);
  ClearForcesAndTorques(mgr);
  RemoveMaterial(kMT_Immovable, mgr);
  if (!GameLogicMP1(mgr).GetCameraManager()->IsInCinematicCamera() && mFrozenData.x30_ != CObjectId::Invalid()) {
    CHUDBillboardEffectMP1::CreateHUDBillboardEffect(
        mgr, NParticleUtilsMP1::build_unlocked_gen_description(mFrozenData.x30_, mFrozenRequester),
        rstl::optional_object< TToken< CElectricDescription > >(),
        rstl::optional_object< TToken< CParticleElectric2Description > >(), skWhite,
        CHUDBillboardEffectMP1::kST_Unknown1);
    if (!mFrozenSfx.IsValid() || !mFrozenSfx.IsPlaying()) {
      mFrozenSfx = NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXtha_b_samcrack_02_oneshot, *GetOwnerGOC(),
                                                         0x7f, 0x40, false, 0x7f, false, 0);
      DoSfxEffects(mFrozenSfx);
    }
  }
  mMorphBall->ResetMorphBallIceBreak(mgr);
  mgr.GameData()->PerformanceHintManager().RemovePerformanceHint(*mFrozenPerformanceHint);
  mFrozenStateChanged.Send(mgr, false);
}

void CPlayerMP1::UpdateFrozenState(const CFinalInput& input, CStateManager& mgr) {
  if (!GetFrozenState()) {
    if (mFrozenEffectId != TUniqueId(uint(-1))) {
      TickFrozenVFXShip1(mgr, input.GetDeltaTime());
    }
    return;
  }
  const float timeout = mFrozenTimeout - input.GetDeltaTime();
  if (!(timeout > 0.f)) {
    BreakFrozenState(mgr);
    return;
  }
  mFrozenTimeout = timeout;
  if (mMovementState == NPlayer::kMS_OnGround || mMovementState == NPlayer::kMS_FallingMorphed) {
    Stop(mgr);
    ClearForcesAndTorques(mgr);
  }
  TickFrozenVFXShip1(mgr, input.GetDeltaTime());
  switch (mMorphBallState) {
  case kMS_Unmorphed:
  case kMS_Morphing:
  case kMS_Unmorphing:
    if (GetDigitalPressedInput(mgr, input, NControlCommands::kC_JumpOrBoost)) {
      DoSfxEffects(NMP1AudioUtils::CSfxManager::SfxStart(mIceBreakJumps == 0
                                                             ? NMP1AudioSounds::SFXtha_b_samcrack_01_oneshot
                                                             : NMP1AudioSounds::SFXtha_b_samcrack_00_oneshot,
                                                         *GetOwnerGOC(), 0x7f, 0x40, false, 0x7f, false, 0));
      if (mIceBreakJumps++ >= gpTweakPlayer->GetIceBreakJumpCount()) {
        gpGameState->SystemState().IncNumFreezeInstructionsPrintedFirstPerson();
        CSamusHudMP1::ClearHudMemo();
        BreakFrozenState(mgr);
      }
    }
    break;
  case kMS_Morphed:
    mGun->ProcessInput(input, mgr);
    break;
  default:
    break;
  }
}

void CPlayerMP1::TickFrozenVFXShip1(CStateManager& mgr, float dt) {
  const float timeout = mFrozenTimeout;
  if (timeout > 0.f) {
    if (mFrozenEffectAmount < 0.7f) {
      mFrozenEffectAmount = CMath::FastMin(0.7f, dt / 0.42857146f + mFrozenEffectAmount);
    }
  } else if (mFrozenEffectAmount > 0.f) {
    const float amount = mFrozenEffectAmount + dt / -0.071428575f;
    mFrozenEffectAmount = amount >= 0.f ? amount : 0.f;
  }
  PushFrozenVFXShip1Variables(mgr);
  if (!(timeout > 0.f) && mFrozenEffectAmount <= 0.f) {
    ClearFrozenVFXShip1(mgr);
  }
}

void CPlayerMP1::ClearFrozenVFXShip1(CStateManager& mgr) {
  GameLogicMP1(mgr).DeleteObjectRequest(mFrozenEffectId);
  mFrozenEffectId = TUniqueId(uint(-1));
}

void CPlayerMP1::PushFrozenVFXShip1Variables(CStateManager& mgr) {
  if (CHUDBillboardEffectMP1* const effect =
          TCastToPtr< CHUDBillboardEffectMP1 >(GameLogicMP1(mgr).ObjectById(mFrozenEffectId))) {
    CParticleVariables& variables = effect->GetParticleGen()->mParticleVariables;
    if (variables.GetDescription() != nullptr) {
      const SParticleVarRealHandle handle = variables.GetDescription()->GetReal32Handle(skFrozenAmountVariable);
      if (CParticleVariablesDescription::IsHandleValidInternal(handle.mIdx)) {
        variables.BindReal32(handle, mFrozenEffectAmount);
      }
    }
  }
}

void CPlayerMP1::UpdateControlLostState(float dt, CStateManager& mgr) {
  mControlsFrozenTimeout -= dt;
  if (mControlsFrozenTimeout <= 0.f) {
    CancelControlLostState();
    return;
  }
  const CFinalInput input = CFinalInput::NoInput(0, dt, nullptr);
  if (mMorphBallState == kMS_Morphed) {
    mMorphBall->ComputeBallMovement(input, mgr, dt);
    mMorphBall->UpdateBallDynamics(mgr, dt);
  } else {
    ComputeMovement(input, mgr, dt);
  }
}

void CPlayerMP1::UpdateFreeLook_Classic(CRelAngle& angle, CRelAngle& velocity, CRelAngle& target, float speed,
                                        float snapSpeed, float dt) {
  velocity = CRelAngle::FromRadians(speed * dt);
  if (__builtin_fabsf(target.AsRadians()) < 0.08726646f) {
    velocity = CRelAngle::FromRadians(snapSpeed * dt);
  }
  const float delta = target.AsRadians() - angle.AsRadians();
  const float t = CMath::Clamp(0.f, __builtin_fabsf(delta / 1.0471976f), 1.f);
  const float step = velocity.AsRadians() * (t * 2.f - sinf(t * 1.5707964f));
  if (delta > 0.f) {
    angle = CRelAngle::FromRadians(CMath::Clamp(-CMath::skPi, step + angle.AsRadians(), target.AsRadians()));
  } else {
    angle = CRelAngle::FromRadians(CMath::Clamp(target.AsRadians(), angle.AsRadians() - step, CMath::skPi));
  }
}

void CPlayerMP1::ProcessInput(const CFinalInput& input, CStateManager& mgr) {
  if (input.GetControllerIndex() != 0) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const float dt = input.GetDeltaTime();
  if (mMorphBallState != kMS_Morphed) {
    UpdateScanningState(input, mgr, dt);
    x794_ = 0.f;
  } else {
    x794_ -= dt;
    if (x794_ < 0.f) {
      x794_ = 0.f;
    }
  }
  mLastInput = input;
  if (logic.GetGameState() != CStateManagerGameLogicMP1::kGS_Running) {
    return;
  }

  if (logic.GetPlayerState()->IsPlayerAlive()) {
    const EPlayerOrbitState orbitState = mOrbitState;
    x1610_0_ = GetDigitalHeldInput(mgr, input, NControlCommands::kC_DisableFreeLook) && orbitState != kOS_Grapple;
    x1610_1_ = x1610_0_;
    x1608_ = x1610_0_ ? CMath::Clamp(-1.f, x1608_ + input.GetDeltaTime(), 1.f)
                      : CMath::Clamp(0.f, x1608_ - input.GetDeltaTime(), 1.f);
    x160c_ = CMath::Clamp(0.f, x1608_, 1.f);

    UpdateFrozenState(input, mgr);
    if (mFrozenTimeout > 0.f) {
      if (mMovementState != NPlayer::kMS_OnGround && mMovementState != NPlayer::kMS_FallingMorphed) {
        const CFinalInput noInput = CFinalInput::NoInput(0, dt, nullptr);
        if (mMorphBallState == kMS_Morphed) {
          mMorphBall->ComputeBallMovement(noInput, mgr, dt);
          mMorphBall->UpdateBallDynamics(mgr, dt);
        } else {
          ComputeMovement(noInput, mgr, dt);
        }
      }
    } else {
      if (mControlsFrozen) {
        UpdateControlLostState(dt, mgr);
        return;
      }

      if (mMorphBallState == kMS_Unmorphed && mPlayerStuckTracker->IsPlayerStuck()) {
        // A larger box while looking for the way out.
        const CAABox box = GetCollisionPrimitive()->GetAABox();
        const CAABox larger(box.GetMinPoint() - CVector3f(0.2f, 0.2f, 0.2f), box.GetMaxPoint() + CVector3f(0.2f, 0.2f, 0.2f));
        Stop(mgr);
        const rstl::ncrc_ptr< CCollidableObject > collidable = rstl::make_ncrc_ptr< CCollidableAABox >(
            GetOwnerGOC()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(GetMaterialList()), larger);
        SetCollisionObject(mgr, collidable);
        const rstl::optional_object< CVector3f > offset =
            NPhysicsCollision::CalculateOffsetToSafeCollisionPointWithUpAsLastResort(
                *mgr.PhysicsWorld(), *GetPhysicsObject(mgr), GetTransform(), 5.f);
        if (offset.valid()) {
          mPlayerStuckTracker->ResetStats();
          SetTranslation(GetTranslation() + *offset);
        }
        SetCollisionObject(mgr, mFirstPersonBox);
      }

      UpdateGrappleState(mgr, dt);
      if (mMorphBallState == kMS_Morphed) {
        if (mAttachedActor == kInvalidUniqueId) {
          IsUnderBetaMetroidAttack(mgr); // what it says isn't used
        }
        const CFinalInput ballInput = input;
        mMorphBall->ComputeBallMovement(ballInput, mgr, dt);
        mMorphBall->UpdateBallDynamics(mgr, dt);
        mPlayerStuckTracker->ResetStats();
        if (mFreeLookGyroState.x0_ != 0) {
          mFreeLookGyroState.x0_ = 0;
          mFreeLookGyroState.x4_ = 0.f;
        }
      } else {
        NSharedPlayerControls::UpdateFreeLookGyroState(mgr, mAimingCursor.GetShared(), input, dt, mFreeLookGyroState);
        if (mOrbitState == kOS_Grapple) {
          ApplyGrappleForces(input, mgr, dt);
        } else {
          const CFinalInput moveInput = input;
          ComputeMovement(moveInput, mgr, dt);
        }
        const CCinematicCameraMP1* const camera =
            TCastToPtr< CCinematicCameraMP1 >(logic.GetCameraManager()->GetCurrentCinematicCamera(mgr));
        if (logic.GetPlayerState()->IsPlayerAlive() &&
            (camera == nullptr || mCameraState != kCS_Spawned ||
             (camera->GetFlags() & CCinematicCameraMP1::kF_StopPlayer) == 0)) {
          CPlayerStuckTrackerMP1::EPlayerState state = CPlayerStuckTrackerMP1::kPS_Moving;
          if (orbitState == kOS_Grapple) {
            state = CPlayerStuckTrackerMP1::kPS_Grappling;
          } else if (mMovementState == NPlayer::kMS_ApplyJump) {
            state = CPlayerStuckTrackerMP1::kPS_StartingJump;
          } else if (mMovementState == NPlayer::kMS_Jump) {
            state = CPlayerStuckTrackerMP1::kPS_Jump;
          }
          const float right = GetAnalogInput(mgr, input, NControlCommands::kC_StrafeRight);
          const float left = GetAnalogInput(mgr, input, NControlCommands::kC_StrafeLeft);
          const float forward = GetAnalogInput(mgr, input, NControlCommands::kC_Forward);
          const float backward = GetAnalogInput(mgr, input, NControlCommands::kC_Backward);
          if (PORT_SIXTIETHS != 0) { // (it compares the last third of a second: 20 steps of 1/60 s)
            mPlayerStuckTracker->AddState(state, GetTranslation(), GetVelocityWR(mgr),
                                          CVector2f(right - left, forward - backward));
          }
        }
      }

      ComputeFreeLook(input, mgr);
      UpdateFreeLookState(input, dt, mgr);
      UpdateOrbitInput(input, mgr);
      UpdateOrbitZone(mgr);
      NSharedPlayerControls::UpdateBeamAndVisorSelectModes(mgr, x115c_, x115d_);
      UpdateGunState(input, mgr);
      UpdateVisorState(input, dt, mgr);
      if (mMorphBallState == kMS_Morphed || (mMorphBallState == kMS_Unmorphed && mGunHolsterState == kGH_Drawn) ||
          logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan) {
        mGun->ProcessInput(input, mgr);
        if (mMorphBallState == kMS_Morphed && mAttachedActor != kInvalidUniqueId) {
          const bool left = GetDigitalPressedInput(mgr, input, NControlCommands::kC_TurnLeft);
          const bool right = GetDigitalPressedInput(mgr, input, NControlCommands::kC_TurnRight);
          const bool forward = GetDigitalPressedInput(mgr, input, NControlCommands::kC_Forward);
          const bool backward = GetDigitalPressedInput(mgr, input, NControlCommands::kC_Backward);
          const bool boost = GetDigitalPressedInput(mgr, input, NControlCommands::kC_JumpOrBoost);
          if (left || right || forward || backward || boost) {
            mAttachedActorStruggle = CMath::NeonMin(dt * (dt * 600.f) + mAttachedActorStruggle, 1.f);
          } else {
            const float rate = __builtin_fminf(dt * 7.5f + dt * 7.5f * mAttachedActorStruggle, 1.f);
            mAttachedActorStruggle = CMath::NeonMax(mAttachedActorStruggle - dt * rate, 0.f);
          }
        }
      }
      UpdateMorphBallState(dt, input, mgr);
      UpdateCameraTimers(mgr, dt, input);
      UpdateFootstepSounds(input, mgr, dt);
      mTimeSinceJump += dt;
      DoSfxEffects(GetTrackedEmitterHandle());
      UpdatePlayerImpartedDirection(mgr, input);
      UpdatePlayerUnderWaterBubbles(mgr, dt);
      mSurfaceNormal = CVector3f::skUpVector;
      return;
    }
  }
  if (mMorphBallState == kMS_Morphing) {
    HolsterGunNow(mgr);
  }
}

void CPlayerMP1::UpdateScanningState(const CFinalInput& input, CStateManager& mgr, float dt) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerStateMP1& state = *logic.GetPlayerState();
  if (state.GetCurrentVisor() != CPlayerStateMP1::kPV_Scan ||
      state.GetTransitioningVisor() != CPlayerStateMP1::kPV_Scan) {
    SetScanningState(kSS_NotScanning, mgr);
    return;
  }
  if (mScanState != kSS_NotScanning && mScanningObject != mOrbitTargetId && mOrbitTargetId != kInvalidUniqueId) {
    SetScanningState(kSS_NotScanning, mgr);
  }
  switch (mScanState) {
  case kSS_NotScanning:
    if (ValidateScanning(input, mgr)) {
      if (const CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(mOrbitTargetId))) {
        const CScannableObjectInfoMP1* const info = actor->GetScannableObjectInfo();
        const float fraction = logic.GetPlayerState()->GetScanFraction(info->GetScannableObjectId());
        mNewScanScanning = !(fraction >= 1.f);
        const float start = CMath::NeonMin(fraction, 1.f);
        SetScanningState(kSS_Scanning, mgr);
        mCurScanTime = start;
        mScanningTime = start * info->GetTotalDownloadTime();
        x590_ = 0.f;
      }
    }
    break;
  case kSS_Scanning:
    if (ValidateScanning(input, mgr)) {
      if (const CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(mOrbitTargetId))) {
        if (const CScannableObjectInfoMP1* const info = actor->GetScannableObjectInfo()) {
          const float total = info->GetTotalDownloadTime();
          const float time = mScanningTime + dt;
          mScanningTime = time < total ? time : total;
          mCurScanTime = mScanningTime / total;
          x590_ += dt;
          logic.PlayerState()->SetScanFraction(info->GetScannableObjectId(), mCurScanTime);
          if (mScanningTime >= total) {
            SetScanningState(kSS_ScanComplete, mgr);
          }
        }
      } else {
        SetScanningState(kSS_NotScanning, mgr);
      }
    } else {
      SetScanningState(kSS_NotScanning, mgr);
    }
    break;
  case kSS_ScanComplete:
    if (!ValidateScanning(input, mgr)) {
      SetScanningState(kSS_NotScanning, mgr);
    }
    break;
  }
}

bool CPlayerMP1::IsUnderBetaMetroidAttack(CStateManager& mgr) const {
  if (mEnergyDrain.GetEnergyDrainIntensity() > 0.f) {
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    for (const CEnergyDrainSourceMP1& source : mEnergyDrain.GetEnergyDrainSources()) {
      if (TCastToConstPtr< CMetroidBetaMP1 >(logic.GetObjectById(source.GetEnergyDrainSourceId())) != nullptr) {
        return true;
      }
    }
  }
  return false;
}

void CPlayerMP1::ComputeFreeLook(const CFinalInput& input, const CStateManager& mgr) {
  const CFirstPersonCameraMP1& camera = *GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera();
  const CTransform4f xf = camera.GetTransform();
  mFreeLookGyroState.x8_ = false;
  if (x1610_0_ && mOrbitState != kOS_Grapple) {
    NSharedPlayerControls::UpdateDisabledFreeLookDesiredUp(xf, camera.GetPitch(), mVertFreeLookAngleVel,
                                                           *mFreeLookFilter);
    return;
  }
  if (GameLogicMP1(mgr).GetCameraManager()->IsInCinematicCamera()) {
    mFreeLookYawAngle = CRelAngle::FromRadians(0.f);
    mHorizFreeLookAngleVel = CRelAngle::FromRadians(0.f);
    mVertFreeLookAngleVel = CRelAngle::FromRadians(0.f);
    mFreeLookFilter->ResetTo(0.f);
    mFreeLookPitchAngle = CRelAngle::FromRadians(0.f);
    return;
  }

  const CSharedAimingCursor& cursor = mAimingCursor.GetShared();
  const float left = NSharedPlayerControls::GetAnalogInput(mgr, cursor, NControlCommands::kC_FreeLookLeft, input,
                                                           CCommandFrame::EFilterMode(0));
  const float right = NSharedPlayerControls::GetAnalogInput(mgr, cursor, NControlCommands::kC_FreeLookRight, input,
                                                            CCommandFrame::EFilterMode(0));
  mHorizFreeLookAngleVel = CRelAngle::FromRadians((left - right) * gpTweakPlayer->GetHorizontalFreeLookAngleVel());

  CVector3f orbitDir = CVector3f::skZeroVector;
  NSharedPlayerControls::FreeLookState lookState = NSharedPlayerControls::kFLS_None;
  if (mOrbitState == kOS_NoOrbit) {
    if (!NSharedPlayerControls::GetGameCubeFreelookControl(mgr)) {
      const bool jumpPitch = NSharedPlayerControls::GetDoJumpAutoPitch(mgr);
      const bool movementPitch = NSharedPlayerControls::GetDoMovementAutoPitch(mgr);
      if ((jumpPitch || movementPitch) && !mInFreeLook) {
        lookState = NSharedPlayerControls::kFLS_AutoPitch;
      }
    }
  } else if (mOrbitState == kOS_Grapple) {
    lookState = NSharedPlayerControls::kFLS_Grapple;
  } else {
    orbitDir = (mOrbitPoint - GetEyePosition()).AsNormalizedOrZero();
    lookState = NSharedPlayerControls::kFLS_Orbit;
  }

  const float speed = gpTweakPlayer->GetVerticalFreeLookAngleVel();
  if (NSharedPlayerControls::GetGyroFreelookControl(mgr)) {
    NSharedPlayerControls::UpdateFreeLookDesiredUp_Gyro(mgr, cursor, input, xf, mVertFreeLookAngleVel, speed,
                                                        *mFreeLookFilter, orbitDir, lookState);
  } else {
    NSharedPlayerControls::UpdateFreeLookDesiredUp(mgr, cursor, input, xf, mVertFreeLookAngleVel, speed,
                                                   *mFreeLookFilter, orbitDir, lookState, mFreeLookGyroState,
                                                   mFreeLookGyroState.x8_);
  }
  if (mMorphBallState == kMS_Morphing || mMorphBallState == kMS_Unmorphing) {
    mHorizFreeLookAngleVel = CRelAngle::FromRadians(0.f);
    mVertFreeLookAngleVel = CRelAngle::FromRadians(0.f);
  } else {
    NSharedPlayerControls::UpdateFreeLookDesiredUp_AutoLevel(mgr, cursor, input, mVertFreeLookAngleVel, x460_,
                                                             !mGun->IsNotFidgeting());
  }
}

void CPlayerMP1::UpdateMorphBallState(float dt, const CFinalInput& input, CStateManager& mgr) {
  if (!GetDigitalPressedInput(mgr, input, NControlCommands::kC_MorphBall)) {
    return;
  }
  if (mMorphBallState == kMS_Morphed) {
    CVector3f offset = CVector3f::skZeroVector;
    if (CanLeaveMorphBallState(mgr, offset)) {
      SetCollisionObject(mgr, GetCollidableBox());
      const bool onGround = mMovementState == NPlayer::kMS_OnGround;
      if (onGround) {
        AddMaterial(kMT_GroundCollider, mgr);
      }
      SetMovementType(mgr, EMovementType(!onGround));
      SetTranslation(GetTranslation() + offset);
      mMorphTime = 0.f;
      mMorphDuration = 1.f;
      TransitionFromMorphBallState(dt, mgr);
      return;
    }
  } else if (mMorphBallState == kMS_Unmorphed) {
    rstl::optional_object< CVector3f > offset;
    if (GameLogicMP1(mgr).GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_MorphBall) &&
        CanEnterMorphBallState(mgr, dt) &&
        RS14_CheckCollisionForMorphballTransformation(mgr, GetCollidableSphere(), offset)) {
      if (RS14_CheckCollisionForMorphballTransformation(mgr, mMorphBallBox, offset)) {
        if (offset.valid() && (offset->GetX() != 0.f || offset->GetY() != 0.f || offset->GetZ() != 0.f)) {
          SetTranslation(GetTranslation() + *offset);
        }
        SetCollisionObject(mgr, mMorphBallBox);
      } else if (!x16e3_) {
        SetCollisionObject(mgr, mMorphBallBox);
      }
      mMorphTime = 0.f;
      mMorphDuration = 1.f;
      TransitionToMorphBallState(dt, mgr);
      return;
    }
  } else {
    return;
  }
  DoSfxEffects(NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXsam_b_malfxn_00_oneshot, *GetOwnerGOC(),
                                                     0x7f, 0x40, true, 0x7f, false, 0));
}

bool CPlayerMP1::CanEnterMorphBallState(CStateManager& mgr, float) const {
  if (mGrappleState != kGS_None || (IsUnderBetaMetroidAttack(mgr) && mMorphBallState == kMS_Unmorphed)) {
    return false;
  }
  return mCanEnterMorphBall;
}

void CPlayerMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {
  if (mCameraState == kCS_FirstPerson || mMorphBallState != kMS_Morphed || mMorphBall->IsInFrustum(planes)) {
    CPhysicsActorMP1::AddToRenderer(planes, mgr);
  }
}

// While going into the ball: when the player's shadow goes and the ball begins to appear.
static const float skMorphBallStart = 23.f / 30.f;

void CPlayerMP1::AddShadowToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {
  if (GetPreventRenderRequests() > 0) {
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay ||
      logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Thermal) {
    return;
  }
  if (GetDrawShadow() && GetPreventRenderRequests() <= 0 && GetShadow() != nullptr && GetShadow()->Valid() &&
      planes.BoxInFrustumPlanes(GetShadow()->GetBounds()) &&
      (mMorphBallState != kMS_Morphing || mMorphTime < skMorphBallStart)) {
    GetShadow()->AddToRenderer(*logic.RenderCommandState());
  }
}

void CPlayerMP1::CalculateRenderBounds() {
  if (mMorphBallState == kMS_Morphed) {
    const float radius = mMorphBall->GetBallRadius();
    const CVector3f position = GetTranslation();
    SetRenderBounds(CAABox(CVector3f(position.GetX() - radius, position.GetY(), position.GetZ() - radius),
                           CVector3f(radius + position.GetX(), radius + radius + position.GetY(), radius + position.GetZ())));
  } else {
    CPhysicsActorMP1::CalculateRenderBounds();
  }
}

void CPlayerMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& planes) {
  if (!HasModelData()) {
    return;
  }
  if (mMorphBallState == kMS_Unmorphed) {
    mGun->PreRender(mgr, planes);
  } else if (mMorphBallState == kMS_Morphed) {
    mMorphBall->PreRender(mgr, planes);
  }

  bool shadow = false;
  if (mMorphBallState != kMS_Unmorphed) {
    const CCameraManagerMP1* const cameras = GameLogicMP1(mgr).GetCameraManager();
    if (!cameras->IsInCinematicCamera() || cameras->EnableCinematicMorphballShadow(mgr)) {
      shadow = mMorphBallState == kMS_Morphing     ? GetTransitionToMorphBallShadowAlpha() > 0.f
               : mMorphBallState == kMS_Unmorphing ? GetTransitionFromMorphBallShadowAlpha() > 0.f
                                                   : true;
    }
  }
  if (shadow) {
    mMorphBall->EnableBallShadow();
    mMorphBall->PreRenderBallShadow(mgr);
  } else {
    mMorphBall->DisableBallShadow();
  }

  for (int i = 0; i < mTransitionModels.size(); ++i) {
    mTransitionModels[i]->AnimationData()->PreRender(mgr);
  }
  if (mCameraState != kCS_FirstPerson) {
    CPhysicsActorMP1::PreRender(mgr, planes);
  }
}

void CPlayerMP1::RenderReflectedPlayer(CStateManager& mgr) {
  const CFrustumPlanes planes;
  switch (mMorphBallState) {
  case kMS_Unmorphed:
  case kMS_Morphing:
  case kMS_Unmorphing:
    if (mCameraState == kCS_FirstPerson) {
      CPhysicsActorMP1::PreRender(mgr, planes);
    }
    CPhysicsActorMP1::Render(mgr);
    if (HasTransitionGunModelData()) {
      mBallTransitionBeamModel->Render(*GameLogicMP1(mgr).RenderCommandState(), mgr, mGunWorldXf,
                                       CModelFlagsMPT::Normal(), nullptr);
    }
    break;
  case kMS_Morphed:
    mMorphBall->Render(mgr);
    break;
  }
}

bool CPlayerMP1::HasTransitionGunModelData() const {
  return mBallTransitionBeamModel.get() != nullptr && mBallTransitionBeamModel->HasModel();
}

namespace {
inline CModelFlagsMPT GetFadeFlags(float alpha) {
  CModelFlagsMPT flags = CModelFlagsMPT::Normal();
  if (alpha < 1.f) {
    flags = CModelFlagsMPT::AlphaBlended(alpha).DepthCompareUpdate(true, false).SetWriteZBufferBeforeRender(true, false);
  }
  return flags;
}

template < typename T, int N >
inline rstl::optional_object< T > GetEntry(const rstl::reserved_circular_buffer< T, N >& buffer, int i) {
  if (ulong(long(i)) < ulong(long(buffer.size()))) {
    return rstl::optional_object< T >(buffer[i]);
  }
  return rstl::optional_object< T >();
}

// The model that shows for a moment while the ball forms, by the suit.
inline const CModelDataMP1& GetTransitionModel(const CMorphBallMP1& ball, const CPlayerStateMP1& state) {
  int which = 0;
  const CModelDataMP1* const model = &ball.GetBallModel();
  if (state.HasPowerUp(CPlayerStateMP1::kIT_SpiderBall)) {
    which = state.HasPowerUp(CPlayerStateMP1::kIT_PhazonSuit)    ? 4
            : state.HasPowerUp(CPlayerStateMP1::kIT_GravitySuit) ? 3
                                                                 : 2;
  } else if (state.HasPowerUp(CPlayerStateMP1::kIT_VariaSuit) && ball.GetTransitionShell(1).get() != nullptr) {
    which = 1;
  }
  const CModelDataMP1* const shell = ball.GetTransitionShell(which).get();
  return shell != nullptr ? *shell : *model;
}
} // namespace

void CPlayerMP1::Render(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mUnderWaterBubbles.get() != nullptr) {
    NParticleUtilsMP1::render_particle_effect_module(mgr, *logic.RenderCommandState(), *mUnderWaterBubbles);
  }

  bool render = mCameraState != kCS_Spawned;
  if (!render) {
    const CCinematicCameraMP1* const camera =
        TCastToPtr< CCinematicCameraMP1 >(logic.GetCameraManager()->GetCurrentCinematicCamera(mgr));
    if (camera != nullptr && mMorphBallState == kMS_Morphed) {
      render = (camera->GetFlags() & 0x40) != 0;
    }
  }
  if (mCameraState == kCS_FirstPerson || !render) {
    return;
  }

  switch (mMorphBallState) {
  case kMS_Unmorphed:
    CPhysicsActorMP1::Render(mgr);
    if (HasTransitionGunModelData()) {
      mBallTransitionBeamModel->Render(*logic.RenderCommandState(), mgr, mGunWorldXf, CModelFlagsMPT::Normal(), nullptr);
    }
    return;
  case kMS_Morphed:
    mMorphBall->Render(mgr);
    return;
  case kMS_Morphing:
  case kMS_Unmorphing:
    break;
  default:
    return;
  }

  CPhysicsActorMP1::Render(mgr);
  if (HasTransitionGunModelData()) {
    const CModelFlagsMPT flags = GetFadeFlags(mAlpha);
    mBallTransitionBeamModel->Render(*logic.RenderCommandState(), NModelDataMP1::kWM_Normal, mGunWorldXf, flags, nullptr);
  }

  // Where the player was in the last frames, fainter and fainter.
  const float morphFactor = mMorphTime / mMorphDuration;
  const int count = mTransitionModels.size() + 1;
  float transitionAlpha;
  if (morphFactor < 0.05f) {
    transitionAlpha = 0.f;
  } else if (morphFactor < 0.1f) {
    transitionAlpha = (morphFactor - 0.05f) / 0.05f;
  } else if (morphFactor < 0.8f) {
    transitionAlpha = 1.f;
  } else {
    transitionAlpha = 1.f - (morphFactor - 0.8f) / (1.f - 0.8f);
  }
  for (int i = 0; i < mTransitionModels.size(); ++i) {
    const int entry = i + 1;
    const float entryAlpha = entry < mTransitionAlphas.size() ? mTransitionAlphas[entry] : 0.f;
    const float alpha = transitionAlpha * (1.f - float(entry + 1) / float(count)) * entryAlpha;
    if (alpha != 0.f) {
      const CModelFlagsMPT flags = GetFadeFlags(alpha);
      const CModelDataMP1& model = *mTransitionModels[i];
      CGameRenderCommandState& state = *logic.RenderCommandState();
      const NModelDataMP1::EWhichModel which = CModelDataMP1::GetRenderingModel(mgr);
      model.Render(state, which, *GetEntry(mTransitionModelTransforms, entry), flags, nullptr);
      if (HasTransitionGunModelData()) {
        mBallTransitionBeamModel->Render(*logic.RenderCommandState(), NModelDataMP1::kWM_Normal,
                                         *GetEntry(mTransitionBeamTransforms, entry), flags, nullptr);
      }
    }
  }

  float time = mMorphTime;
  float start = skMorphBallStart;
  float end = skMorphBallStart;
  if (mMorphBallState != kMS_Morphing) {
    time = mMorphDuration - time;
    start = mMorphDuration - 3.5f / 30.f;
    end = mMorphDuration;
  }
  if (end >= start && time > start) {
    const float alpha = __builtin_fabsf(end - start) < 0.00001f ? 1.f : (time - start) / (end - start);
    const CModelFlagsMPT flags = GetFadeFlags(alpha);
    const CModelDataMP1& model = mMorphBall->GetBallModel();
    CGameRenderCommandState& state = *logic.RenderCommandState();
    model.Render(state, mgr,
                 mMorphBall->GetBallToWorld() *
                     CAxisAngle::ToTransform4f(static_cast< const CAxisAngle& >(mMorphBall->GetTransitionRotation())),
                 flags, nullptr);
  }

  if (mMorphBallState == kMS_Morphing) {
    if (time > 0.5f) {
      const float t = (time - 0.5f) * 2.f;
      const float rest = 1.f - t;
      float alpha;
      if (t < 0.1f) {
        alpha = 0.f;
      } else if (t < 0.2f) {
        alpha = (t - 0.1f) / 0.1f;
      } else if (t < 0.9f) {
        alpha = 1.f;
      } else {
        alpha = 1.f - (time / mMorphDuration - 0.9f) / (1.f - 0.9f);
      }
      const CRelAngle angle = CRelAngle::FromDegrees(rest * 360.f);
      if (alpha > 0.f) {
        const float scale = rest * 0.75f + 1.f;
        const CModelDataMP1& model = GetTransitionModel(*mMorphBall, *logic.GetPlayerState());
        CGameRenderCommandState& state = *logic.RenderCommandState();
        model.Render(state, mgr,
                     mMorphBall->GetBallToWorld() * CTransform4f::RotateY(angle) * CTransform4f::Scale(scale, scale, scale),
                     CModelFlagsMPT::Additive(alpha).DepthCompareUpdate(true, false), nullptr);
      }
    }
    mMorphBall->RenderMorphBallTransitionFlash(mgr);
  }
}

void CPlayerMP1::RenderGun(const CStateManager& mgr, const CVector3f& pos) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetCameraManager()->IsInCinematicCamera()) {
    return;
  }
  const CGrappleArmMP1& arm = mGun->GetGrappleArm();
  if (arm.GetActive() && arm.GetAnimState() != CGrappleArmMP1::kAS_Done) {
    arm.RenderGrappleBeam(mgr);
  }

  const bool scan = logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Scan;
  const float transition = logic.GetPlayerState()->GetVisorTransitionFactor();
  if (scan && transition >= 1.f) {
    return;
  }
  if ((logic.GetCameraManager()->IsInFPCamera() && mCameraState == kCS_FirstPerson) ||
      (mMorphBallState == kMS_Morphing && mGunHolsterState == kGH_Holstering)) {
    mGun->Render(mgr, pos,
                 mGunAlpha < 1.f ? CModelFlagsMPT::AlphaBlended(mGunAlpha)
                                       .WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_WriteZBufferFirst))
                                 : CModelFlagsMPT::Normal());
  }
}

bool CPlayerMP1::GetCombatMode() const {
  switch (mGunHolsterState) {
  case kGH_Drawing:
  case kGH_Drawn:
    return true;
  case kGH_Holstered:
  case kGH_Holstering:
    return false;
  }
  return false;
}

bool CPlayerMP1::GetExplorationMode() const {
  switch (mGunHolsterState) {
  case kGH_Drawing:
  case kGH_Drawn:
    return false;
  case kGH_Holstered:
  case kGH_Holstering:
    return true;
  }
  return false;
}

void CPlayerMP1::SetScanningState(EPlayerScanState state, CStateManager& mgr) {
  if (mScanState == state) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  logic.SetGameState(CStateManagerGameLogicMP1::kGS_Running);
  if (mScanState == kSS_ScanComplete) {
    if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(mScanningObject))) {
      actor->OnScanStateChange(EScanState(2), mgr);
    }
  }
  switch (state) {
  case kSS_NotScanning:
    if ((mScanState == kSS_Scanning || mScanState == kSS_ScanComplete) && mNewScanScanning) {
      UpdateSlideShowUnlocking(mgr);
    }
    mScanningTime = 0.f;
    mCurScanTime = 0.f;
    x590_ = 0.f;
    if (!gpTweakPlayer->GetScanRetention()) {
      const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(mOrbitTargetId));
      if (actor != nullptr && actor->IsScannable()) {
        if (const CScannableObjectInfoMP1* const info = actor->GetScannableObjectInfo()) {
          if (logic.GetPlayerState()->GetScanFraction(info->GetScannableObjectId()) < 1.f) {
            logic.PlayerState()->SetScanFraction(info->GetScannableObjectId(), 0.f);
          }
        }
      }
    }
    mScanningObject = kInvalidUniqueId;
    break;
  case kSS_ScanComplete:
    if (gpTweakPlayer->GetScanFreezesGame()) {
      logic.SetGameState(CStateManagerGameLogicMP1::kGS_SoftPaused);
    }
    mScanningObject = mOrbitTargetId;
    break;
  case kSS_Scanning:
    mScanningObject = mOrbitTargetId;
    break;
  }
  mScanStateChanged.Send(mgr, mScanState, state);
  mScanState = state;
}

// Every quarter of the scans makes a gallery and another item of the extras available.
void CPlayerMP1::UpdateSlideShowUnlocking(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(mOrbitTargetId));
  if (actor == nullptr || !actor->GetMaterialList().HasMaterial(kMT_Scannable)) {
    return;
  }
  CPlayerStateMP1& state = *logic.PlayerState();
  const CScannableObjectInfoMP1* const info = actor->GetScannableObjectInfo();
  if (info == nullptr || !(state.GetScanFraction(info->GetScannableObjectId()) >= 1.f) ||
      !state.IsValidScan(info->GetScannableObjectId())) {
    return;
  }
  const rstl::pair< int, int > scans = state.CalculateScanPair();
  state.SetScanCompletionRateFirst(scans.first);
  state.SetScanCompletionRateSecond(scans.second);
  if (scans.second <= 0) {
    return;
  }
  const int percentage = scans.first * 100 / scans.second;

  CGameOptionsMP1& options = gpGameState->GameOptions();
  int gallery;
  int extra;
  uint message;
  if (percentage < 25) {
    return;
  }
  if (!options.IsGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(30))) {
    gallery = 30;
    extra = 42;
    message = 0x9c8d98a0;
  } else if (percentage < 50) {
    return;
  } else if (!options.IsGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(31))) {
    gallery = 31;
    extra = 43;
    message = 0xb00cfb0d;
  } else if (percentage < 75) {
    return;
  } else if (!options.IsGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(32))) {
    gallery = 32;
    extra = 44;
    message = 0xd61addef;
  } else if (percentage < 100) {
    return;
  } else if (!options.IsGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(33))) {
    gallery = 33;
    extra = 45;
    message = 0x78292b9c;
  } else {
    return;
  }
  options.SetGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(gallery), NGalleryItemsMP1::EGalleryItemState(1));
  options.SetGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(extra), NGalleryItemsMP1::EGalleryItemState(1));
  if (options.GetIsExtrasAlertsOn()) {
    logic.EnterMessageScreen(message, 0.f, false, NMP1AudioSounds::SFXui_popup_extras_unlocked);
  }
}

bool CPlayerMP1::ValidateScanning(const CFinalInput& input, CStateManager& mgr) {
  if (mVisorStaticAlpha < 1.f || !GetDigitalHeldInput(mgr, input, NControlCommands::kC_ScanItem)) {
    return false;
  }
  const CActorMP1* const actor = TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(mOrbitTargetId));
  if (actor == nullptr || mOrbitState != kOS_OrbitObject || !actor->GetMaterialList().HasMaterial(kMT_Scannable)) {
    return false;
  }
  const CVector3f delta = GetTranslation() - actor->GetTranslationForScanRange(mgr);
  return delta.IsNormalizable() && delta.Magnitude() < gpTweakPlayer->GetScanningRange();
}

bool CPlayerMP1::IsInScannableRange(TUniqueId id, const CStateManager& mgr) const {
  const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(id));
  if (actor == nullptr) {
    return false;
  }
  const CVector3f delta = actor->GetTranslationForScanRange(mgr) - GetTranslation();
  return delta.IsNormalizable() && delta.Magnitude() < gpTweakPlayer->GetScanningRange();
}

float CPlayerMP1::GetMaximumPlayerPositiveVerticalVelocity(const CStateManager& mgr) const {
  return GameLogicMP1(mgr).GetPlayerState()->GetItemAmount(CPlayerStateMP1::kIT_SpaceJumpBoots) != 0 ? 14.f : 11.66666f;
}

// The edge of the hole that a stick moves in, from the corner between two of its eight directions.
CVector3f CPlayerMP1::CalculateLeftStickEdgePosition(float strafeInput, float forwardInput) const {
  const float y = forwardInput < 0.f ? -0.555f : 0.555f;
  const float angle = static_cast< float >(atan(__builtin_fabsf(forwardInput) / __builtin_fabsf(strafeInput)));
  const float t = CMath::Clamp(-1.f, angle / 0.7853982f, 1.f);
  const bool right = strafeInput >= 0.f;
  return CVector3f(right ? 1.f : -1.f, 0.f, 0.f) + t * CVector3f(right ? -0.445f : 0.445f, y, 0.f);
}

bool CPlayerMP1::AttachActorToPlayer(TUniqueId id, bool disableGun) {
  if (mAttachedActor != kInvalidUniqueId) {
    return false;
  }
  if (disableGun) {
    mGun->SetActorAttached(true);
  }
  mAttachedActor = id;
  mAttachedActorTime = 0.f;
  mAttachedActorStruggle = 0.f;
  mMorphBall->StopParticleWakes();
  return true;
}

void CPlayerMP1::DetachActorFromPlayer() {
  mAttachedActor = kInvalidUniqueId;
  mAttachedActorTime = 0.f;
  mAttachedActorStruggle = 0.f;
  mGun->SetActorAttached(false);
}

void CPlayerMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  if (mMorphBallState == kMS_Morphed) {
    mMorphBall->Touch(other, mgr);
  }
}

rstl::optional_object< CAABox > CPlayerMP1::GetTouchBounds() const {
  if (mMorphBallState == kMS_Morphed) {
    const float radius = mMorphBall->GetBallTouchRadius();
    const CVector3f center = GetTranslation() + CVector3f(0.f, mMorphBall->GetBallRadius(), 0.f);
    return CAABox(center - CVector3f(radius, radius, radius), CVector3f(radius, radius, radius) + center);
  }
  return GetBoundingBox();
}

void CPlayerMP1::SetHudDisable(float staticTimer, float outSpeed, float inSpeed, EHudDisableType type) {
  mStaticTimer = staticTimer;
  mStaticOutSpeed = outSpeed;
  mStaticInSpeed = inSpeed;
  mHudDisableType = type;
  if (outSpeed == 0.f) {
    mVisorStaticAlpha = staticTimer == 0.f ? 1.f : 0.f;
  }
}

CTransform4f CPlayerMP1::GetCameraToWorld(CStateManager& mgr) const {
  const CGameCameraMP1& camera = GameLogicMP1(mgr).GetCameraManager()->GetCurrentCamera(mgr);
  const CVector3f position = GetTranslation();
  const CVector3f cameraPosition = camera.GetTranslation();
  const CVector3f direction(position.GetX() - cameraPosition.GetX(), 0.f, position.GetZ() - cameraPosition.GetZ());
  return CTransform4f::LookAt(camera.GetTranslation(), camera.GetTranslation() + direction, CVector3f::skUpVector,
                              1.9073486e-06f);
}

bool CPlayerMP1::CanSeePlayerFromPosition(const CVector3f& pos, const CStateManager& mgr) const {
  const CVector3f center = GetCollisionPrimitive()->GetTransformedAABox(GetPrimitiveTransform()).GetCenterPoint();
  const float radius = mMorphBall->GetBallRadius();
  CVector3f direction = pos - center;
  const float distance = direction.NormalizeOrZeroWithMagnitude();
  if (__builtin_fabsf(distance) < 1e-05f) {
    return true;
  }
  const CIncludeCollisionFilter filter(CCollisionFilterList(0x10));
  float reached = distance;
  return !NPhysicsCollision::GetSweptCollision_Boolean(*mgr.PhysicsWorld(), CSphere(pos, radius * 0.5f),
                                                       skCanSeeSolidOnly, filter, AsUnit(direction), reached) ||
         !(reached < distance);
}

float CPlayerMP1::GetTransitionAlpha(const CVector3f& camPos, float zNear) const {
  const float width = (mFpBounds.GetMaxPoint().GetX() - mFpBounds.GetMinPoint().GetX()) * 0.5f + zNear;
  const float outer = width + 0.f; // so it's a step
  const float distance = (camPos - GetEyePosition()).Magnitude();
  if (distance <= outer && !close_enough(outer, outer) && distance >= outer) {
    return (distance - outer) / (outer - outer);
  }
  return distance > outer ? 1.f : 0.f;
}

CHealthInfoMP1* CPlayerMP1::HealthInfo(CStateManager& mgr) {
  return &GameLogicMP1(mgr).PlayerState()->HealthInfo();
}

void CPlayerMP1::TakeDamage(bool significant, const CVector3f& location, float damage, EWeaponType type,
                            const CDamageInfoMP1& info, CStateManager& mgr, bool rumble) {
  if (!significant) {
    return;
  }
  if (damage >= 0.f) {
    mDamageAmt = damage;
    mPrevDamageAmt = type == kWT_AI && damage == 0.00002f ? 10.f : damage;
    mImmuneTimer = 0.5f;
    mDamageLocation = location;
    mWasDamaged = true;

    bool hurt = false;
    CObjectId hitSfx = CObjectId::Invalid();
    CObjectId loopSfx = CObjectId::Invalid();
    CObjectId voiceSfx = CObjectId::Invalid();
    switch (type) {
    case kWT_Phazon:
    case kWT_OrangePhazon:
      loopSfx = NMP1AudioSounds::SFXsam_r_phazhit_lp_00_looped;
      voiceSfx = NMP1AudioSounds::SFXsam_r_hitphaz_00_oneshot;
      break;
    case kWT_PoisonWater:
      loopSfx = NMP1AudioSounds::SFXsam_r_acidhit_lp_00_looped;
      voiceSfx = NMP1AudioSounds::SFXsam_r_hitacid_00_oneshot;
      break;
    case kWT_Lava:
      loopSfx = NMP1AudioSounds::SFXsam_r_lavahit_lp_00_looped;
      // falls through
    case kWT_Heat:
      voiceSfx = NMP1AudioSounds::SFXsam_r_hitlava_00_oneshot;
      break;
    default:
      if (mMorphBallState == kMS_Unmorphed) {
        if (damage > 30.f) {
          voiceSfx = NMP1AudioSounds::SFXsam_r_hitheavy_00_oneshot;
        } else if (damage > 15.f) {
          voiceSfx = NMP1AudioSounds::SFXsam_r_hitmed_00_oneshot;
        } else {
          voiceSfx = NMP1AudioSounds::SFXsam_r_hitlight_00_oneshot;
        }
        hitSfx = NMP1AudioSounds::SFXsam_b_scrapedirt_00_oneshot;
      } else if (damage > 30.f) {
        hitSfx = NMP1AudioSounds::SFXsam_r_hitheavy_01_oneshot;
      } else if (damage > 15.f) {
        hitSfx = NMP1AudioSounds::SFXsam_r_hitmed_01_oneshot;
      } else {
        hitSfx = NMP1AudioSounds::SFXsam_r_hitlight_01_oneshot;
      }
      break;
    }

    if (voiceSfx != CObjectId::Invalid() && mSamusVoiceTimeout <= 0.f) {
      PlayVocalSound(voiceSfx, 0x7f, 8);
      mSamusVoiceTimeout = Area()->Random().RangeF(3.f, 4.f);
      hurt = true;
    }

    const bool wasLooping = mDamageLoopSfx.IsValid();
    if (loopSfx != CObjectId::Invalid() && !mNoDamageLoopSfx && mDamageLoopSfxDelayTicks > 1) {
      if (!wasLooping || mDamageLoopSfxId != loopSfx) {
        if (wasLooping) {
          mDamageLoopSfx.Stop();
        }
        mDamageLoopSfx =
            NMP1AudioUtils::CSfxManager::SfxStart(loopSfx, *GetOwnerGOC(), 0x7f, 0x40, false, 0x7f, true, 0);
        mDamageLoopSfxId = loopSfx;
      }
      mDamageSfxTimer = 0.5f;
    }

    if (hitSfx != CObjectId::Invalid()) {
      if (wasLooping) {
        mDamageLoopSfx.Stop();
        mDamageLoopSfx.SetNull();
      }
      NMP1AudioUtils::CSfxManager::SfxStart(hitSfx, *GetOwnerGOC(), 0x7f, 0x40, false, 0x7f, false, 0);
      mDamageLoopSfxId = hitSfx;
      mDamageLoopSfxDelayTicks = 0;
      hurt = true;
    }

    if (hurt) {
      if (mMorphBallState == kMS_Unmorphed) {
        mGun->TakeDamage(damage, location, mgr);
      }
      if (rumble) {
        if (info.GetRumble().IsValid()) {
          mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, info.GetRumble(), 1.f);
        } else {
          mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, skDamageRumble,
                                                 CMath::Clamp(-1.f, mDamageAmt / 25.f, 1.f));
        }
      }
    }
    if (mMorphBallState != kMS_Unmorphed) {
      mMorphBall->TakeDamage(mDamageAmt);
      mMorphBall->SetDisableSpiderBallTime(0.4f);
    }
  }
  if (mGrappleState != kGS_None) {
    BreakGrapple(kOB_DamageOnGrapple, mgr);
  }
}

bool CPlayerMP1::WasDamaged() const { return mWasDamaged; }

float CPlayerMP1::GetDamageAmount() const { return mDamageAmt; }

float CPlayerMP1::GetDamageHudJostleAmount() const { return mPrevDamageAmt; }

CVector3f CPlayerMP1::GetDamageLocationWR() const { return mDamageLocation; }

const CCollisionInfoList& CPlayerMP1::GetBallCollisionList() const { return mMorphBall->GetCollisionInfoList(); }

CVector3f CPlayerMP1::GetBallContactSurfaceNormal() const {
  CVector3f normal = CVector3f::skZeroVector;
  const CMorphBallMP1& ball = *mMorphBall;
  if (ball.GetCollisionInfoList().GetImpacts().size() != 0) {
    for (const CCollisionImpact& impact : ball.GetCollisionInfoList().GetImpacts()) {
      normal += impact.GetOtherContact(ball.GetPlayer().GetUniqueId()).GetNormal();
    }
    if (normal.IsNormalizable()) {
      normal.Normalize();
    }
  }
  return normal;
}

CVector3f CPlayerMP1::GetBallContactSurfacePoint() const {
  CVector3f point = CVector3f::skZeroVector;
  const CMorphBallMP1& ball = *mMorphBall;
  const CCollisionInfoList& list = ball.GetCollisionInfoList();
  if (list.GetImpacts().size() != 0) {
    for (const CCollisionImpact& impact : list.GetImpacts()) {
      point += impact.GetOtherContact(ball.GetPlayer().GetUniqueId()).GetCollisionPoint(list);
    }
    point *= 1.f / static_cast< float >(list.GetImpacts().size());
  }
  return point;
}

CCollisionMaterial CPlayerMP1::GetBallContactMaterials() const {
  const CMorphBallMP1& ball = *mMorphBall;
  CCollisionMaterial materials = CCollisionMaterial::EmptyCollisionMaterial();
  for (const CCollisionImpact& impact : ball.GetCollisionInfoList().GetImpacts()) {
    const CCollisionMaterial material = impact.GetOtherContact(ball.GetPlayer().GetUniqueId()).GetMaterial();
    materials.UnionWith(material);
  }
  return materials;
}

float CPlayerMP1::GetWaterRippleValue(EWaterRippleValue value) const {
  static const float skValues[8] = {0.3f, 12.5f, 0.15f, 0.07f, 1.f, 0.2f, 0.1f, 0.2f};
  return skValues[CMath::Clamp(0, int(value), 7)];
}

CVector3f CPlayerMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  CVector3f position = GetTranslation();
  if (dt > 0.f) {
    if (mOrbitState != kOS_NoOrbit) {
      const CVector3f velocity = GetVelocityWR(mgr);
      position = CSteeringBehaviorsMP1::ProjectOrbitalPosition(GetTranslation(), velocity, mOrbitPoint, dt, mPreThinkDt);
    } else {
      position += PredictMotion(mgr, dt).GetTranslation();
    }
  }
  if (mMorphBallState == kMS_Morphed) {
    return CVector3f(position.GetX(), position.GetY() + gpTweakPlayer->GetPlayerBallHalfExtent(), position.GetZ());
  }
  return CVector3f(position.GetX(), position.GetY() + GetEyeHeight(), position.GetZ());
}

// Not farther than the first thing in the way there.
CVector3f CPlayerMP1::GetAimPositionCheckCollision(const CStateManager& mgr, float dt) const {
  CVector3f aim = GetAimPosition(mgr, dt);
  if (__builtin_fabsf(dt) < 1e-05f) {
    return aim;
  }
  const CVector3f position = GetTranslation();
  if (close_enough(CVector2f(aim.GetX(), aim.GetZ()), CVector2f(position.GetX(), position.GetZ()), 0.0001f)) {
    return aim;
  }
  const CPhysicsObject* const object = GetPhysicsObject(mgr);
  if (object == nullptr) {
    return aim;
  }
  const CFixedLengthRay ray(GetBoundingBox().GetCenterPoint(), aim);
  NPhysicsCollision::SRayResult result;
  if (NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, *object->GetState().GetCollisionFilter(),
                                         object->GetId(), result) == NCollisionRayCast::kRR_Hit) {
    float distance = result.mDistance;
    if (mMorphBallState == kMS_Morphed) {
      distance -= gpTweakPlayer->GetPlayerBallHalfExtent();
    } else {
      const CAABox box = GetBoundingBox();
      distance += (box.GetMaxPoint().GetX() - box.GetMinPoint().GetX()) * -0.5f;
    }
    distance = CMath::FastMax(0.f, distance);
    aim.SetX(distance * ray.GetDirection().GetX() + ray.GetStart().GetX());
    aim.SetZ(distance * ray.GetDirection().GetZ() + ray.GetStart().GetZ());
  }
  return aim;
}

CVector3f CPlayerMP1::GetHomingPosition(const CStateManager& mgr, float dt) const {
  CVector3f position = GetTranslation();
  if (dt > 0.f) {
    position += PredictMotion(mgr, dt).GetTranslation();
  }
  return position;
}

const CDamageVulnerabilityMP1* CPlayerMP1::GetDamageVulnerability() const {
  return GetDamageVulnerability(kInvalidUniqueId, CVector3f::skZeroVector, CVector3f::skUpVector,
                                CDamageInfoMP1(CWeaponModeMP1(kWT_Power), 0.f, 0.f, 0.f, CObjectId::Invalid(), 1.f,
                                               CDataEnumValue::Invalid(), false));
}

const CDamageVulnerabilityMP1* CPlayerMP1::GetDamageVulnerability(TUniqueId, const CVector3f&, const CVector3f&,
                                                                  const CDamageInfoMP1& info) const {
  return mMorphBallState == kMS_Morphed && mImmuneTimer > 0.f && !info.GetNoImmunity()
             ? &CDamageVulnerabilityMP1::sImmuneVulnerability
             : &CDamageVulnerabilityMP1::sNormalVulnerability;
}

void CPlayerMP1::FluidFXThink(CActorMP1::EFluidState state, CScriptWaterMP1& water, CStateManager& mgr) {
  if (mMorphBallState == kMS_Morphed) {
    mMorphBall->FluidFXThink(state, water, mgr);
    if (state == kFS_InFluid) {
      mSelectFluidBallSound = true;
    }
    return;
  }

  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CFluidPlaneManagerMP1* const planes = logic.GetFluidPlaneManager();
  // On the water's surface, that far from the player.
  const auto surface = [&](const CVector3f& offset) {
    const float x = GetTranslation().GetX() + offset.GetX();
    const float z = GetTranslation().GetZ() + offset.GetZ();
    return CVector3f(x, water.GetTriggerBoundsWR().GetMaxPoint().GetY(), z);
  };
  const auto here = [&]() {
    const float x = GetTranslation().GetX();
    const float z = GetTranslation().GetZ();
    return CVector3f(x, water.GetTriggerBoundsWR().GetMaxPoint().GetY(), z);
  };
  const float sinceSplash = planes->GetLastSplashDeltaTime(GetUniqueId());
  if (mMorphBallState != kMS_Unmorphed) {
    if (sinceSplash >= 0.2f) {
      planes->CreateSplash(GetUniqueId(), mgr, water, here(), 0.1f, state == kFS_EnteredFluid, true);
    }
    return;
  }
  if (!(sinceSplash >= 0.2f)) {
    return;
  }

  CVector3f offset = mMoveDir;
  if (offset.IsNormalizable()) {
    offset = CVector3f::ByElementMultiply(offset.AsNormalized(), CVector3f(1.2f, 0.f, 1.2f));
  }
  switch (state) {
  case kFS_EnteredFluid: {
    if (mFlatMoveSpeed > 12.5f) {
      const CTransform4f& xf = GetTransform();
      const CVector3f lookDir = CVector3f(xf.GetRowPtr(0)[2], 0.f, xf.GetRowPtr(2)[2]).AsNormalizedOrZero();
      const CVector3f velocity = GetDampedClampedVelocityWR(mgr, sinceSplash);
      if (CVector3f::Dot(lookDir, CVector3f(velocity.GetX(), 0.f, velocity.GetZ()).AsNormalizedOrZero()) > 0.75f) {
        break;
      }
    }
    planes->CreateSplash(GetUniqueId(), mgr, water, surface(offset), 0.3f, true, true);
    if (water.FluidPlane().GetFluidType() == CFluidPlaneMP1::kFT_NormalWater) {
      const CPlayerMP1* const player = logic.GetPlayer();
      CEnvFxManagerMP1* const effects = logic.GetEnvFxManager();
      effects->SetSplashRate(CMath::NeonMax(player->GetSpeed(mgr) / 10.f, 1.f) * 10.f);
    }
    break;
  }
  case kFS_InFluid:
    if (GetVelocityWR(mgr).Magnitude() > 1.f && planes->GetLastRippleDeltaTime(GetUniqueId()) >= 0.2f) {
      water.FluidPlane().CreateRipple(GetUniqueId(), here(), 0.07f, water, mgr);
    }
    break;
  case kFS_LeftFluid:
    planes->CreateSplash(GetUniqueId(), mgr, water, surface(offset), 0.15f, false, true);
    break;
  default:
    break;
  }
}

bool CPlayerMP1::CanRenderUnsorted(const CStateManager&) const { return false; }

void CPlayerMP1::AsyncLoadSuit(CStateManager& mgr) { mGun->AsyncLoadSuit(mgr); }

bool CPlayerMP1::IsPlayerDeadEnough() const {
  if (mMorphBallState == kMS_Unmorphed) {
    return mDeathTime > 2.5f;
  }
  if (mMorphBallState == kMS_Morphed) {
    return mDeathTime > 6.f;
  }
  return false;
}

void CPlayerMP1::EnableControlInterpolation(float time) {
  mInterpolatingControlDir = true;
  mControlDirInterpTime = 0.f;
  mControlDirInterpDur = time;
}

void CPlayerMP1::DisableControlInterpolation() {
  mInterpolatingControlDir = false;
  mControlDirInterpTime = 0.f;
}

void CPlayerMP1::DeadThink(float dt, CStateManager& mgr) {
  Think(dt, mgr);
  if (CEntityMP1* const bomb = GameLogicMP1(mgr).ObjectById(mDeathPowerBomb)) {
    bomb->Think(dt, mgr);
  }
}

void CPlayerMP1::DeadPreThink(float dt, CStateManager& mgr) {
  PreThink(dt, mgr);
  if (CActorMP1* const bomb = TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(mDeathPowerBomb))) {
    bomb->PreThink(dt, mgr);
  }
}

void CPlayerMP1::PushSustainedDamage(CStateManager& mgr) {
  if (mSustainedDamageCount == 0) {
    mSustainedDamageTime = 0.f;
  }
  ++mSustainedDamageCount;
  UpdateEnvironmentalDamageRumble(mgr);
}

void CPlayerMP1::PopSustainedDamage(CStateManager& mgr) {
  if (mSustainedDamageCount != 0) {
    --mSustainedDamageCount;
    UpdateEnvironmentalDamageRumble(mgr);
  }
}

void CPlayerMP1::SetPlayerHitWallDuringMove() {
  mHitWall = true;
  mCurAcceleration = 1;
}

void CPlayerMP1::DoPostCameraStuff(float dt, CStateManager& mgr) {
  mAimingCursor.Update(mLastInput, dt, mgr);
  UpdateCinematicState(mgr);
  UpdateArmAndGunTransforms(dt, mgr);
  const float swing = mGrappleState == kGS_Swinging ? mGrappleSwingTimer / gpTweakPlayer->GetGrappleSwingPeriod() : 0.f;
  float bob = 0.f;
  if (GameLogicMP1(mgr).GetCameraManager()->IsInCinematicCamera()) {
    *mCameraBob = CPlayerCameraBobMP1(CPlayerCameraBobMP1::kCBT_One);
  } else {
    bob = UpdateCameraBob(dt, mgr);
  }
  mGun->Update(*GetOwnerGOC(), swing, bob, dt, mgr);
  UpdateOrbitTarget(mgr);
  UpdateOrbitOrientation(dt, mgr);
}

float CPlayerMP1::GetControllerJostleRate() const { return mAttachedActorStruggle; }

float CPlayerMP1::GetInteractionFactor() const {
  return CMath::Clamp(0.f, 1.f - mInteractionTime / mMaxInteractionTime, 1.f);
}

void CPlayerMP1::SetInteractionTime(float time, float maximum) {
  if (time >= 0.f && maximum >= 0.f) {
    mInteractionTime = time;
    mMaxInteractionTime = maximum;
  }
}

void CPlayerMP1::SetBallJump(bool jump) {
  mBallJump = jump;
  if (jump && mRidingPlatform != kInvalidUniqueId) {
    mBallJumpFromPlatform = true;
    mBallJumpPlatform = mRidingPlatform;
  }
}

bool CPlayerMP1::GetOrbitLockGun(const CStateManager&) const { return true; }

float CPlayerMP1::GetGunHolsterFraction() const {
  switch (mGunHolsterState) {
  case kGH_Holstered:
    return 1.f;
  case kGH_Drawing:
    return mGunHolsterRemTime / 0.45f;
  case kGH_Holstering:
    return 1.f - mGunHolsterRemTime /
                     (mMorphBallState == kMS_Morphing ? 0.1f : gpTweakPlayerGun->GetGunHolsterTime());
  default:
    return 0.f;
  }
}

bool CPlayerMP1::GetAllowGunFidgets() const { return mAllowGunFidgets; }

rstl::single_ptr< ISlot > CPlayerMP1::ConnectScanStateChangedCallback(
    TFunctorR< void, CStateManager&, const EPlayerScanState, const EPlayerScanState > callback) {
  return mScanStateChanged.Connect(callback);
}

rstl::single_ptr< ISlot > CPlayerMP1::ConnectEnteredMorphBallStateCallback(
    TFunctorR< void, CStateManager&, const EPlayerMorphBallStateMP1 > callback) {
  return mEnteredMorphBallState.Connect(callback);
}

rstl::single_ptr< ISlot > CPlayerMP1::RS14_ConnectFrozenStateChangedCallback(
    TFunctorR< void, CStateManager&, const bool > callback) {
  return mFrozenStateChanged.Connect(callback);
}

void CPlayerMP1::SetPhazonDamageHack(bool on) { mPhazonDamageHack = on; }

void CPlayerMP1::SetTripleBombJumpHack(bool on) { mTripleBombJumpHack = on; }

void CPlayerMP1::SetExitHalfPipeHack(bool on) { mMorphBall->SetExitHalfPipeHack(on); }

NAudioManager::EEmitterCategory CPlayerMP1::GetAudioEmitterCategory() const { return NAudioManager::kEC_Unknown0; }

SProjectionState CPlayerMP1::CreateProjectionState(const CStateManager& mgr) const {
  const CFirstPersonCameraMP1& camera = *GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera();
  return SProjectionState::BuildPerspective(CAbsAngle::FromDegrees(camera.GetFov()), camera.GetAspectRatio(),
                                            camera.GetNearClipDistance(), camera.GetFarClipDistance());
}

bool CPlayerMP1::IsTransparent() const { return mAlpha < 1.f; }

float CPlayerMP1::GetTransitionFromMorphBallShadowAlpha() const {
  const float time = mMorphTime / mMorphDuration;
  const bool unmorphing = mMorphBallState == kMS_Unmorphing;
  const float t = unmorphing ? 1.f - time : time;
  const float start = unmorphing ? 0.875f : 0.75f;
  return t > start ? (unmorphing ? 8.f : 4.f) * (t - start) : 0.f;
}

float CPlayerMP1::GetTransitionToMorphBallShadowAlpha() const {
  const float time = mMorphTime / mMorphDuration;
  return time > 0.5f ? (time - 0.5f) * 2.f : 0.f;
}

// Whether the shape fits where the player is, or near there, and how far away.
bool CPlayerMP1::RS14_CheckCollisionForMorphballTransformation(const CStateManager& mgr,
                                                               const rstl::rc_ptr< CCollidableObject >& object,
                                                               rstl::optional_object< CVector3f >& offset) const {
  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  static const CCollisionFilterList skFilterList(0x8000);
  [[clang::no_destroy]] static const CIncludeCollisionFilter skFilter(skFilterList);

  const CTransform4f xf = GetTransform();
  const CVector3f position = xf.GetTranslation();
  const CAABox box = object->GetTransformedAABox(xf).MakePaddedAABox(CVector3f::skOneVector * 0.42f);
  NPhysicsTypes::CPhysicsNearList nearList;
  NPhysicsCollision::FindOverlap(world, box, GetPhysicsObjectId(), nearList);
  if (!NPhysicsCollision::GetCollision_Boolean(world, *object, xf, nearList, skFilter)) {
    offset = CVector3f::skZeroVector;
    return true;
  }

  static const float skDiagonal2 = FastInvSqrtF(2.f);
  static const float skDiagonal3 = FastInvSqrtF(3.f);
  static const CVector3f skHorizontal[8] = {
      CVector3f::skForwardVector,
      CVector3f::skBackVector,
      CVector3f::skRightVector,
      CVector3f::skLeftVector,
      CVector3f(skDiagonal2, 0.f, skDiagonal2),
      CVector3f(-skDiagonal2, 0.f, -skDiagonal2),
      CVector3f(-skDiagonal2, 0.f, skDiagonal2),
      CVector3f(skDiagonal2, 0.f, -skDiagonal2),
  };
  static const CVector3f skUpward[8] = {
      CVector3f(skDiagonal3, skDiagonal3, skDiagonal3),
      CVector3f(-skDiagonal3, skDiagonal3, skDiagonal3),
      CVector3f(skDiagonal3, skDiagonal3, -skDiagonal3),
      CVector3f(-skDiagonal3, skDiagonal3, -skDiagonal3),
      CVector3f(skDiagonal2, skDiagonal2, 0.f),
      CVector3f(-skDiagonal2, skDiagonal2, 0.f),
      CVector3f(0.f, skDiagonal2, skDiagonal2),
      CVector3f(0.f, skDiagonal2, -skDiagonal2),
  };
  static const CVector3f skDownward[8] = {
      CVector3f(skDiagonal3, -skDiagonal3, skDiagonal3),
      CVector3f(-skDiagonal3, -skDiagonal3, skDiagonal3),
      CVector3f(skDiagonal3, -skDiagonal3, -skDiagonal3),
      CVector3f(-skDiagonal3, -skDiagonal3, -skDiagonal3),
      CVector3f(-skDiagonal2, -skDiagonal2, 0.f),
      CVector3f(skDiagonal2, -skDiagonal2, 0.f),
      CVector3f(0.f, -skDiagonal2, -skDiagonal2),
      CVector3f(0.f, -skDiagonal2, skDiagonal2),
  };
  static const CVector3f skVertical[2] = {CVector3f::skUpVector, CVector3f::skDownVector};

  const auto tryDirections = [&](const CVector3f* directions, int count) {
    CTransform4f moved = xf;
    for (const float distance : {0.105f, 0.21f, 0.42f}) {
      for (int i = 0; i < count; ++i) {
        const CVector3f move = directions[i] * distance;
        moved.SetTranslation(move + position);
        if (!NPhysicsCollision::GetCollision_Boolean(world, *object, moved, nearList, skFilter)) {
          offset = move;
          return true;
        }
      }
    }
    return false;
  };
  return tryDirections(skHorizontal, 8) || tryDirections(skUpward, 8) || tryDirections(skDownward, 8) ||
         tryDirections(skVertical, 2);
}
