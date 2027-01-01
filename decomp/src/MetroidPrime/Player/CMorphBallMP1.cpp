#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "Reprimed.hpp"

#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CCollisionInfoListMP1.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharRender.hpp"
#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/ISkinnedModelSurfaceDataMPT.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptAreaAttributesMP1.hpp"
#include "MetroidPrime/CEnvFxManagerMP1.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/CFluidPlaneMP1.hpp"
#include "MetroidPrime/CFluidPlaneManagerMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CRainSplashGenMP1.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/CSimpleShadowMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/Entities/CMetroidBetaMP1.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlatformMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptSpiderBallAttractionSurfaceMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptSpiderBallWaypointMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakBallMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"

const int CMorphBallMP1::skSpiderBallColorIndices[4] = {3, 3, 2, 4};
const int CMorphBallMP1::skNormalBallColorIndices[4] = {0, 0, 1, 0};
const float CMorphBallMP1::skBallNormalSwooshIntensity[5] = {1.5f, 1.5f, 1.5f, 1.5f, 1.5f};
const float CMorphBallMP1::skBallBoostedSwooshIntensity[5] = {13.f, 13.f, 13.f, 13.f, 40.f};
const float CMorphBallMP1::skInnerGlowNormalIntensityPrimary[5][2] = {
    {15.f, 15.f}, {15.f, 15.f}, {15.f, 15.f}, {15.f, 15.f}, {15.f, 15.f}};
const float CMorphBallMP1::skInnerGlowNormalLightIntensity[5][2] = {
    {30.f, 60.f}, {30.f, 60.f}, {30.f, 60.f}, {30.f, 60.f}, {30.f, 90.f}};
const float CMorphBallMP1::skInnerGlowNormalLightRadius[5][2] = {
    {2.3f, 2.3f}, {2.3f, 2.3f}, {2.3f, 2.3f}, {2.3f, 2.3f}, {2.3f, 2.3f}};
const float CMorphBallMP1::skInnerGlowNormalLightInnerRadius[5][2] = {
    {0.f, 0.f}, {0.f, 0.f}, {0.f, 0.f}, {0.f, 0.f}, {0.f, 0.f}};
const float CMorphBallMP1::skInnerGlowNormalLightInnerAngle[5][2] = {
    {0.f, 0.f}, {0.f, 0.f}, {0.f, 0.f}, {0.f, 0.f}, {0.f, 0.f}};
const float CMorphBallMP1::skInnerGlowNormalLightOuterAngle[5][2] = {
    {90.f, 90.f}, {90.f, 90.f}, {90.f, 90.f}, {90.f, 90.f}, {90.f, 90.f}};
const float CMorphBallMP1::skInnerGlowBoostedIntensityPrimary[5][2] = {
    {300.f, 300.f}, {600.f, 600.f}, {300.f, 300.f}, {300.f, 300.f}, {300.f, 300.f}};
const float CMorphBallMP1::skInnerGlowBoostedLightIntensity[5][2] = {
    {450.f, 450.f}, {450.f, 450.f}, {450.f, 450.f}, {450.f, 450.f}, {450.f, 450.f}};
const float CMorphBallMP1::skInnerGlowBoostedLightRadius[5][2] = {
    {2.3f, 2.3f}, {2.3f, 2.3f}, {2.3f, 2.3f}, {2.3f, 2.3f}, {2.3f, 2.3f}};
const float CMorphBallMP1::skInnerGlowBoostedLightInnerRadius[5][2] = {
    {0.f, 0.f}, {0.f, 0.f}, {0.f, 0.f}, {0.f, 0.f}, {0.f, 0.f}};
const float CMorphBallMP1::skInnerGlowBoostedLightInnerAngle[5][2] = {
    {0.f, 0.f}, {0.f, 0.f}, {0.f, 0.f}, {0.f, 0.f}, {0.f, 0.f}};
const float CMorphBallMP1::skInnerGlowBoostedLightOuterAngle[5][2] = {
    {90.f, 90.f}, {90.f, 90.f}, {90.f, 90.f}, {90.f, 90.f}, {90.f, 90.f}};
const float CMorphBallMP1::skBallBoostedHullGlowIntensities[5] = {0.8f, 0.9f, 0.35f, 0.8f, 0.15f};
const float CMorphBallMP1::skBallDamagedHullFlashIntensities[5] = {1.f, 1.f, 1.f, 1.f, 1.f};
const float CMorphBallMP1::skSwooshHorizontalOffset = 0.03f;
const float CMorphBallMP1::skSwooshVerticalOffset = 0.6f;

const CMorphBallMP1::SBallModelInfo CMorphBallMP1::skNormalBalls[4] = {{"SamusBallANCS", CStringHashedCase(rstl::string_l("Power"))},
                                                                       {"SamusBallANCS", CStringHashedCase(rstl::string_l("Gravity"))},
                                                                       {"SamusBallANCS", CStringHashedCase(rstl::string_l("Varia"))},
                                                                       {"SamusBallANCS", CStringHashedCase(rstl::string_l(""))}};
const CMorphBallMP1::SBallModelInfo CMorphBallMP1::skNormalLowPolyBalls[4] = {
    {"PowerMorphBallLowPolyCMDL", CStringHashedCase(rstl::string_l("Power"))},
    {"VariaMorphBallLowPolyCMDL", CStringHashedCase(rstl::string_l("Gravity"))},
    {"VariaMorphBallLowPolyCMDL", CStringHashedCase(rstl::string_l("Varia"))},
    {"VariaMorphBallLowPolyCMDL", CStringHashedCase(rstl::string_l(""))}};
const CMorphBallMP1::SBallModelInfo CMorphBallMP1::skLowPolySpiderBalls[4] = {
    {"VariaSpiderBallLowPolyCMDL", CStringHashedCase(rstl::string_l("Power"))},
    {"GravitySpiderBallLowPolyCMDL", CStringHashedCase(rstl::string_l("Gravity"))},
    {"VariaSpiderBallLowPolyCMDL", CStringHashedCase(rstl::string_l("Varia"))},
    {"PhazonSpiderBallLowPolyCMDL", CStringHashedCase(rstl::string_l(""))}};
const CMorphBallMP1::SBallModelInfo CMorphBallMP1::skSpiderBalls[4] = {
    {"SamusSpiderBallANCS", CStringHashedCase(rstl::string_l("Power"))},
    {"SamusSpiderBallANCS", CStringHashedCase(rstl::string_l("Gravity"))},
    {"SamusSpiderBallANCS", CStringHashedCase(rstl::string_l("Varia"))},
    {"SamusPhazonBallANCS", CStringHashedCase(rstl::string_l(""))}};
const CMorphBallMP1::SBallModelInfo CMorphBallMP1::skGlassModels[4] = {
    {"SamusSpiderBallGlassCMDL", CStringHashedCase(rstl::string_l("Power"))},
    {"SamusGravitySpiderBallGlassCMDL", CStringHashedCase(rstl::string_l("Gravity"))},
    {"SamusSpiderBallGlassCMDL", CStringHashedCase(rstl::string_l("Varia"))},
    {"SamusPhazonBallGlassCMDL", CStringHashedCase(rstl::string_l(""))}};
const CMorphBallMP1::SBallModelInfo CMorphBallMP1::skBallIceModels[4] = {
    {"SamusBallFrozenCMDL", CStringHashedCase(rstl::string_l("Power"))},
    {"SamusBallFrozenCMDL", CStringHashedCase(rstl::string_l("Gravity"))},
    {"SamusBallFrozenCMDL", CStringHashedCase(rstl::string_l("Varia"))},
    {"SamusBallFrozenCMDL", CStringHashedCase(rstl::string_l(""))}};

// Linear, what the game's startup code makes of its colors.
static inline CColor4f linear(uchar r, uchar g, uchar b, uchar a) {
  return CGraphicsMath::SRGB_To_Linear(CColor4f::FromBytes(r, g, b, a));
}

const CColor4f CMorphBallMP1::skBallNormalSwooshColors[5] = {
    linear(128, 94, 15, 255),
    linear(66, 127, 166, 255),
    linear(53, 128, 69, 255),
    linear(52, 65, 217, 255),
    linear(83, 38, 38, 255),
};
const CColor4f CMorphBallMP1::skBallBoostedSwooshColors[5] = {
    linear(166, 83, 0, 255),
    linear(96, 153, 242, 255),
    linear(84, 204, 110, 255),
    linear(94, 107, 255, 255),
    linear(160, 25, 25, 255),
};
const CColor4f CMorphBallMP1::skBallBoostedHullGlowColors[5] = {
    CGraphicsMath::SRGB_To_Linear(CColor4f(1.f, 1.f, 0.4f, 1.f)),
    linear(67, 159, 217, 255),
    linear(60, 150, 30, 255),
    linear(96, 51, 255, 255),
    linear(255, 60, 0, 255),
};
const CColor4f CMorphBallMP1::skBallLightningSwooshColors[5] = {
    linear(102, 196, 255, 255),
    linear(102, 196, 255, 255),
    linear(255, 204, 0, 255),
    linear(255, 204, 0, 255),
    linear(255, 213, 25, 255),
};
const CColor4f CMorphBallMP1::skBallLightColors[5] = {
    linear(194, 126, 16, 255),
    linear(102, 196, 255, 255),
    linear(96, 255, 144, 255),
    linear(51, 51, 255, 255),
    linear(255, 128, 128, 255),
};
rstl::reserved_vector< CMorphBallMP1::EBallParticleWake, 33 > CMorphBallMP1::mMaterialToWakeIndex;

static const CGuid skTransitionFlashColorVariable("256a3183-6c29-4058-be0c-2edcc99ebc25");

static const CMaterialFilterMP1 skSpringMaterialFilter =
    CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid, kMT_Platform),
                                           CMaterialListMP1(kMT_Player, kMT_Character, kMT_NoPlayerCollision));
static const CIncludeExcludeCollisionFilterMP1 skSolidFilter(CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid, kMT_Platform), CMaterialListMP1(kMT_Player)));
static const CIncludeExcludeCollisionFilterMP1 skSpringFilter(CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid, kMT_Platform), CMaterialListMP1(kMT_Player, kMT_Character, kMT_NoPlayerCollision)));

// Neither lets them finish nor brings them back: a guess.
static const NScriptEffect::EStopBehavior skKillAtOnce = NScriptEffect::EStopBehavior(2);

// What goes around the player on the way to or from the ball, by the color of its glow.
static const CMorphBallMP1::SBallModelInfo skTransitionShells[5] = {
    {"MorphBallTransitionAdditiveShell", CAnimResMPT::skDefaultCharacter},
    {"VariaMorphBallTransitionAdditiveShell", CAnimResMPT::skDefaultCharacter},
    {"SpiderBallTransitionAdditiveShell", CAnimResMPT::skDefaultCharacter},
    {"GravitySpiderBallTransitionAdditiveShell", CAnimResMPT::skDefaultCharacter},
    {"PhazonSpiderBallTransitionAdditiveShell", CAnimResMPT::skDefaultCharacter}};

// How near the ball has to be to a track to touch it. The constructor sets it.
static float sSpiderTouchDistance;

// By material.
static const CObjectId* kBallRollSounds[33] = {
    &gkInvalidAssetId, &gkInvalidAssetId, &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_rollgravel_lp_00_looped,
    &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_rollglass_lp_00_looped, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_rollgras_lp_00_looped, &NMP1AudioSounds::SFXsam_b_rolllice_lp_00_looped,
    &NMP1AudioSounds::SFXsam_b_rollllava_lp_00_looped, &NMP1AudioSounds::SFXsam_b_rolllcrus_lp_00_looped,
    &NMP1AudioSounds::SFXsam_b_rollorg_lp_00_looped, &NMP1AudioSounds::SFXsam_b_rollmetl_lp_00_looped,
    &NMP1AudioSounds::SFXsam_b_rollgrat_lp_00_looped, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_rollmud_lp_00_looped, &NMP1AudioSounds::SFXsam_b_rollorg_lp_00_looped,
    &NMP1AudioSounds::SFXsam_b_rollphaz_lp_00_looped, &NMP1AudioSounds::SFXsam_b_rollglass_lp_00_looped,
    &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_rollmetl_lp_00_looped, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_rollgravel_lp_00_looped, &NMP1AudioSounds::SFXsam_b_rollorg_lp_00_looped,
    &NMP1AudioSounds::SFXsam_b_rollmetl_lp_00_looped, &NMP1AudioSounds::SFXsam_b_rolllsnow_lp_00_looped,
    &NMP1AudioSounds::SFXsam_b_rollmetl_lp_00_looped, &NMP1AudioSounds::SFXsam_b_rolllston_lp_00_looped,
    &NMP1AudioSounds::SFXsam_b_rollwood_lp_00_looped, &gkInvalidAssetId, &gkInvalidAssetId, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_rollwood_lp_00_looped,
};
static const CObjectId* kBallLandSounds[33] = {
    &gkInvalidAssetId, &gkInvalidAssetId, &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_mlanddrt_00_oneshot,
    &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_mlandglass_00_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_mlandgrs_00_oneshot, &NMP1AudioSounds::SFXsam_b_mlandice_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_mlandcrs_00_oneshot, &NMP1AudioSounds::SFXsam_b_mlandcrs_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_mlandorg_00_oneshot, &NMP1AudioSounds::SFXsam_b_mlandmtl_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_mlandgrt_00_oneshot, &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_mlandmud_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_mlandorg_00_oneshot, &NMP1AudioSounds::SFXsam_b_mlandphz_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_mlandglass_00_oneshot, &gkInvalidAssetId,
    &NMP1AudioSounds::SFXsam_b_mlandmtl_00_oneshot, &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_landsand_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_mlandorg_00_oneshot, &NMP1AudioSounds::SFXsam_b_mlandmtl_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_mlandsnw_00_oneshot, &NMP1AudioSounds::SFXsam_b_mlandmtl_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_mlandstn_00_oneshot, &NMP1AudioSounds::SFXsam_b_mlandwoo_00_oneshot, &gkInvalidAssetId,
    &gkInvalidAssetId, &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_mlandwoo_00_oneshot,
};

// The GameCube game's ball center, over the player's position: its up is z and its x points the other way.
static inline CVector3f BallOffset(float up) { return CVector3f(-0.f, up + 0.f, 0.f); }

static inline CVector3f GetBallPos(const CPlayerMP1& player) {
  return player.GetTranslation() + BallOffset(gpTweakPlayer->GetPlayerBallHalfExtent());
}

static inline CTransform4f BallToWorld(const CPlayerMP1& player) {
  return CTransform4f::Translate(GetBallPos(player)) * player.GetTransform().GetRotation();
}

static inline float GetAnalogInput(const CStateManager& mgr, const CFinalInput& input,
                                   NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetAnalogInput(NControlCommands::GetDataEnumValueForCommand(command),
                                              input, CCommandFrame::kFM_Filtered);
}

static inline CVector2f ReadControllerMovement(const CStateManager& mgr, const CFinalInput& input) {
  const float forward = GetAnalogInput(mgr, input, NControlCommands::kC_BallRight) -
                        GetAnalogInput(mgr, input, NControlCommands::kC_BallLeft);
  const float right = GetAnalogInput(mgr, input, NControlCommands::kC_BallBackward) -
                      GetAnalogInput(mgr, input, NControlCommands::kC_BallForward);
  return CVector2f(right, forward);
}

static inline CTransform4f MakeIdentity() {
  return CTransform4f(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f);
}

static inline CModelDataMP1::EWhichModel NormalModel() { return NModelDataMP1::kWM_Normal; }

float CMorphBallMP1::GetBallRadius() const { return gpTweakPlayer->GetPlayerBallHalfExtent(); }

float CMorphBallMP1::GetBallTouchRadius() const { return gpTweakBall->GetBallTouchRadius(); }

float CMorphBallMP1::ForwardInput(const CStateManager& mgr, const CFinalInput& input) const {
  if (!IsMovementAllowed()) {
    return 0.f;
  }
  return GetAnalogInput(mgr, input, NControlCommands::kC_BallRight) -
         GetAnalogInput(mgr, input, NControlCommands::kC_BallLeft);
}

bool CMorphBallMP1::IsMovementAllowed() const {
  if (mPlayer.GetMorphBallTransitionState()) {
    return false;
  }
  return !(mDisableControlCooldown > 0.f);
}

void CMorphBallMP1::CheckSpringBallJump(const CFinalInput& input, CStateManager& mgr) {
  const NPlayer::EPlayerMovementState state = mPlayer.GetPlayerMovementState();
  if ((state != NPlayer::kMS_OnGround && state != NPlayer::kMS_FallingMorphed) ||
      mPlayer.GetSurfaceRestraint() == CPlayerMP1::kSR_Shrubbery || !IsMovementAllowed()) {
    return;
  }
  if (GameLogicMP1(mgr).GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_MorphBallBombs) &&
      mPlayer.GetAttachedActor() == kInvalidUniqueId &&
      !(mPlayer.GetEnergyDrain().GetEnergyDrainIntensity() > 0.f) &&
      mgr.GetCommandFrame().GetDigitalPressedInput(
          NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_SpringBall), input,
          CCommandFrame::kFM_Filtered) &&
      CheckGroundUnderBallForSpring(mgr)) {
    SpringBallJump(mgr);
    mPlayer.StartBallJump();
  }
}

void CMorphBallMP1::SetDisableSpiderBallTime(float time) { mDisableSpiderBallTime = time; }

float CMorphBallMP1::GetDisableSpiderBallTime() const { return mDisableSpiderBallTime; }

void CMorphBallMP1::SetTimeSinceBombJump(float time) { mTimeSinceBombJump = time; }

void CMorphBallMP1::SetSpiderBallSwingingState(bool active) {
  if (mSpiderBallSwinging != active) {
    ResetSpiderBallSwingControllerMovementTimer();
    mSpiderSwingInAir = true;
  }
  mSpiderBallSwinging = active;
}

bool CMorphBallMP1::CheckForSwitchToSpiderBallSwinging(CStateManager& mgr) const {
  if (!mTouchingSpider) {
    return false;
  }
  if (mSpiderPullMovement == 1.f) {
    if (!mSpiderBallSwinging) {
      return false;
    }
    CVector3f closestPoint = CVector3f(0.f, 0.f, 0.f);
    CVector3f interpDelta = CVector3f(0.f, 0.f, 0.f);
    CVector3f delta = CVector3f(0.f, 0.f, 0.f);
    CVector3f normal = CVector3f(0.f, 0.f, 0.f);
    float distance = 0.f;
    bool isSurface;
    CTransform4f surfaceXf = MakeIdentity();
    if (FindClosestSpiderBallWaypoint(mgr, GetBallToWorld().GetTranslation(), closestPoint, interpDelta, delta,
                                      distance, normal, isSurface, surfaceXf) &&
        distance < 2.1f) {
      return false;
    }
    return true;
  }
  if (mSpiderBallSwinging) {
    return true;
  }
  return __builtin_fabsf(mPlayerToSpiderNormal.GetY()) > 0.9f;
}

float CMorphBallMP1::GetSpiderBallControllerMovement(const CStateManager& mgr, const CFinalInput& input) const {
  if (!IsMovementAllowed()) {
    return 0.f;
  }
  const CVector2f movement = ReadControllerMovement(mgr, input);
  const float angle = float(atan2(double(movement.GetY()), double(movement.GetX()))) * 57.295776f;
  const float magnitude = CMath::SqrtF(movement.GetY() * movement.GetY() + movement.GetX() * movement.GetX());
  if (angle > -35.f && angle < 125.f) {
    return magnitude;
  }
  if (angle > 145.f || angle < -55.f) {
    return -magnitude;
  }
  return 0.f;
}

void CMorphBallMP1::UpdateSpiderBallSwingControllerMovementTimer(float movement, float dt) {
  if (__builtin_fabsf(movement) < 0.05f) {
    ResetSpiderBallSwingControllerMovementTimer();
    return;
  }
  const float dir = movement >= 0.f ? 1.f : -1.f;
  if (dir != mSwingControlDir) {
    mSwingControlTime = 0.f;
    mSwingControlDir = dir;
  } else {
    mSwingControlTime += dt;
  }
}

float CMorphBallMP1::GetSpiderBallSwingControllerMovementScalar() const {
  if (mSwingControlTime < 1.2f) {
    return 1.f;
  }
  return CMath::NeonMax((2.4f - mSwingControlTime) / 1.2f, 0.f);
}

CVector3f CMorphBallMP1::GetSpiderBallControllerMovementWR(const CFinalInput& input, const CStateManager& mgr) const {
  if (!IsMovementAllowed()) {
    return CVector3f(0.f, 0.f, 0.f);
  }
  return MakeControllerMovementWR_Right_Forward(ReadControllerMovement(mgr, input), mgr);
}

CTransform4f CMorphBallMP1::GetCameraTransform(const CStateManager& mgr) {
  return mgr.GetDisplayManager()->GetCameraManager()->GetCurrentCamera(mgr)->GetTransform();
}

CVector3f CMorphBallMP1::MakeControllerMovementWR_Right_Forward(const CVector2f& movement, const CStateManager& mgr) {
  const CTransform4f& xf = mgr.GetDisplayManager()->GetCameraManager()->GetCurrentCamera(mgr)->GetTransform();
  return movement.GetY() * xf.GetColumn(1) - movement.GetX() * xf.GetColumn(0);
}

CVector3f CMorphBallMP1::MakeControllerMovementWR_Right_Up(const CVector2f& movement, const CStateManager& mgr) {
  const CTransform4f& xf = mgr.GetDisplayManager()->GetCameraManager()->GetCurrentCamera(mgr)->GetTransform();
  return movement.GetY() * xf.GetColumn(2) - movement.GetX() * xf.GetColumn(0);
}

CVector2f CMorphBallMP1::GetControllerMovement(const CStateManager& mgr, const CFinalInput& input) const {
  if (!IsMovementAllowed()) {
    return CVector2f(0.f, 0.f);
  }
  return ReadControllerMovement(mgr, input);
}

void CMorphBallMP1::ResetSpiderBallRollCachedMovementDirection() {
  mSpiderTrackForceMag = 0.f;
  mSpiderViewControlMag = 0.f;
  mNormSpiderSurfaceForces = CVector2f(0.f, 0.f);
  mSpiderForcesReset = true;
}

CTransform4f CMorphBallMP1::GetBallToWorld() const { return BallToWorld(mPlayer); }

CVector2f CMorphBallMP1::CalculateSpiderBallAttractionSurfaceForces(const CFinalInput& input, CStateManager& mgr,
                                                                    const CTransform4f& surfaceXf) const {
  float forward = ForwardInput(mgr, input);
  float turn = BallTurnInput(mgr, input);
  turn = __builtin_fabsf(turn) < 0.1f ? 0.f : turn * 45000.f;
  forward = __builtin_fabsf(forward) < 0.1f ? 0.f : forward * 45000.f;
  if (forward != 0.f || turn != 0.f) {
    return CVector2f(-turn, forward);
  }
  return CVector2f(0.f, 0.f);
}

float CMorphBallMP1::BallTurnInput(const CStateManager& mgr, const CFinalInput& input) const {
  if (!IsMovementAllowed()) {
    return 0.f;
  }
  return GetAnalogInput(mgr, input, NControlCommands::kC_BallForward) -
         GetAnalogInput(mgr, input, NControlCommands::kC_BallBackward);
}

void CMorphBallMP1::ResetSpiderBallSwingControllerMovementTimer() {
  mSwingControlDir = 0.f;
  mSwingControlTime = 0.f;
}

void CMorphBallMP1::CreateSpiderBallParticles(const CVector3f& ballPos, const CVector3f& trackPoint) {
  mSpiderBallMagnetEffectGen->SetParticleEmission(true, CParticleGen::kR_Yes);
  CVector3f step = trackPoint - ballPos;
  const float distance = step.Magnitude();
  const int count = int(distance / 0.2f + 1.f);
  step *= 1.f / float(count);
  for (int i = int(distance / 2.1f * 8.f); i >= 0; --i) {
    CVector3f pos = ballPos;
    for (int j = 0; j < count; ++j) {
      NParticleUtilsMP1::elementgen_set_translation(*mSpiderBallMagnetEffectGen, pos);
      NParticleUtilsMP1::elementgen_force_particle_creation_after_external_transform_data_was_set(
          *mSpiderBallMagnetEffectGen, 1);
      pos += step;
    }
  }
  mSpiderBallMagnetEffectGen->SetParticleEmission(false, CParticleGen::kR_Yes);
}

float CMorphBallMP1::ComputeMaxSpeed(CStateManager& mgr) const {
  if (GetIsInHalfPipeMode()) {
    return CMath::NeonMin(mPlayer.GetSpeed(mgr) * 1.5f, 95.f);
  }
  const float factor = mPlayer.GetPlayerMovementState() == NPlayer::kMS_OnGround ? 0.87f : 1.f;
  return factor * gpTweakBall->GetBallTranslationMaxSpeed(mPlayer.GetSurfaceRestraint());
}

bool CMorphBallMP1::GetIsInHalfPipeMode() const { return mInHalfPipeMode; }

bool CMorphBallMP1::GetIsInHalfPipeModeInAir() const { return mInHalfPipeModeInAir; }

void CMorphBallMP1::DisableHalfPipeStatus() {
  SetIsInHalfPipeMode(false);
  SetIsInHalfPipeModeInAir(false);
  SetTouchedHalfPipeRecently(false);
  mTouchHalfPipeCooldown = 0.f;
  mDisableControlCooldown = 0.f;
  mPlayer.SetCollisionAccuracyModifier(1.f);
  mPrevHalfPipeNormal = CVector3f(0.f, 0.f, 0.f);
  mHalfPipeNormal = CVector3f(0.f, 0.f, 0.f);
}

bool CMorphBallMP1::GetTouchedHalfPipeRecently() const { return mTouchedHalfPipeRecently; }

CTransform4f CMorphBallMP1::GetSwooshToWorld() const {
  const CVector3f right = mPlayer.GetTransform().GetColumn(0);
  CVector3f up = CVector3f::Cross(mPlayer.GetLookDir(), right);
  if (up.IsNormalizable()) {
    up.Normalize();
    const CVector3f forward = CVector3f::Cross(right, up).AsNormalized();
    return CTransform4f::FromColumns(right, up, forward, GetBallPos(mPlayer)) *
           CTransform4f::RotateZ(CRelAngle::FromRadians(mBallTiltAngle));
  }
  return CTransform4f::Translate(GetBallPos(mPlayer)) * mSurfaceToWorld.GetRotation() *
         CTransform4f::RotateZ(CRelAngle::FromRadians(mBallTiltAngle));
}

CVector3f CMorphBallMP1::GetBallCenter() const {
  return mPlayer.GetTranslation() + mPlayer.GetPrimitiveOffset() + CVector3f(0.f, mRadius + 0.f, 0.f);
}

CTransform4f CMorphBallMP1::CalculateSurfaceToWorld(const CVector3f& trackNormal, const CVector3f& trackPoint,
                                                    const CVector3f& ballDir) const {
  if (ballDir.IsNormalizable()) {
    const CVector3f forward = ballDir.AsNormalized();
    CVector3f right = CVector3f::Cross(ballDir, trackNormal);
    if (right.IsNormalizable()) {
      right.Normalize();
      const CVector3f up = CVector3f::Cross(right, forward).AsNormalized();
      return CTransform4f::FromColumns(-right, up, forward, trackPoint + BallOffset(0.f));
    }
  }
  return MakeIdentity();
}

bool CMorphBallMP1::CalculateBallContactInfo(CVector3f& normal, CVector3f& point) const {
  if (mCollisionInfos.GetImpacts().size() == 0) {
    return false;
  }
  const CCollisionImpact& impact = mCollisionInfos.GetImpact(0);
  normal = impact.GetOtherContact(mPlayer.GetUniqueId()).GetNormal();
  point = impact.GetContact(mPlayer.GetUniqueId()).GetCollisionPoint(mCollisionInfos);
  return true;
}

bool CMorphBallMP1::BallCloseToCollision(const CStateManager& mgr, float dist, const ICollisionFilter& filter) const {
  // Not GetBallPos: here x isn't turned around, so a zero has no sign.
  const CSphere sphere(
      mPlayer.GetTranslation() + CVector3f(0.f, gpTweakPlayer->GetPlayerBallHalfExtent() + 0.f, 0.f), dist);
  return NPhysicsCollision::GetCollisionWithWorld_Boolean(*mgr.PhysicsWorld(), sphere, filter);
}

void CMorphBallMP1::UpdateHalfPipeStatus(CStateManager& mgr, float dt) {
  mTouchHalfPipeCooldown = CMath::NeonMax(mTouchHalfPipeCooldown - dt, 0.f);
  mTouchHalfPipeRecentCooldown = CMath::NeonMax(mTouchHalfPipeRecentCooldown - dt, 0.f);
  if (mTouchHalfPipeCooldown > 0.f) {
    const rstl::optional_object< float > liftSpeed = mLiftSpeedAvg.GetAverage();
    if (liftSpeed.valid() && (*liftSpeed > 25.f || (*liftSpeed > 4.5f && GetIsInHalfPipeMode()))) {
      SetIsInHalfPipeMode(true);
      SetIsInHalfPipeModeInAir(!mBallCloseToCollision);
      SetTouchedHalfPipeRecently(mTouchHalfPipeRecentCooldown > 0.f);
      if (GetIsInHalfPipeModeInAir()) {
        mPrevHalfPipeNormal = CVector3f(0.f, 0.f, 0.f);
        mHalfPipeNormal = CVector3f(0.f, 0.f, 0.f);
      }
    } else {
      DisableHalfPipeStatus();
    }
  } else {
    DisableHalfPipeStatus();
  }
  mPlayer.SetCollisionAccuracyModifier(GetIsInHalfPipeMode() ? 10.f : 1.f);
}

void CMorphBallMP1::SwitchToTire() {
  mTireMode = true;
  mTireInterpolating = true;
  mBallTiltAngle = 0.f;
  mTireInterpSpeed = 1.f;
}

void CMorphBallMP1::SwitchToMarble() {
  const CVector3f axis = mPlayer.GetTransform().TransposeRotate(mPlayer.GetLookDir());
  const CQuaternion tilt = CQuaternion::AxisAngle(CUnitVector3f(axis), CRelAngle::FromRadians(mBallTiltAngle));
  mPlayer.SetTransform(mPlayer.GetTransform() * tilt.BuildTransform4f());
  mTireMode = false;
  mTireInterpolating = true;
  mTireInterpSpeed = -1.f;
}

float CMorphBallMP1::CalculateSurfaceFriction() const {
  float friction = gpTweakBall->GetBallTranslationFriction(mPlayer.GetSurfaceRestraint()) * 0.87f;
  if (mPlayer.GetAttachedActor() != kInvalidUniqueId) {
    friction *= 2.f;
  }
  const int drainSources = mPlayer.GetEnergyDrain().GetEnergyDrainSources().size();
  if (drainSources > 0) {
    friction *= float(drainSources) * 1.5f;
  }
  return friction;
}

void CMorphBallMP1::ApplyFriction(CStateManager& mgr, float friction) {
  CVector3f velocity = mPlayer.GetVelocityWR(mgr);
  if (velocity.Magnitude() > friction) {
    velocity = velocity.AsNormalized() * (velocity.Magnitude() - friction);
  } else {
    velocity = CVector3f(0.f, 0.f, 0.f);
  }
  mPlayer.SetVelocityWR(mgr, velocity);
}

void CMorphBallMP1::DampLinearAndAngularVelocities(CStateManager& mgr, float linDamp, float angDamp, float dt) {
  CVector3f velocity = mPlayer.GetVelocityWR(mgr);
  velocity *= powf(1.f - linDamp, dt * 60.f);
  mPlayer.SetVelocityWR(mgr, velocity);
  CVector3f angularVelocity = mPlayer.GetAngularVelocityWR(mgr);
  angularVelocity *= powf(1.f - angDamp, dt * 60.f);
  mPlayer.SetAngularVelocityWR(mgr, static_cast< const CAxisAngle& >(angularVelocity));
}

void CMorphBallMP1::ApplyGravity(CStateManager& mgr) {
  if (mPlayer.CheckSubmerged() && !GameLogicMP1(mgr).GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_GravitySuit)) {
    mPlayer.SetConstantForceWR(mgr, CVector3f(0.f, mPlayer.GetMass(mgr) * gpTweakBall->GetBallWaterGravity(), 0.f));
  } else {
    mPlayer.SetConstantForceWR(mgr, CVector3f(0.f, mPlayer.GetMass(mgr) * gpTweakBall->GetBallGravity(), 0.f));
  }
}

void CMorphBallMP1::DeleteLight(CStateManager& mgr) {
  for (int i = 0; i < 5; ++i) {
    if (mBallInnerGlowGens[i].get() != nullptr) {
      mBallInnerGlowGens[i]->EnableSystemLights(false);
    }
  }
}

void CMorphBallMP1::StopRollingSounds() {
  if (mRollSfx.IsValid()) {
    mRollSfx.Stop();
    mRollSfx.SetNull();
  }
  if (mSpiderSfx.IsValid()) {
    mSpiderSfx.Stop();
    mSpiderSfx = CAudioHandle();
  }
}

void CMorphBallMP1::SetBallLightActive(CStateManager& mgr, bool active) {
  if (active) {
    for (int i = 0; i < 5; ++i) {
      if (mBallInnerGlowGens[i].get() != nullptr) {
        mBallInnerGlowGens[i]->EnableSystemLights(mBallGlowColorIdx == i);
      }
    }
  } else {
    DeleteLight(mgr);
  }
}

float CMorphBallMP1::GetMorphBallModelHeight() const {
  const CAABox bounds = mBallModel->GetBounds();
  return bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY();
}

void CMorphBallMP1::ResetTransitionToMorphBallRotation() { mTransitionRotation = CVector3f(0.f, 0.f, 0.f); }

void CMorphBallMP1::StopParticleWakes() {
  mWallSparkEffect->Stop(NScriptEffect::kSB_Reset);
  if (x20e0_.get() != nullptr) {
    x20e0_->Stop(NScriptEffect::kSB_Reset);
  }
  if (x20e8_.get() != nullptr) {
    x20e8_->Stop(NScriptEffect::kSB_Reset);
  }
  if (x20f0_.get() != nullptr) {
    x20f0_->Stop(NScriptEffect::kSB_Reset);
  }
  mWakeEffectModules[7]->Stop(NScriptEffect::kSB_Reset);
  StopActiveSurfaceWake();
}

void CMorphBallMP1::LeaveMorphBallState(CStateManager& mgr) {
  LeaveBoosting();
  CancelBoosting();
  ResetTransitionToMorphBallRotation();
  mBoostSfx.Stop();
  StopParticleWakes();
  mSpiderBallState = kSBS_Inactive;
}

void CMorphBallMP1::LeaveBoosting() {
  if (mInBoost) {
    mBoostChargeTime = 0.f;
    mTimeNotInBoost = 0.f;
  }
  mInBoost = false;
  mBoostDrainTime = 0.f;
}

void CMorphBallMP1::StopActiveSurfaceWake() {
  if (mWakeEffectIdx != -1) {
    mWakeEffectModules[mWakeEffectIdx]->Stop(NScriptEffect::kSB_Reset);
    mWakeEffectStopped[mWakeEffectIdx] = true;
  }
}

void CMorphBallMP1::KillParticleWakes() {
  mWallSparkEffect->Stop(skKillAtOnce);
  if (x20e0_.get() != nullptr) {
    x20e0_->Stop(skKillAtOnce);
  }
  if (x20e8_.get() != nullptr) {
    x20e8_->Stop(skKillAtOnce);
  }
  if (x20f0_.get() != nullptr) {
    x20f0_->Stop(skKillAtOnce);
  }
  mWakeEffectModules[7]->Stop(skKillAtOnce);
  if (mWakeEffectIdx != -1) {
    mWakeEffectModules[mWakeEffectIdx]->Stop(skKillAtOnce);
  }
}

float CMorphBallMP1::GetBallNormalSwooshIntensity() const { return skBallNormalSwooshIntensity[mBallGlowColorIdx]; }

float CMorphBallMP1::GetBallBoostedSwooshIntensity() const { return skBallBoostedSwooshIntensity[mBallGlowColorIdx]; }

bool CMorphBallMP1::ShouldGenerateUnderLavaVFX(CStateManager& mgr, const CVector3f& pos, float& depth) const {
  depth = 0.f;
  if (!mPlayer.IsInFluid()) {
    return false;
  }
  const CScriptWaterMP1* const water =
      TCastToConstPtr< CScriptWaterMP1 >(GameLogicMP1(mgr).GetObjectById(mPlayer.InFluidId()));
  if (water == nullptr) {
    return false;
  }
  const CFluidPlaneMP1::EFluidType type = water->FluidPlane().GetFluidType();
  if (type != CFluidPlaneMP1::kFT_ThickLava && type != CFluidPlaneMP1::kFT_Lava) {
    return false;
  }
  depth = water->GetTriggerBoundsWR().GetMaxPoint().GetY() - pos.GetY();
  return true;
}

rstl::single_ptr< CElementGen >& CMorphBallMP1::BallInnerGlow() { return mBallInnerGlowGens[mBallGlowColorIdx]; }

void CMorphBallMP1::UpdateMorphBallTransitionFlash(CStateManager& mgr, float dt) {
  if (mMorphBallTransitionFlashGen.get() == nullptr && mTransitionFlashRequested && mMorphBallTransitionFlash.IsLoaded()) {
    CGameArea& area = *mPlayer.GetOwnerGOC()->EntityGOC()->GetArea();
    mMorphBallTransitionFlashGen.reset(NParticleUtilsMP1::elementgen_build(
        TLockedToken< CGenDescription >(mMorphBallTransitionFlash), area.GetSceneProxy(),
        NParticleUtilsMP1::build_params(mgr, area, &mPlayer, mPlayer.GetParticleData())));
    NParticleUtilsMP1::elementgen_set_orientation(*mMorphBallTransitionFlashGen, mPlayer.GetTransform().GetRotation());
    const CParticleVariablesDescription* const variables =
        mMorphBallTransitionFlashGen->mParticleVariables.GetDescription();
    if (variables != nullptr) {
      mTransitionFlashColor = variables->GetColorHandle(skTransitionFlashColorVariable);
    }
  }
  if (mMorphBallTransitionFlashGen.get() != nullptr) {
    if (mMorphBallTransitionFlashGen->IsSystemDeletable()) {
      mMorphBallTransitionFlashGen.reset(nullptr);
      mMorphBallTransitionFlash.Unlock();
      mTransitionFlashRequested = false;
    } else {
      NParticleUtilsMP1::elementgen_set_global_translation(*mMorphBallTransitionFlashGen,
                                                           GetBallToWorld().GetTranslation());
      mMorphBallTransitionFlashGen->Update(dt, NParticle::TUpdateFlags(1));
    }
  }
}

void CMorphBallMP1::UpdateMorphBallIceBreak(CStateManager& mgr, float dt) {
  if (mMorphBallIceBreakGen.get() != nullptr) {
    if (mMorphBallIceBreakGen->IsSystemDeletable()) {
      mMorphBallIceBreakGen.reset(nullptr);
      mMorphBallIceBreak.Unlock();
      return;
    }
    NParticleUtilsMP1::elementgen_set_global_translation(*mMorphBallIceBreakGen, GetBallToWorld().GetTranslation());
    mMorphBallIceBreakGen->Update(dt, NParticle::TUpdateFlags(1));
  }
}

bool CMorphBallMP1::IsMorphBallTransitionFlashValid() const { return mMorphBallTransitionFlashGen.get() != nullptr; }

CColor4i CMorphBallMP1::GetBallLightColor() const { return CColor4i::FromColor4f(skBallLightColors[mBallGlowColorIdx]); }

float CMorphBallMP1::GetInnerGlowNormalIntensityPrimary(EFluidState state) const {
  return skInnerGlowNormalIntensityPrimary[mBallGlowColorIdx][state];
}

float CMorphBallMP1::GetInnerGlowBoostedIntensityPrimary(EFluidState state) const {
  return skInnerGlowBoostedIntensityPrimary[mBallGlowColorIdx][state];
}

float CMorphBallMP1::GetInnerGlowNormalLightIntensity(EFluidState state) const {
  return skInnerGlowNormalLightIntensity[mBallGlowColorIdx][state];
}

float CMorphBallMP1::GetInnerGlowBoostedLightIntensity(EFluidState state) const {
  return skInnerGlowBoostedLightIntensity[mBallGlowColorIdx][state];
}

float CMorphBallMP1::GetInnerGlowNormalLightRadius(EFluidState state) const {
  return skInnerGlowNormalLightRadius[mBallGlowColorIdx][state];
}

float CMorphBallMP1::GetInnerGlowBoostedLightRadius(EFluidState state) const {
  return skInnerGlowBoostedLightRadius[mBallGlowColorIdx][state];
}

float CMorphBallMP1::GetInnerGlowNormalLightInnerRadius(EFluidState state) const {
  return skInnerGlowNormalLightInnerRadius[mBallGlowColorIdx][state];
}

float CMorphBallMP1::GetInnerGlowBoostedLightInnerRadius(EFluidState state) const {
  return skInnerGlowBoostedLightInnerRadius[mBallGlowColorIdx][state];
}

float CMorphBallMP1::GetInnerGlowNormalLightInnerAngle(EFluidState state) const {
  return skInnerGlowNormalLightInnerAngle[mBallGlowColorIdx][state];
}

float CMorphBallMP1::GetInnerGlowBoostedLightInnerAngle(EFluidState state) const {
  return skInnerGlowBoostedLightInnerAngle[mBallGlowColorIdx][state];
}

float CMorphBallMP1::GetInnerGlowNormalLightOuterAngle(EFluidState state) const {
  return skInnerGlowNormalLightOuterAngle[mBallGlowColorIdx][state];
}

float CMorphBallMP1::GetInnerGlowBoostedLightOuterAngle(EFluidState state) const {
  return skInnerGlowBoostedLightOuterAngle[mBallGlowColorIdx][state];
}

CMorphBallMP1::CParticleVariableHandles& CMorphBallMP1::BallInnerGlowParticleHandles() {
  return mBallInnerGlowHandles[mBallGlowColorIdx];
}

CMorphBallMP1::EBallBoostState CMorphBallMP1::GetBallBoostState() const { return mBoostState; }

void CMorphBallMP1::SpinToSpeed(CStateManager& mgr, float holdMag, const CVector3f& torque, float dt) {
  const CVector3f angularVelocity = mPlayer.GetAngularVelocityWR(mgr);
  mPlayer.ApplyTorqueWR(mgr, (holdMag - angularVelocity.Magnitude()) * dt * torque);
}

float CMorphBallMP1::GetMinimumAlignmentSpeed() const {
  return mSpiderBallState == kSBS_Active ? 0.f : gpTweakBall->GetMinimumAlignmentSpeed();
}

CTransform4f CMorphBallMP1::GetPrimitiveTransform() const {
  return CTransform4f::Translate(mPlayer.GetTranslation() + mPlayer.GetPrimitiveOffset());
}

float CMorphBallMP1::GetBallDamagedHullFlashIntensity() const {
  return skBallDamagedHullFlashIntensities[mBallGlowColorIdx];
}

CColor4f CMorphBallMP1::GetBallBoostedHullGlowColor() const { return skBallBoostedHullGlowColors[mBallGlowColorIdx]; }

float CMorphBallMP1::GetBallBoostedHullGlowIntensity() const { return skBallBoostedHullGlowIntensities[mBallGlowColorIdx]; }

void CMorphBallMP1::RenderDamageEffects(const CStateManager& mgr, const CTransform4f& xf) const {
  CRandom16 random(99);
  const CModelFlagsMPT flags = CModelFlagsMPT::Additive(CMath::Clamp(0.f, mDamageEffect * 0.1f * 5.f, 1.f))
                                   .DepthCompareUpdate(true, false);
  const float x = random.Float();
  const float y = random.Float();
  const float z = random.Float();
  const float magnitude =
      CMath::FastSinR(random.Float() * 3.1415927f + mDamageTime * 30.f) * mDamageEffect * 0.15f;
  mLowPolyBallModels[0]->Render(*GameLogicMP1(mgr).RenderCommandState(), NormalModel(),
                                xf * CTransform4f::Translate(CVector3f(x, y, z) * magnitude), flags, nullptr);
}

CColor4i CMorphBallMP1::GetBallNormalSwooshColor() const {
  return CColor4i::FromColor4f(skBallNormalSwooshColors[mBallGlowColorIdx]);
}

CColor4i CMorphBallMP1::GetBallBoostedSwooshColor() const {
  return CColor4i::FromColor4f(skBallBoostedSwooshColors[mBallGlowColorIdx]);
}

const rstl::single_ptr< CElementGen >& CMorphBallMP1::GetBallInnerGlow() const {
  return mBallInnerGlowGens[mBallGlowColorIdx];
}

void CMorphBallMP1::RenderMorphBallTransitionFlash(const CStateManager& mgr) const {
  if (mMorphBallTransitionFlashGen.get() != nullptr) {
    mMorphBallTransitionFlashGen->SetModulationColor(GetBallLightColor(), true);
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mMorphBallTransitionFlashGen, 1.f);
  }
}

void CMorphBallMP1::RenderMorphBallIceBreak(const CStateManager& mgr) const {
  if (mMorphBallIceBreakGen.get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mMorphBallIceBreakGen, 1.f);
  }
}

void CMorphBallMP1::UpdateTransitionToMorphBallRotation(CStateManager& mgr, float dt) {
  const CVector3f& velocity = mPlayer.GetVelocityWR(mgr);
  const float speed = CVector3f(velocity.GetX(), 0.f, velocity.GetZ()).Magnitude();
  const float angle = speed * dt / gpTweakPlayer->GetPlayerBallHalfExtent() + mTransitionRotation.Magnitude();
  mTransitionRotation = CVector3f(1.f, 0.f, 0.f) * angle;
}

void CMorphBallMP1::ResetMorphBallTransitionFlash() {
  mMorphBallTransitionFlash.Lock();
  mMorphBallTransitionFlashGen.reset(nullptr);
  mTransitionFlashRequested = true;
}

void CMorphBallMP1::ResetMorphBallIceBreak(CStateManager& mgr) {
  mMorphBallIceBreak.Lock();
  if (mMorphBallIceBreakGen.get() == nullptr && mMorphBallIceBreak.IsLoaded()) {
    CGameArea& area = *mPlayer.GetOwnerGOC()->EntityGOC()->GetArea();
    mMorphBallIceBreakGen.reset(NParticleUtilsMP1::elementgen_build(
        TLockedToken< CGenDescription >(mMorphBallIceBreak), area.GetSceneProxy(),
        NParticleUtilsMP1::build_params(mgr, area, &mPlayer, mPlayer.GetParticleData())));
    NParticleUtilsMP1::elementgen_set_orientation(*mMorphBallIceBreakGen, mPlayer.GetTransform().GetRotation());
  }
}

bool CMorphBallMP1::IsMorphBallIceBreakValid() const { return mMorphBallIceBreakGen.get() != nullptr; }

void CMorphBallMP1::SetIsInHalfPipeMode(bool inHalfPipe) { mInHalfPipeMode = inHalfPipe; }

void CMorphBallMP1::SetIsInHalfPipeModeInAir(bool inAir) { mInHalfPipeModeInAir = inAir; }

void CMorphBallMP1::SetTouchedHalfPipeRecently(bool touched) { mTouchedHalfPipeRecently = touched; }

void CMorphBallMP1::SetExitHalfPipeHack(bool active) { mExitHalfPipeHack = active; }

bool CMorphBallMP1::IsClimbable(const CCollisionContact& contact, const CCollisionInfoList& infos) const {
  if (__builtin_fabsf(contact.GetNormal().GetY()) < 0.7f) {
    const float above = GetBallToWorld().GetTranslation().GetY() - contact.GetCollisionPoint(infos).GetY();
    if (above > 0.1f && above < gpTweakPlayer->GetPlayerBallHalfExtent() - 0.05f) {
      return true;
    }
  }
  return false;
}

CObjectId CMorphBallMP1::GetRollSoundEffectForMaterial(const CCollisionMaterial& material) {
  CObjectId sound = CObjectId::Invalid();
  if (mPlayer.GetSelectFluidBallSound()) {
    sound = mPlayer.IsInLava() ? NMP1AudioSounds::SFXsam_b_rollllava_lp_00_looped
                               : NMP1AudioSounds::SFXsam_b_rollwatr_lp_00_looped;
  } else {
    sound = CPlayerMP1::SfxIdFromMaterial(material, kBallRollSounds, CObjectId::Invalid());
  }
  return sound;
}

void CMorphBallMP1::SetSoundEffectsMaterial(const CCollisionMaterial& material) {
  const CObjectId sound = GetRollSoundEffectForMaterial(material);
  if (sound != CObjectId::Invalid()) {
    if (mRollSfxId != sound && mRollSfx.IsValid()) {
      mRollSfx.Stop();
      mRollSfx.SetNull();
    }
    mRollSfxId = sound;
  }
  mLandSfxId = CPlayerMP1::SfxIdFromMaterial(material, kBallLandSounds, CObjectId::Invalid());
}

bool CMorphBallMP1::IsInFrustum(const CFrustumPlanes& planes) const {
  if (!mBallModel->HasModel()) {
    return false;
  }
  if (mBallModel->IsInFrustum(GetBallToWorld(), planes)) {
    return true;
  }
  if (mSlowBlueTailSwooshGen.get() != nullptr) {
    const rstl::optional_object< CAABox > bounds = NParticleUtilsMP1::swoosh_get_bounds(*mSlowBlueTailSwooshGen);
    if (mSlowBlueTailSwooshGen->GetModulationColor().GetAlpha() != 0 && bounds.valid() &&
        planes.BoxFrustumPlanesCheck(*bounds)) {
      return true;
    }
  }
  return false;
}

CPlayerMP1::ESurfaceRestraints CMorphBallMP1::MaterialToSurfaceRestraint(const CMaterialListMP1& material) const {
  if (material.HasMaterial(kMT_Ice)) {
    return CPlayerMP1::kSR_Ice;
  }
  if (material.HasMaterial(kMT_MudSlow)) {
    return CPlayerMP1::kSR_Organic;
  }
  return CPlayerMP1::kSR_Normal;
}

bool CMorphBallMP1::HasRoomToStepUp(CStateManager& mgr, const CVector3f& direction) const {
  const CVector3f flat(direction.GetX(), 0.f, direction.GetZ());
  if (flat.IsNormalizable()) {
    const CVector3f center = GetBallCenter();
    const CVector3f offset =
        gpTweakPlayer->GetPlayerBallHalfExtent() * (flat.AsNormalized() + CVector3f(0.f, 1.05f, 0.f));
    if (!NPhysicsCollision::GetCollisionWithWorld_Boolean(
            *mgr.PhysicsWorld(), CSphere(center + offset, gpTweakPlayer->GetPlayerBallHalfExtent()), skSolidFilter)) {
      return true;
    }
  }
  return false;
}

void CMorphBallMP1::Touch(CActorMP1& actor, CStateManager& mgr) {
  CPhysicsActorMP1* const physActor = TCastToPtr< CPhysicsActorMP1 >(actor);
  if (physActor == nullptr || !mInBoost) {
    return;
  }
  const float speed = (physActor->GetVelocityWR(mgr) - mPlayer.GetVelocityWR(mgr)).Magnitude();
  if (speed > gpTweakBall->GetBoostBallMinRelativeSpeedForDamage()) {
    static const CDamageInfoMP1 skBoostDamage(CWeaponModeMP1(kWT_BoostBall), 50000.f, 0.f, 0.f, CObjectId::Invalid(), 1.f,
                                             CDataEnumValue::Invalid(), false);
    GameLogicMP1(mgr).ApplyDamage(mgr, mPlayer.GetUniqueId(), actor.GetUniqueId(), mPlayer.GetUniqueId(), skBoostDamage,
                                  NStateManagerLogicDefaults::default_damage_filter(),
                                  NStateManagerLogicDefaults::default_knockback_dir(),
                                  rstl::optional_object< CVector3f >(), true);
  }
}

// Lava makes no splash.
static inline bool HasSplash(const CScriptWaterMP1& water) {
  const CFluidPlaneMP1::EFluidType type = water.FluidPlane().GetFluidType();
  return type != CFluidPlaneMP1::kFT_ThickLava && type != CFluidPlaneMP1::kFT_Lava;
}

void CMorphBallMP1::FluidFXThink(CActorMP1::EFluidState state, CScriptWaterMP1& water, CStateManager& mgr) {
  CFluidPlaneManagerMP1& fluids = *GameLogicMP1(mgr).GetFluidPlaneManager();
  const float speed = mPlayer.GetFlatMoveSpeed();
  const float x = mPlayer.GetTransform().GetColumn(3).GetX();
  const float z = mPlayer.GetTransform().GetColumn(3).GetZ();
  const CVector3f pos(x, water.GetTriggerBoundsWR().GetMaxPoint().GetY(), z);
  const float maxSpeed = mPlayer.GetBallMaxVelocity();
  const float splashSpeed = CMath::FastMin(8.f, maxSpeed - 0.1f);
  if (speed >= splashSpeed && fluids.GetLastSplashDeltaTime(mPlayer.GetUniqueId()) >=
                                  (maxSpeed - speed) / (maxSpeed - splashSpeed) * 0.1f) {
    fluids.CreateSplash(mPlayer.GetUniqueId(), mgr, water, pos, 0.3f, state == CActorMP1::kFS_EnteredFluid,
                        HasSplash(water));
  }
  if (speed >= 0.2f) {
    const float rippleTime = fluids.GetLastRippleDeltaTime(mPlayer.GetUniqueId());
    const float interval =
        speed <= 15.f
            ? 0.13f
            : CMath::NeonMax((speed - 15.f) * -0.029999994f / (mPlayer.GetBallMaxVelocity() - speed) + 0.13f, 0.1f);
    if (rippleTime >= interval) {
      water.FluidPlane().CreateRipple(mPlayer.GetUniqueId(), pos, speed * 0.07f / mPlayer.GetBallMaxVelocity(), water,
                                      mgr);
    }
  }
  if (fluids.GetLastSplashDeltaTime(mPlayer.GetUniqueId()) >= 0.2f) {
    if (state == CActorMP1::kFS_LeftFluid) {
      if (mTimeSinceBombJump >= 0.2f) {
        fluids.CreateSplash(mPlayer.GetUniqueId(), mgr, water, pos, 0.15f, true, HasSplash(water));
      }
    } else if (state == CActorMP1::kFS_EnteredFluid) {
      fluids.CreateSplash(mPlayer.GetUniqueId(), mgr, water, pos, 0.3f, true, HasSplash(water));
    }
  }
}

float CMorphBallMP1::GetWaterRippleValue(EWaterRippleValue value) const {
  static const float skValues[11] = {0.3f, 8.f, 0.1f, 0.2f, 15.f, 0.13f, 0.1f, 0.07f, 0.2f, 0.3f, 0.15f};
  return skValues[rstl::max_val(0, rstl::min_val(int(value), 10))];
}

bool CMorphBallMP1::ShouldGenerateFluidSplash(const CScriptWaterMP1& water) const { return HasSplash(water); }

float CMorphBallMP1::GetMagneticEffectIntensity() const {
  return mSpiderBallState == kSBS_Active ? 0.f : mSpiderPullMovement;
}

void CMorphBallMP1::SetCurrentAreaId(CStateManager& mgr, TAreaId area) {
  mAreaId = area;
  if (mBallModel.get() != nullptr) {
    mBallModel->SetCurrentAreaId(mgr, area);
  }
  if (mSpiderBallGlassModel.get() != nullptr) {
    mSpiderBallGlassModel->SetCurrentAreaId(mgr, area);
  }
  for (int i = 0; i < 5; ++i) {
    if (mLowPolyBallModels[i].get() != nullptr) {
      mLowPolyBallModels[i]->SetCurrentAreaId(mgr, area);
    }
  }
  if (mFrozenBallModel.get() != nullptr) {
    mFrozenBallModel->SetCurrentAreaId(mgr, area);
  }
  for (int i = 0; i < 5; ++i) {
    if (mTransitionShells[i].get() != nullptr) {
      mTransitionShells[i]->SetCurrentAreaId(mgr, area);
    }
  }
}

void CMorphBallMP1::SetAsProjectile() { mIsProjectile = 1; }

void CMorphBallMP1::SetBallBoostState(EBallBoostState state) { mBoostState = state; }

CMorphBallMP1::EBombJumpState CMorphBallMP1::GetBombJumpState() const { return mBombJumpState; }

void CMorphBallMP1::SetBombJumpState(EBombJumpState state) { mBombJumpState = state; }

void CMorphBallMP1::TakeDamage(float damage) {
  if (damage <= 0.f) {
    mDamageEffect = 0.f;
    mDamageEffectDecaySpeed = 0.f;
  } else if (damage >= 20.f) {
    mDamageEffectDecaySpeed = 0.25f;
    mDamageEffect = 1.f;
  } else if (damage > 5.f) {
    mDamageEffectDecaySpeed = (damage - 5.f) / -15.f * 0.75f + 1.f;
    mDamageEffect = 1.f;
  } else {
    mDamageEffectDecaySpeed = 1.f;
    mDamageEffect = 1.f;
  }
}

void CMorphBallMP1::Land(const CStateManager& mgr) {
  if (mPlayer.GetLastVelocity().GetY() < -5.f && mLandSfxId != CObjectId::Invalid()) {
    const float volume = CMath::Clamp(95.f, mPlayer.GetLastVelocity().GetY() * 1.6f + 95.f, 127.f);
    mPlayer.DoSfxEffects(NMP1AudioUtils::CSfxManager::SfxStart(mLandSfxId, *mPlayer.GetOwnerGOC(), short(int(volume)), 64, true,
                                                               127, false, 0));
  }
}

void CMorphBallMP1::PreRenderBallShadow(CStateManager& mgr) {
  if (mShadow.get() != nullptr) {
    float alpha = 1.f;
    if (mPlayer.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphing) {
      alpha = mPlayer.GetTransitionToMorphBallShadowAlpha();
    } else if (mPlayer.GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphing) {
      alpha = mPlayer.GetTransitionFromMorphBallShadowAlpha();
    }
    const CTransform4f ballToWorld = GetBallToWorld();
    const CTransform4f xf = CTransform4f::Scale(ballToWorld.ExtractAxisScale()).AsTranslated(ballToWorld.GetTranslation());
    mShadow->SetUserAlpha(alpha * 0.5f);
    mShadow->Calculate(*mPlayer.GetOwnerGOC(), *mBallModel, xf, mgr, true, false);
  }
}

float CMorphBallMP1::ComputeShadowAlpha() const {
  if (mPlayer.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphing) {
    return mPlayer.GetTransitionToMorphBallShadowAlpha() * 0.5f;
  }
  if (mPlayer.GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphing) {
    return mPlayer.GetTransitionFromMorphBallShadowAlpha() * 0.5f;
  }
  return 0.5f;
}

void CMorphBallMP1::EnableBallShadow() {
  if (mShadow.get() == nullptr) {
    mShadow.reset(NEW CSimpleShadowMP1(NSimpleShadow::kDM_Unknown0, NSimpleShadow::default_shadow_map_resolution(), 1.25f, 1.f,
                                      20.f));
    const float extent = gpTweakPlayer->GetPlayerBallHalfExtent();
    const CAABox bounds(CVector3f(-extent, -extent, -extent), CVector3f(extent, extent, extent));
    const CVector2f heights(extent, extent * 2.f * -1.25f);
    mShadow->SetMode(NSimpleShadow::kM_SampledAnchor);
    mShadow->SetFadeOutStartPercentFromTop(0.3f);
    mShadow->SetOverrideCasterBounds(&bounds);
    mShadow->SetExplicitHeightOffsets(&heights);
  }
}

void CMorphBallMP1::DisableBallShadow() { mShadow.reset(nullptr); }

bool CMorphBallMP1::CheckGroundUnderBallForSpring(const CStateManager& mgr) const {
  float reach = gpTweakPlayer->GetPlayerBallHalfExtent();
  if (mPlayer.GetX794() > 0.f || (mPlayer.GetDistanceUnderWater() > reach && !mPlayer.CheckSubmerged())) {
    reach *= 0.1f;
  }
  const CTransform4f xf = CTransform4f::Translate(mPlayer.GetTranslation() + CVector3f(0.f, -1.f, 0.f) * reach);
  rstl::reserved_vector< TUniqueId, 1024 > nearList;
  GameLogicMP1(mgr).BuildNearList(nearList,
                                  rstl::ncrc_ptr< CCollidableSphere >(mCollisionSphere)->GetTransformedAABox(xf),
                                  skSpringMaterialFilter, nullptr);
  TUniqueId id = kInvalidUniqueId;
  CCollisionInfoListMP1 infos;
  if (NCollisionMP1::DetectCollision(mgr, mCollisionSphere, xf, skSpringFilter, nearList, id, infos)) {
    for (int i = 0; i < infos.GetCount(); ++i) {
      if (infos.GetItem(i).GetNormalLeft().GetY() > 0.70710677f) {
        return true;
      }
    }
  }
  return false;
}

void CMorphBallMP1::SpringBallJump(CStateManager& mgr) {
  mPlayer.SetX794(0.5f);
  const CVector3f& velocity = mPlayer.GetVelocityWR(mgr);
  const float x = velocity.GetX();
  const float z = velocity.GetZ();
  mPlayer.SetVelocityWR(mgr, CVector3f(x, CalculateJumpSpeed(mgr), z));
  CancelBoosting();
  if (mSpringJumpSfx.IsValid()) {
    mSpringJumpSfx.Stop();
    mSpringJumpSfx.SetNull();
  }
  mSpringJumpSfx = NMP1AudioUtils::CSfxManager::AddEmitter(NMP1AudioSounds::SFXsam_b_bombjump_00_oneshot,
                                                           *mPlayer.GetOwnerGOC(), GetBallToWorld(), CVector3f::skZeroVector, false,
                                                           false, 127, 0);
  mPlayer.DoSfxEffects(mSpringJumpSfx);
  static const CDataEnumValue skJumpRumble(NCOMPILE_TIME_CRC32::crc32guid("3a94e960-1c03-45c2-823e-7710395f5e69"));
  mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, skJumpRumble, 0.3f);
  StopActiveSurfaceWake();
}

float CMorphBallMP1::CalculateJumpSpeed(const CStateManager& mgr) const {
  const float gravity = __builtin_fabsf(gpTweakPlayer->GetNormalGravAccel());
  float speed = CMath::SqrtF(gpTweakPlayer->mBombJumpRadius * (2.f * gravity) * 0.96113f);
  switch (mPlayer.GetSurfaceRestraint()) {
  case CPlayerMP1::kSR_Water:
    speed *= gpTweakPlayer->mWaterBallJumpFactor;
    break;
  case CPlayerMP1::kSR_Lava:
    speed *= gpTweakPlayer->mLavaBallJumpFactor;
    break;
  case CPlayerMP1::kSR_Phazon:
    speed *= gpTweakPlayer->mPhazonBallJumpFactor;
    break;
  default:
    break;
  }
  if (const CScriptPlatformMP1* const platform =
          TCastToConstPtr< CScriptPlatformMP1 >(GameLogicMP1(mgr).GetObjectById(mPlayer.GetRidingPlatform()))) {
    speed += platform->GetVelocityWR(mgr).GetY();
  }
  return speed;
}

CColor4i CMorphBallMP1::GetBallLightningSwooshColor() const {
  return CColor4i::FromColor4f(skBallLightningSwooshColors[mBallGlowColorIdx]);
}

static const uint skBallState = 0x74ffe0de; // of the animations: rolling or charging a boost

static inline void SetBallAnimation(CModelDataMP1& model, int which) {
  if (model.HasAnimation()) {
    CAnimDataMP1* const animData = model.AnimationData();
    const rstl::pair< float, int > anim =
        animData->FindFirstPASAnimation(CPASAnimParmData(skBallState, CPASAnimParm::FromEnum(which)), 100.f);
    animData->SetAnimation(CAnimPlaybackParmsMP1(anim.second, CAnimPlaybackParmsMP1::kL_Default, false));
  }
}

void CMorphBallMP1::ComputeBallMovement(const CFinalInput& input, CStateManager& mgr, float dt) {
  CheckSpringBallJump(input, mgr);
  ComputeBoostBallMovement(input, mgr, dt);
  ComputeMarioMovement(input, mgr, dt);
}

void CMorphBallMP1::ComputeBoostBallMovement(const CFinalInput& input, CStateManager& mgr, float dt) {
  if (!IsMovementAllowed() || !GameLogicMP1(mgr).GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_BoostBall)) {
    return;
  }
  if (!mBoostEnabled) {
    CancelBoosting();
    LeaveBoosting();
    return;
  }
  if (!mInBoost) {
    mTimeNotInBoost += dt;
    if (mgr.GetCommandFrame().GetDigitalHeldInput(
            NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_JumpOrBoost), input,
            CCommandFrame::kFM_Filtered) &&
        mSpiderBallState != kSBS_Active) {
      if (mBallAnimIdx == 0) {
        SetBallAnimation(*mBallModel, 1);
        mBallAnimIdx = 1;
        mBoostSfx = NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXsam_b_morphchg_lp_00_looped,
                                                          *mPlayer.GetOwnerGOC(), 127, 64, true, 127, true, 0);
      }
      mBoostChargeTime += dt;
      if (mBoostChargeTime > gpTweakBall->GetBoostBallMaxChargeTime()) {
        mBoostChargeTime = gpTweakBall->GetBoostBallMaxChargeTime();
      }
      return;
    }
    if (mBallAnimIdx == 1) {
      SetBallAnimation(*mBallModel, 0);
      mBallAnimIdx = 0;
      mBoostSfx.Stop();
      if (mBoostChargeTime >= gpTweakBall->GetBoostBallMinChargeTime()) {
        x2518_ = NMP1AudioUtils::CSfxManager::AddEmitter(NMP1AudioSounds::SFXsam_b_morphboo_00_oneshot,
                                                         *mPlayer.GetOwnerGOC(), mPlayer.GetTransform(),
                                                         CVector3f::skZeroVector, true, false, 180, 0);
      }
    }
    if (mBoostChargeTime >= gpTweakBall->GetBoostBallMinChargeTime()) {
      if (mBoostState == kBBS_BoostDisabled) {
        mPlayer.SetTransform(CTransform4f::LookAt(mPlayer.GetTranslation(),
                                                  mPlayer.GetTranslation() + GetBallToWorld().GetColumn(2),
                                                  CVector3f::skUpVector, 1.9073486e-06f));
        mPlayer.ApplyImpulseWR(mgr, CVector3f::skZeroVector,
                               static_cast< const CAxisAngle& >(
                                   static_cast< const CVector3f& >(mPlayer.GetTransform().GetColumn(0) * -10000.f)));
      } else if (mBoostState == kBBS_BoostAvailable) {
        if (GetIsInHalfPipeMode() || mBallCloseToCollision) {
          EnterBoosting(mgr);
          return;
        }
        mPlayer.ApplyImpulseWR(mgr, CVector3f::skZeroVector,
                               static_cast< const CAxisAngle& >(
                                   static_cast< const CVector3f& >(mSurfaceToWorld.GetColumn(2) * -10000.f)));
      } else {
        return;
      }
    } else if (!(mBoostChargeTime > 0.f)) {
      return;
    }
    CancelBoosting();
    return;
  }
  mBoostDrainTime += dt;
  if (mBoostDrainTime > gpTweakBall->GetBoostBallDrainTime()) {
    LeaveBoosting();
  }
  if (GetIsInHalfPipeMode() || mBallCloseToCollision) {
    return;
  }
  if (mBoostDrainTime / gpTweakBall->GetBoostBallDrainTime() < 0.3f) {
    DampLinearAndAngularVelocities(mgr, 0.5f, 0.01f, dt);
  }
  LeaveBoosting();
}

void CMorphBallMP1::UpdateSpiderBall(const CFinalInput& input, CStateManager& mgr, float dt) {
  SetSpiderBallSwingingState(CheckForSwitchToSpiderBallSwinging(mgr));
  if (mSpiderBallSwinging) {
    ApplySpiderBallSwingingForces(input, mgr, dt);
  } else {
    ApplySpiderBallRollForces(input, mgr, dt);
  }
}

void CMorphBallMP1::Update(float dt, CStateManager& mgr, CGameArea& area) {
  if (mPlayer.GetDeathTime() <= 0.f) {
    UpdateEffects(dt, mgr);
  }
  if (mDamageEffect > 0.f) {
    mDamageEffect -= mDamageEffectDecaySpeed * dt;
    if (mDamageEffect <= 0.f) {
      mDamageEffect = 0.f;
      mDamageEffectDecaySpeed = 0.f;
      mDamageTime = 0.f;
    } else {
      mDamageTime += dt;
    }
  }
  if (mBallModel.get() != nullptr) {
    mBallModel->AdvanceAnimation(dt, mgr, area);
    if (mRainSplashGen.get() != nullptr &&
        mBallModel->HasSkinnedModelSurfaceData(CModelDataMP1::GetRenderingModel(mgr))) {
      mSurfaceData = mBallModel->SkinnedModelSurfaceData(CModelDataMP1::GetRenderingModel(mgr));
    }
  }
  if (mTireInterpolating) {
    mTireFactor += mTireInterpSpeed * dt;
    if (mTireFactor < 0.f) {
      mTireInterpolating = false;
      mTireFactor = 0.f;
    } else if (mTireFactor > mMaxTireFactor) {
      mTireInterpolating = false;
      mTireFactor = mMaxTireFactor;
    }
  } else {
    mTireFactor = mTireMode ? mMaxTireFactor : 0.f;
  }
  if (mRainSplashGen.get() != nullptr) {
    mRainSplashGen->Update(dt, mgr);
  }
  const CVector3f position = mPlayer.GetTranslation();
  if (__builtin_fabsf(dt) < 0.00001f) {
    mMovedVelocity = CVector3f(0.f, 0.f, 0.f);
  } else {
    mMovedVelocity = 1.f / dt * (position - mPrevPosition);
  }
  mPrevPosition = position;
  UpdateMorphBallSound(mgr, dt);
  if (mPlayer.GetPlayerMovementState() == NPlayer::kMS_ApplyJump) {
    if (mPlayer.GetX448() == 0.f) {
      mPlayer.SetX448(0.01f);
    }
  } else {
    mPlayer.SetX448(0.f);
  }
}

void CMorphBallMP1::UpdateMorphBallSound(const CStateManager& mgr, float dt) {
  float speed;
  if (mSpiderBallState == kSBS_Active) {
    speed = mMovedVelocity.Magnitude();
  } else {
    speed = CVector3f(mMovedVelocity.GetX(), 0.f, mMovedVelocity.GetZ()).Magnitude();
  }
  bool rolling = false;
  if (mCollisionInfos.GetCount() != 0 || mLastCollisionInfos.GetCount() != 0) {
    if (mSpiderBallState == kSBS_Active) {
      speed += gpTweakBall->GetBallGravity() * dt * 4.f;
    }
    rolling = speed > 0.8f;
  }
  if (rolling) {
    if (!mRollSfx.IsValid() && mRollSfxId != CObjectId::Invalid()) {
      mRollSfx = NMP1AudioUtils::CSfxManager::AddEmitter(mRollSfxId, *mPlayer.GetOwnerGOC(), mPlayer.GetTransform(),
                                                         CVector3f::skZeroVector, true, true, 127, 0);
      mPlayer.DoSfxEffects(mRollSfx);
    }
    if (mRollSfx.IsValid()) {
      mRollSfx.SetPitchBend(NAxal::ConvertMIDIBendToNormalized(CMath::Clamp(0, int(speed) * 500 + 692, 0x4000)));
      mRollSfx.SetTransform(mPlayer.GetTransform());
      mRollSfx.SetVolume(CMath::Clamp(0.5f, speed * 0.025f + 0.5f, 1.f));
    }
    mSlowRollFrames = 0;
  } else if (!(mRollSfx == CAudioHandle::NullHandle())) {
    mSlowRollFrames += PORT_SIXTIETHS;
    if (uint(mSlowRollFrames) > 4) {
      mRollSfx.Stop();
      mRollSfx.SetNull();
    }
  }
  if (!(x2518_ == CAudioHandle::NullHandle())) {
    x2518_.SetTransform(mPlayer.GetTransform());
  }
  const CObjectId spiderSound = NMP1AudioSounds::SFXsam_b_spidlach_lp_00_looped;
  if (mSpiderBallState == kSBS_Active) {
    if (!mSpiderSfx.IsValid()) {
      mSpiderSfx = NMP1AudioUtils::CSfxManager::AddEmitter(spiderSound, *mPlayer.GetOwnerGOC(), mPlayer.GetTransform(),
                                                           CVector3f::skZeroVector, true, true, 200, 0);
      mPlayer.DoSfxEffects(mSpiderSfx);
    }
    mSpiderSfx.SetTransform(mPlayer.GetTransform());
  } else if (mSpiderSfx.IsValid()) {
    mSpiderSfx.Stop();
    mSpiderSfx.SetNull();
  }
  if (mSpringJumpSfx.IsValid()) {
    if (mSpringJumpSfx.IsPlaying()) {
      const CTransform4f& xf = mPlayer.GetTransform();
      const CVector3f delta = xf.GetTranslation() - mSpringJumpSfx.GetTransform().GetTranslation();
      mSpringJumpSfx.SetTransformAndFrameDelta(xf, delta, dt);
    } else {
      mSpringJumpSfx.SetNull();
    }
  }
}

void CMorphBallMP1::EnterMorphBallState(CStateManager& mgr) {
  mPlayer.SetTransform(mPlayer.GetTransform() *
                       CAxisAngle::ToTransform4f(static_cast< const CAxisAngle& >(mTransitionRotation)));
  ResetTransitionToMorphBallRotation();
  mTireFactor = 0.f;
  StopParticleWakes();
  mSpiderBallState = kSBS_Inactive;
  SetBallAnimation(*mBallModel, 0);
  mBallAnimIdx = 0;
  mBoostOverLightFactor = 0.f;
  mBoostLightFactor = 0.f;
  mSpiderLightFactor = 0.f;
  DisableHalfPipeStatus();
  mTireLeanAngle = 0.f;
  mBallTiltAngle = 0.f;
  mPrevPosition = mPlayer.GetTranslation();
}

void CMorphBallMP1::CancelBoosting() {
  mBoostChargeTime = 0.f;
  mBoostDrainTime = 0.f;
  if (mBallAnimIdx == 1) {
    SetBallAnimation(*mBallModel, 0);
    mBallAnimIdx = 0;
    mBoostSfx.Stop();
  }
}

// How steep it points up, in degrees.
static inline float GetPitch(const CVector3f& dir, float& flatLength) {
  flatLength = __builtin_sqrtf(dir.GetX() * dir.GetX() + dir.GetZ() * dir.GetZ());
  return float(atan2(double(dir.GetY()), double(flatLength))) * 0.15915494f * 360.f;
}

void CMorphBallMP1::EnterBoosting(CStateManager& mgr) {
  mInBoost = true;
  float speed;
  if (mBoostChargeTime <= gpTweakBall->GetBoostBallChargeTime0()) {
    speed = gpTweakBall->GetBoostBallIncrementalSpeed0();
  } else if (mBoostChargeTime <= gpTweakBall->GetBoostBallChargeTime1()) {
    speed = gpTweakBall->GetBoostBallIncrementalSpeed1();
  } else if (mBoostChargeTime <= gpTweakBall->GetBoostBallChargeTime2()) {
    speed = gpTweakBall->GetBoostBallIncrementalSpeed2();
  } else {
    speed = 0.f;
  }
  if (GetIsInHalfPipeMode()) {
    const float ratio = mPlayer.GetSpeed(mgr) / 95.f;
    if (ratio > 0.3f) {
      speed -= speed * (ratio - 0.3f);
    }
    speed = CMath::NeonMax(speed, 0.f);
  }
  CVector3f dir = mPlayer.GetLookDir();
  float flatLength;
  float pitch = GetPitch(dir, flatLength);
  if (__builtin_fabsf(flatLength) < 0.001f && mPlayer.GetPlayerMovementState() == NPlayer::kMS_OnGround) {
    const CVector3f& velocity = mPlayer.GetVelocityWR(mgr);
    const float flatSpeed = __builtin_sqrtf(velocity.GetX() * velocity.GetX() + velocity.GetZ() * velocity.GetZ());
    if (__builtin_fabsf(velocity.GetY()) < 2.f && __builtin_fabsf(flatSpeed) < 0.01f) {
      dir = mgr.GetDisplayManager()->GetCameraManager()->GetCurrentCamera(mgr)->GetTransform().GetColumn(2);
      pitch = GetPitch(dir, flatLength);
    }
  }
  float factor = 1.f;
  if (pitch > 40.f) {
    const float t = (pitch - 40.f) / 50.f;
    factor = (1.f - t) + t * 0.35f;
  }
  mPlayer.ApplyImpulseWR(mgr, dir * (speed * factor * mPlayer.GetMass(mgr)),
                         static_cast< const CAxisAngle& >(CVector3f::skZeroVector));
  mBoostDrainTime = 1.1920929e-07f;
  mBoostChargeTime = 0.f;
  const CTransform4f xf = mPlayer.GetTransform();
  const CVector3f up = mSurfaceToWorld.GetColumn(1);
  CVector3f right = xf.GetColumn(0);
  if (close_enough(right, up, 0.01f)) {
    right = -xf.GetColumn(1);
  }
  const CVector3f forward = CVector3f::Cross(right, up);
  mPlayer.SetTransform(CTransform4f(right.GetX(), up.GetX(), forward.GetX(), xf.GetTranslation().GetX(), right.GetY(),
                                    up.GetY(), forward.GetY(), xf.GetTranslation().GetY(), right.GetZ(), up.GetZ(),
                                    forward.GetZ(), xf.GetTranslation().GetZ())
                           .AsOrthonormalized());
  SwitchToTire();
}

// What brings the ball from its speed in one direction to the one asked for.
static inline float ComputeControlForce(CPlayerMP1::ESurfaceRestraints restraint, float wanted, float current, float speed,
                                        float maxSpeed) {
  const float delta = wanted - current;
  const float amount = CMath::Clamp(0.f, __builtin_fabsf(delta) / maxSpeed, 1.f);
  const float currentSign = CMath::FastFSel(current, 1.f, -1.f);
  const float wantedSign = CMath::FastFSel(wanted, 1.f, -1.f);
  const float acceleration = speed > maxSpeed * 0.8f && currentSign != wantedSign
                                 ? gpTweakBall->GetBallForwardBrakingAcceleration(restraint)
                                 : gpTweakBall->GetMaxBallTranslationAcceleration(restraint);
  return amount * (delta >= 0.f ? acceleration : -acceleration);
}

void CMorphBallMP1::ComputeMarioMovement(const CFinalInput& input, CStateManager& mgr, float dt) {
  mControlForce = CVector3f(0.f, 0.f, 0.f);
  mBoostControlForce = CVector3f(0.f, 0.f, 0.f);
  if (!IsMovementAllowed()) {
    return;
  }
  mSpiderPullMovement = GetAnalogInput(mgr, input, NControlCommands::kC_SpiderBall) >=
                                gkSpiderBallControllerActivationPercentage / 100.f
                            ? 1.f
                            : 0.f;
  if (GameLogicMP1(mgr).GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_SpiderBall) && mSpiderPullMovement != 0.f &&
      mDisableSpiderBallTime == 0.f) {
    if (mSpiderBallState != kSBS_Active) {
      mTouchingSpider = false;
      mSpiderBallState = kSBS_Active;
      mPlayer.SetBallJump(false);
      mSpiderInterpBetweenPoints = mPlayer.GetTransform().GetColumn(1);
      mSpiderBetweenPoints = mSpiderInterpBetweenPoints;
    }
    UpdateSpiderBall(input, mgr, dt);
    if (!mSpiderNearby) {
      mSpiderBallState = kSBS_Inactive;
      ResetSpiderBallRollCachedMovementDirection();
    }
  } else {
    mSpiderBallState = kSBS_Inactive;
    ResetSpiderBallRollCachedMovementDirection();
  }
  if (mSpiderBallState == kSBS_Active) {
    return;
  }

  const float forward = ForwardInput(mgr, input);
  const float turn = BallTurnInput(mgr, input);
  const CVector3f control(turn, 0.f, forward);
  const float maxSpeed = ComputeMaxSpeed(mgr);
  if (__builtin_fabsf(maxSpeed) < 0.00001f) {
    return;
  }
  const float speed = mPlayer.GetVelocityWR(mgr).Magnitude();
  const CTransform4f controlXf = CTransform4f::LookAt(CVector3f::skZeroVector, mPlayer.GetControlDirFlat(),
                                                      CVector3f::skUpVector, 1.9073486e-06f);
  const CVector3f velocity = controlXf.TransposeRotate(mPlayer.GetVelocityWR(mgr));
  float turnForce = 0.f;
  float forwardForce = 0.f;
  if (__builtin_fabsf(-turn) > 0.1f) {
    turnForce = ComputeControlForce(mPlayer.GetSurfaceRestraint(), maxSpeed * -turn, -velocity.GetX(), speed, maxSpeed);
  }
  if (__builtin_fabsf(forward) > 0.1f) {
    forwardForce = ComputeControlForce(mPlayer.GetSurfaceRestraint(), forward * maxSpeed, velocity.GetZ(), speed, maxSpeed);
  }
  if (turnForce != 0.f || forwardForce != 0.f || mInBoost || GetIsInHalfPipeMode()) {
    CVector3f force = controlXf.Rotate(CVector3f(-0.f, 0.f, forwardForce)) + controlXf.Rotate(CVector3f(-turnForce, 0.f, 0.f));
    mControlForce = force;
    if (mInBoost && !GetIsInHalfPipeMode()) {
      const CVector3f local = mSurfaceToWorld.TransposeRotate(force);
      force = mSurfaceToWorld.Rotate(CVector3f(local.GetX(), 0.f, 0.f));
    }
    if (GetIsInHalfPipeMode() && force.Magnitude() > 1.1920929e-07f) {
      if (speed <= 15.f && (GetIsInHalfPipeModeInAir() || mExitHalfPipeHack)) {
        const CVector3f up = mSurfaceToWorld.GetColumn(1);
        if (CVector3f::Dot(up, force) / force.Magnitude() < -0.85f) {
          DisableHalfPipeStatus();
          mDisableControlCooldown = 0.2f;
          mPlayer.ApplyImpulseWR(mgr, up * (mPlayer.GetMass(mgr) * -7.5f),
                                 static_cast< const CAxisAngle& >(CVector3f::skZeroVector));
        }
      }
      if (GetIsInHalfPipeMode()) {
        const CVector3f up = mSurfaceToWorld.GetColumn(1);
        force -= up * CVector3f::Dot(up, force);
        const CVector3f local = mSurfaceToWorld.TransposeRotate(force);
        force = mSurfaceToWorld.Rotate(
            CVector3f(local.GetX() * 0.6f, local.GetY(), local.GetZ() * (mInBoost ? 0.f : 0.48999998f)));
        if (maxSpeed > 95.f) {
          mPlayer.SetVelocityWR(mgr, mPlayer.GetVelocityWR(mgr) * 0.99f);
        }
      }
    }
    if (GetTouchedHalfPipeRecently()) {
      const float dot = CVector3f::Dot(mPrevHalfPipeNormal, mHalfPipeNormal);
      if (dot < 0.99f && dot > 0.5f) {
        const CVector3f axis = CVector3f::Cross(mPrevHalfPipeNormal, mHalfPipeNormal).AsNormalized();
        const CVector3f& ballVelocity = mPlayer.GetVelocityWR(mgr);
        mPlayer.SetVelocityWR(mgr, ballVelocity - axis * CVector3f::Dot(axis, ballVelocity) * 0.15f);
      }
    }
    const float fastSpeed = maxSpeed * 0.75f;
    if (speed >= fastSpeed) {
      const CVector3f ballVelocity = mPlayer.GetVelocityWR(mgr);
      if (ballVelocity.IsNormalizable()) {
        const CVector3f dir = ballVelocity.AsNormalized();
        const float along = CVector3f::Dot(force, dir);
        if (along > 0.f) {
          force -= dir * (CMath::Clamp(0.f, (speed - fastSpeed) / (maxSpeed - fastSpeed), 1.f) * along);
        }
      }
    }
    mBoostControlForce = force;
    mPlayer.ApplyForceWR(mgr, force, static_cast< const CAxisAngle& >(CVector3f::skZeroVector));
  }
  ComputeLiftForces(controlXf.Rotate(control), mPlayer.GetVelocityWR(mgr), mgr);
}

// No further from zero than the limit.
static inline float LimitTo(float value, float limit) {
  const float towards = value >= 0.f ? limit : -limit;
  const float most = __builtin_fabsf(towards);
  const float size = __builtin_fabsf(value);
  const float result = most < size ? most : size;
  return towards >= 0.f ? result : -result;
}

void CMorphBallMP1::ApplySpiderBallSwingingForces(const CFinalInput& input, CStateManager& mgr, float dt) {
  mLinVelDamp = 0.04f;
  mAngVelDamp = 0.99f;
  mPlayerToSpiderNormal = mSpiderTrackPoint - mPlayer.GetTranslation();
  const float distance = mPlayerToSpiderNormal.Magnitude();
  mPlayerToSpiderNormal *= -1.f / distance;
  float movement = GetSpiderBallControllerMovement(mgr, input);
  UpdateSpiderBallSwingControllerMovementTimer(movement, dt);
  movement *= GetSpiderBallSwingControllerMovementScalar();
  const CVector3f dir =
      CVector3f::Cross(CVector3f::Cross(mPlayerToSpiderNormal, mSpiderBetweenPoints), mPlayerToSpiderNormal).AsNormalized();
  mPlayer.ApplyForceWR(mgr, movement * (distance * 110000.f / 3.7f * dir) * 0.06f,
                       static_cast< const CAxisAngle& >(CVector3f::skZeroVector));
  mPlayer.SetConstantForceWR(mgr, CVector3f(0.f, mPlayer.GetMass(mgr) * gpTweakBall->GetBallGravity(), 0.f));
  mPlayerToSpiderTrackDist = distance;
  mRefPullVel = (1.f - mSpiderPullMovement) * 3.7f + 1.4f;
  CVector3f velocity = mPlayer.GetVelocityWR(mgr);
  velocity -= velocity.Magnitude() * mPlayerToSpiderNormal *
              CVector3f::Dot(mPlayerToSpiderNormal, velocity.AsNormalized());
  const float limit = mSpiderPullMovement == 1.f && __builtin_fabsf(mPlayerToSpiderNormal.GetY()) > 0.8f ? 0.3f : 0.04f;
  velocity += mPlayerToSpiderNormal * (LimitTo(mRefPullVel - distance, limit) / dt);
  mPlayer.SetVelocityWR(mgr, velocity);
}

void CMorphBallMP1::ApplySpiderBallRollForces(const CFinalInput& input, CStateManager& mgr, float dt) {
  const CVector2f movement = GetControllerMovement(mgr, input);
  CVector3f movementWR = MakeControllerMovementWR_Right_Forward(movement, mgr);
  const CTransform4f& cameraXf = mgr.GetDisplayManager()->GetCameraManager()->GetCurrentCamera(mgr)->GetTransform();
  const CVector3f cameraForward = cameraXf.GetColumn(1);
  const CVector3f cameraUp = cameraXf.GetColumn(2);
  const CVector3f trackDir = mSpiderInterpBetweenPoints.AsNormalized();
  if (mPlayer.GetSpiderBallControlXY() && __builtin_fabsf(CVector3f::Dot(cameraForward, trackDir)) < 0.25f &&
      __builtin_fabsf(CVector3f::Dot(cameraUp, trackDir)) > 0.25f) {
    movementWR = MakeControllerMovementWR_Right_Up(movement, mgr);
  }
  const float magnitude = movement.Magnitude();
  const float along = mIsSpiderSurface ? magnitude : CVector3f::Dot(trackDir, movementWR);
  CVector2f movementDir(0.f, 0.f);
  float trackForce;
  bool rolling = true;
  bool idle = false;
  bool sameDirection = false;
  if (__builtin_fabsf(magnitude) > 0.05f) {
    movementDir = movement.AsNormalized();
  }
  if (__builtin_fabsf(magnitude) > 0.05f && !mIsSpiderSurface &&
      movementDir.GetX() * mNormSpiderSurfaceForces.GetX() + movementDir.GetY() * mNormSpiderSurfaceForces.GetY() > 0.9f) {
    sameDirection = true;
    trackForce = CMath::FastFSel(mSpiderTrackForceMag, magnitude, -magnitude);
  } else if (__builtin_fabsf(magnitude) > 0.05f && __builtin_fabsf(along) > 0.05f) {
    trackForce = CMath::FastFSel(along, magnitude, -magnitude);
    mNormSpiderSurfaceForces = movementDir;
    mSpiderTrackForceMag = trackForce;
    mSpiderForcesReset = true;
  } else {
    ResetSpiderBallRollCachedMovementDirection();
    trackForce = 0.f;
    idle = true;
    rolling = mPlayer.GetVelocityWR(mgr).Magnitude() > 6.5f;
  }
  CVector3f offset(0.f, 0.f, 0.f);
  if (!idle && mTouchingSpider) {
    if (mIsSpiderSurface) {
      offset = movementWR * 0.1f;
    } else {
      offset = CMath::FastFSel(trackForce, 1.f, -1.f) * mSpiderBetweenPoints.AsNormalized() * 0.1f;
    }
  }
  const CVector3f ballPos = offset + GetBallToWorld().GetTranslation();
  float distance = 0.f;
  if (rolling || !mTouchingSpider || mSpiderPullMovement != 1.f || mSpiderSwingInAir) {
    mSpiderNearby = false;
    if (FindClosestSpiderBallWaypoint(mgr, ballPos, mSpiderTrackPoint, mSpiderInterpBetweenPoints, mSpiderBetweenPoints,
                                      distance, mPlayerToSpiderNormal, mIsSpiderSurface, mSpiderSurfaceTransform)) {
      mSpiderNearby = true;
      mSpiderSwingInAir = false;
    } else if (!mSpiderNearby) {
      return;
    }
  } else {
    mPlayerToSpiderNormal = mSpiderTrackPoint - ballPos;
    distance = mPlayerToSpiderNormal.Magnitude();
    mPlayerToSpiderNormal *= -1.f / distance;
    mSpiderNearby = true;
  }
  if (sSpiderTouchDistance > distance) {
    if (!mTouchingSpider && mSpiderBallState == kSBS_Active) {
      mPlayer.SetMoveState(NPlayer::kMS_OnGround, mgr);
    }
    mTouchingSpider = true;
  }
  if (mTouchingSpider) {
    if (rolling) {
      if (mIsSpiderSurface) {
        const CVector3f right = -mSpiderSurfaceTransform.GetColumn(0);
        const CVector3f up = mSpiderSurfaceTransform.GetColumn(1);
        const float sideways = CVector3f::Dot(right, movementWR);
        const float upwards = CVector3f::Dot(up, movementWR);
        mLinVelDamp = 0.3f;
        mAngVelDamp = 0.2f;
        const CVector3f force = (up * upwards + right * sideways) * 45000.f;
        mPlayer.ApplyForceWR(mgr, force, static_cast< const CAxisAngle& >(CVector3f::skZeroVector));
        if (force.MagSquared() > 0.f) {
          float angle = float(atan2(double(sideways * 45000.f), double(upwards * 45000.f)));
          if (angle - mSpiderSurfacePivotAngle > 1.5707964f) {
            angle -= 3.1415927f;
          } else if (mSpiderSurfacePivotAngle - angle > 1.5707964f) {
            angle += 3.1415927f;
          }
          mSpiderSurfacePivotTargetAngle = angle;
        }
        const float delta = mSpiderSurfacePivotTargetAngle - mSpiderSurfacePivotAngle;
        const float step = CMath::NeonMin(__builtin_fabsf(delta), 0.2f);
        mSpiderSurfacePivotAngle += CMath::FastFSel(delta, step, -step);
        mSpiderInterpBetweenPoints = mSpiderSurfaceTransform.Rotate(
            CTransform4f::RotateZ(CRelAngle::FromRadians(mSpiderSurfacePivotAngle)).GetColumn(1));
      } else {
        mLinVelDamp = 0.4f;
        mAngVelDamp = 0.2f;
        const CVector3f dir = mSpiderInterpBetweenPoints.AsNormalized();
        float control;
        if (sameDirection && !mSpiderForcesReset) {
          control = mSpiderViewControlMag;
        } else {
          control = CVector3f::Dot(dir, movementWR);
          mSpiderViewControlMag = control;
          mSpiderForcesReset = false;
        }
        float amount;
        if (__builtin_fabsf(control) > 0.1f) {
          amount = CMath::Clamp(-1.f, magnitude, 1.f);
          amount = CMath::FastFSel(control, amount, -amount);
        } else {
          ResetSpiderBallRollCachedMovementDirection();
          amount = 0.f;
        }
        if (distance > 1.05f) {
          amount *= (1.05f - (distance - 1.05f)) / 1.05f;
        }
        mPlayer.ApplyForceWR(mgr, amount * (mSpiderBetweenPoints.AsNormalized() * 90000.f),
                             static_cast< const CAxisAngle& >(CVector3f::skZeroVector));
      }
    }
    mPlayer.ApplyForceWR(
        mgr,
        CVector3f(0.f, mPlayer.GetMass(mgr) * gpTweakBall->GetBallGravity() * 8.f * (1.f - mSpiderPullMovement), 0.f),
        static_cast< const CAxisAngle& >(CVector3f::skZeroVector));
  } else {
    mLinVelDamp = 0.2f;
    mAngVelDamp = 0.2f;
  }
  mPlayer.SetConstantForceWR(mgr,
                             mPlayerToSpiderNormal * (mPlayer.GetMass(mgr) * gpTweakBall->GetBallGravity()) * 4.f);
}

bool CMorphBallMP1::FindClosestSpiderBallWaypoint(CStateManager& mgr, const CVector3f& ballCenter,
                                                  CVector3f& closestPoint, CVector3f& interpDeltaBetweenPoints,
                                                  CVector3f& deltaBetweenPoints, float& distance, CVector3f& normal,
                                                  bool& isSurface, CTransform4f& surfaceTransform) const {
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  rstl::reserved_vector< TUniqueId, 1024 > nearList;
  const CVector3f reach(2.1f, 2.1f, 2.1f);
  gameLogic.BuildNearList(nearList, CAABox(ballCenter - reach, ballCenter + reach), CMaterialFilterMP1::skPassEverything,
                          nullptr);
  bool found = false;
  float closest = 2.1f;
  for (const TUniqueId* it = nearList.begin(); it != nearList.end(); ++it) {
    const CScriptSpiderBallAttractionSurfaceMP1* const surface =
        TCastToConstPtr< CScriptSpiderBallAttractionSurfaceMP1 >(gameLogic.GetObjectById(*it));
    if (surface == nullptr) {
      continue;
    }
    const CVector3f surfaceNormal = surface->GetTransform().GetColumn(2).AsNormalized();
    const CVector3f surfacePos = surface->GetTranslation();
    const CUnitVector3f planeNormal(surfaceNormal);
    const CPlane plane(planeNormal, CVector3f::Dot(surfacePos, planeNormal));
    float hit = 0.f;
    const CVector3f offset = surfaceNormal * 2.1f;
    const CFixedLengthRay ray(ballCenter + offset, ballCenter - offset);
    if (NCollisionRayCast::Plane(ray, plane, hit) == NCollisionRayCast::kRR_Miss) {
      continue;
    }
    const CVector3f point = ray.GetStart() + hit * ray.GetDirection();
    const CVector3f halfScale = surface->GetScale() * 0.5f;
    const CVector3f local = CTransform4f::Scale(1.f / halfScale.GetX(), 1.f / halfScale.GetY(), 1.f / halfScale.GetZ()) *
                            surface->GetTransform().GetQuickInverse() * point;
    const CVector3f inside(CMath::Clamp(-1.f, local.GetX(), 1.f), CMath::Clamp(-1.f, local.GetY(), 1.f), local.GetZ());
    const CTransform4f scaleXf = CTransform4f::Scale(halfScale);
    const CVector3f onSurface = surface->GetTransform() * scaleXf * inside;
    const CVector3f delta = onSurface - ballCenter;
    const float surfaceDistance = delta.Magnitude();
    if (surfaceDistance < closest) {
      closestPoint = onSurface;
      distance = surfaceDistance;
      normal = delta * (-1.f / surfaceDistance);
      isSurface = true;
      surfaceTransform = surface->GetTransform();
      closest = surfaceDistance;
      found = true;
    }
  }
  for (const TUniqueId* it = nearList.begin(); it != nearList.end(); ++it) {
    const CScriptSpiderBallWaypointMP1* const waypoint =
        TCastToConstPtr< CScriptSpiderBallWaypointMP1 >(gameLogic.GetObjectById(*it));
    if (waypoint == nullptr) {
      continue;
    }
    CVector3f point(0.f, 0.f, 0.f);
    const CScriptSpiderBallWaypointMP1* closestWaypoint = nullptr;
    CVector3f interpDelta = interpDeltaBetweenPoints;
    CVector3f pointDelta = deltaBetweenPoints;
    waypoint->GetClosestPointAlongWaypoints(mgr, ballCenter, 2.1f, &closestWaypoint, point, pointDelta, 0.8f, interpDelta);
    if (closestWaypoint == nullptr) {
      continue;
    }
    const CVector3f delta = point - ballCenter;
    const float pointDistance = delta.Magnitude();
    if (pointDistance < closest) {
      const float ballSize = gpTweakPlayer->GetPlayerBallHalfExtent() + gpTweakPlayer->GetPlayerBallHalfExtent();
      if (pointDistance > ballSize) {
        const CRayCastResultMP1 result =
            gameLogic.RayStaticIntersection(ballCenter, 1.f / pointDistance * delta, ballSize, skSolidFilter);
        if (result.IsValid() && (result.GetPoint() - point).MagSquared() > gpTweakPlayer->GetPlayerBallHalfExtent() *
                                                                               gpTweakPlayer->GetPlayerBallHalfExtent()) {
          continue;
        }
      }
      closestPoint = point;
      interpDeltaBetweenPoints = interpDelta;
      deltaBetweenPoints = pointDelta;
      distance = pointDistance;
      normal = delta * (-1.f / pointDistance);
      isSurface = false;
      closest = pointDistance;
      found = true;
    }
  }
  return found;
}

namespace {
// The variables of the inner glows' effects. Four of the five share their first three.
const CGuid kGlowA(0x723297df, 0x8127, 0x4b72, 0x86, 0x3e, 0x66, 0xe5, 0x39, 0xa4, 0xdb, 0xd2);
const CGuid kGlowB(0x96e76d63, 0x4e1f, 0x43a3, 0x86, 0x56, 0x1b, 0x39, 0xac, 0x7a, 0x8d, 0x91);
const CGuid kGlowC(0xfb99334f, 0x7db3, 0x4a15, 0xb2, 0x2b, 0xb6, 0xa5, 0x47, 0x0b, 0x99, 0xea);
const CGuid kPowerGlowD(0x119c5e85, 0x80ef, 0x477e, 0xa9, 0x72, 0x75, 0xf7, 0x43, 0xfd, 0xc0, 0x8c);
const CGuid kPowerGlowE(0x020dab60, 0x3038, 0x4d31, 0x81, 0xfd, 0x4c, 0xd1, 0xe2, 0x15, 0xe6, 0xd6);
const CGuid kPowerGlowF(0xcb9d9df9, 0x975a, 0x4729, 0xae, 0xcb, 0x2b, 0xc5, 0x2d, 0xef, 0x7c, 0xf4);
const CGuid kVariaGlowA(0x534dd796, 0xf123, 0x4733, 0xb3, 0xb8, 0xdf, 0x5f, 0x6b, 0xc3, 0xb8, 0x5a);
const CGuid kVariaGlowB(0x8cd1e310, 0x51b2, 0x45d4, 0xa2, 0xd2, 0x4b, 0xf3, 0xe6, 0x42, 0xe8, 0x94);
const CGuid kVariaGlowC(0xc141076b, 0xaab4, 0x4b09, 0x84, 0x3c, 0x56, 0x50, 0x63, 0x2c, 0x1b, 0x25);
const CGuid kVariaGlowD(0xd183ecaf, 0xac35, 0x4a04, 0x89, 0xd3, 0x13, 0xc9, 0xd9, 0x95, 0x75, 0x47);
const CGuid kVariaGlowE(0x842f038a, 0xf6e1, 0x45a0, 0xb0, 0x09, 0xc3, 0x5d, 0xc5, 0xf4, 0xab, 0xf3);
const CGuid kVariaGlowF(0xc7ffed01, 0x49f6, 0x45a9, 0xb6, 0x86, 0x5f, 0x68, 0xd6, 0x40, 0x85, 0xe5);
const CGuid kSpiderGlowD(0xd9771a86, 0x0bdb, 0x43ca, 0x80, 0xd0, 0x41, 0x29, 0x87, 0x52, 0x82, 0xf6);
const CGuid kSpiderGlowE(0x279c68c0, 0x5004, 0x4b14, 0xba, 0xb4, 0xa5, 0x4e, 0xd6, 0x20, 0x0f, 0xa1);
const CGuid kSpiderGlowF(0xecb7a357, 0x19c1, 0x4cdb, 0x9c, 0xa2, 0xf8, 0xf4, 0xc6, 0x6d, 0x5d, 0xa3);
const CGuid kGravityGlowD(0x4cfa5130, 0x4b1a, 0x4fb4, 0x8d, 0xf7, 0xeb, 0x0c, 0xdd, 0xd9, 0xd3, 0xaa);
const CGuid kGravityGlowE(0x65e4e98e, 0x5ffd, 0x4563, 0xad, 0x61, 0x81, 0xa5, 0x3f, 0x17, 0x8f, 0x81);
const CGuid kGravityGlowF(0xac3e2c85, 0x40ad, 0x4217, 0xb0, 0x09, 0x00, 0xfd, 0xbb, 0x57, 0xcb, 0x43);
const CGuid kPhazonGlowD(0x1b0fc716, 0x944f, 0x47f9, 0xa5, 0x49, 0x65, 0xff, 0x19, 0x84, 0x75, 0x42);
const CGuid kPhazonGlowE(0x31615223, 0x8bd0, 0x4799, 0x9f, 0xbc, 0x3f, 0xae, 0xd5, 0x83, 0xc1, 0xd3);
const CGuid kPhazonGlowF(0x7a75e448, 0x5b7d, 0x4907, 0x8b, 0xc5, 0x56, 0x09, 0x80, 0xce, 0x0a, 0x61);
const CGuid kSwooshVariable(0x8f30e325, 0x09bb, 0x4e64, 0x83, 0x59, 0x21, 0x27, 0xd3, 0xb6, 0x5e, 0x75);
} // namespace

CMorphBallMP1::SBallModelInfo::~SBallModelInfo() {}

void CMorphBallMP1::CParticleVariableHandles::Initialize(const CElementGen& gen, const CGuid& a, const CGuid& b,
                                                         const CGuid& c, const CGuid& d, const CGuid& e,
                                                         const CGuid& f) {
  if (const CParticleVariablesDescription* const description = gen.GetParticleVariables().GetDescription()) {
    mHandles[0] = description->GetReal32Handle(a);
    mHandles[1] = description->GetReal32Handle(b);
    mHandles[2] = description->GetReal32Handle(c);
    mHandles[3] = description->GetReal32Handle(d);
    mHandles[4] = description->GetReal32Handle(e);
    mHandles[5] = description->GetReal32Handle(f);
  }
}

void CMorphBallMP1::CParticleVariableHandles::BindReal32(CElementGen& gen, float a, float b, float c, float d, float e,
                                                         float f) {
  CParticleVariables& variables = gen.ParticleVariables();
  variables.BindReal32(mHandles[0], a);
  variables.BindReal32(mHandles[1], b);
  variables.BindReal32(mHandles[2], c);
  variables.BindReal32(mHandles[3], d);
  variables.BindReal32(mHandles[4], e);
  variables.BindReal32(mHandles[5], f);
}

CMorphBallMP1::~CMorphBallMP1() {}

CModelDataMP1* CMorphBallMP1::GetMorphBallModel(CStateManager& mgr, IMP1EntityBaseGOC& owner, const SBallModelInfo& info,
                                                float radius) {
  const rstl::string name = rstl::string_l(info.mCharacter);
  const CObjectTag* const tag = gpResourceFactory->GetResourceIdByName(name.data());
  if (tag == nullptr) {
    return NEW CModelDataMP1();
  }
  const float diameter = 2.f * radius;
  if (tag->GetType() == 'CMDL') {
    return NEW CModelDataMP1(owner, CStaticResMPT(tag->GetId(), CScale3f(CVector3f(1.f, 1.f, 1.f) * diameter)),
                             CModelLightingDataMP1::Default());
  }
  return NEW CModelDataMP1(mgr, owner,
                           CAnimResMPT(tag->GetId(), CScale3f(CVector3f(1.f, 1.f, 1.f) * diameter),
                                       info.mAnimation.GetString(), CAnimResMPT::skInvalidAnimation.GetString(), false),
                           CAnimDataMP1::kTM_Unknown1, CModelLightingDataMP1::Default());
}

void CMorphBallMP1::InitBallParticleWakes() {
  // By collision material. Lava has none any more.
  mMaterialToWakeIndex.resize(33, kBPW_None);
  mMaterialToWakeIndex[NCollisionMaterial::kMT_Phazon] = kBPW_Phazon;
  mMaterialToWakeIndex[3] = kBPW_Dirt;
  mMaterialToWakeIndex[9] = kBPW_None; // lava
  mMaterialToWakeIndex[25] = kBPW_Snow;
  mMaterialToWakeIndex[NCollisionMaterial::kMT_MudSlow] = kBPW_Mud;
  mMaterialToWakeIndex[22] = kBPW_Sand;

  mWakeEffects.resize(8, TToken< CGenDescription >(static_cast< CGenDescription* >(nullptr)));
  mWakeEffects[2] = NParticleUtilsMP1::build_gen_description_by_name("DirtWake");
  mWakeEffects[0] = NParticleUtilsMP1::build_gen_description_by_name("PhazonWake");
  mWakeEffects[1] = NParticleUtilsMP1::build_gen_description_by_name("PhazonWakeOrange");
  mWakeEffects[3] = NParticleUtilsMP1::build_gen_description_by_name("LavaWake");
  mWakeEffects[4] = NParticleUtilsMP1::build_gen_description_by_name("SnowWake");
  mWakeEffects[5] = NParticleUtilsMP1::build_gen_description_by_name("MudWake");
  mWakeEffects[6] = NParticleUtilsMP1::build_gen_description_by_name("SandWake");
  mWakeEffects[7] = NParticleUtilsMP1::build_gen_description_by_name("RainWake");

  NScriptEffect::STransformEffectInfo info;
  info.mTransformType = 2;
  info.x4_0_ = false;
  mWakeEffectModules.resize(8);
  const auto build = [this, &info](int i) {
    mWakeEffectModules[i] = rstl::auto_ptr< CManagedEmitterEffectModule >(
        new (CMemoryPooled::AllocPooled(sizeof(CManagedEmitterEffectModule), true, IAllocator::ECategory(0xf), nullptr))
            CManagedEmitterEffectModule(mWakeEffects[i], info, nullptr));
  };
  build(2);
  build(0);
  build(1);
  build(3);
  build(4);
  build(5);
  build(6);
  build(7);
  mWakeEffectStopped.resize(8, false);
}

void CMorphBallMP1::SetMorphBallType(CStateManager& mgr) {
  const CPlayerStateMP1& state = *GameLogicMP1(mgr).GetPlayerState();
  const bool spiderBall = state.HasPowerUp(CPlayerStateMP1::kIT_SpiderBall);
  int suit = state.GetCurrentSuitRaw();
  if (state.IsRenderFusionSuit()) {
    suit += 4;
  }
  int modelId = spiderBall ? suit + 4 : suit;
  if (state.IsRenderFusionSuit()) {
    modelId += 100;
  }
  if (mLoadedModelId == modelId) {
    return;
  }
  mLoadedModelId = modelId;
  if (spiderBall) {
    mBallModel.reset(GetMorphBallModel(mgr, *mPlayer.GetOwnerGOC(), skSpiderBalls[suit], mRadius));
    for (int i = 0; i < 5; ++i) {
      mLowPolyBallModels[i].reset(GetMorphBallModel(mgr, *mPlayer.GetOwnerGOC(), skLowPolySpiderBalls[suit], mRadius));
    }
    if (skGlassModels[suit].mCharacter != nullptr) {
      mSpiderBallGlassModel.reset(GetMorphBallModel(mgr, *mPlayer.GetOwnerGOC(), skGlassModels[suit], mRadius));
    } else {
      mSpiderBallGlassModel.reset(nullptr);
    }
    mBallGlowColorIdx = skSpiderBallColorIndices[suit];
  } else {
    mBallModel.reset(GetMorphBallModel(mgr, *mPlayer.GetOwnerGOC(), skNormalBalls[suit], mRadius));
    for (int i = 0; i < 5; ++i) {
      mLowPolyBallModels[i].reset(GetMorphBallModel(mgr, *mPlayer.GetOwnerGOC(), skNormalLowPolyBalls[suit], mRadius));
    }
    mBallGlowColorIdx = skNormalBallColorIndices[suit];
  }
  const float diameter = 2.f * gpTweakPlayer->GetPlayerBallHalfExtent();
  mBallModel->SetScale(CVector3f(diameter, diameter, diameter));
  if (CAnimDataMP1* const animData = mBallModel->AnimationData()) {
    const CPASAnimParmData parms(0x74ffe0de, CPASAnimParm::FromEnum(0));
    animData->SetAnimation(CAnimPlaybackParmsMP1(animData->FindFirstPASAnimation(parms, 100.f).second,
                                                 CAnimPlaybackParmsMP1::kL_Default, false));
  }
  SetCurrentAreaId(mgr, mAreaId);
}

void CMorphBallMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& planes) {
  if (mBoostLightFactor == 1.f || mBallModel->AnimationData() == nullptr) {
    return;
  }
  mBallModel->AnimationData()->PreRender(mgr);
  const bool raining = GameLogicMP1(mgr).GetEnvFxManager()->IsEffectActive(NGameAreaMP1::EEnvFxType(2));
  mBallModel->RequestSkinnedModelSurfaceData(NormalModel(), NModelSurfaceDataMPT::EGenerationState(raining));
  if (mRainSplashGen.get() != nullptr && mSurfaceData.get() != nullptr && mRainSplashGen->IsRaining() &&
      mSurfaceData->IsReady()) {
    if (const CChar* const chr = mBallModel->GetAnimationData()->GetChar()) {
      const CAnimRenderDataRef& renderData = chr->GetRender()->GetRenderData();
      if (renderData.Get() != nullptr) {
        mRainSplashGen->GeneratePoints(mSurfaceData, GetBallToWorld() * CTransform4f::Scale(mBallModel->GetScale()),
                                       renderData);
      }
    }
  }
}

void CMorphBallMP1::RenderEnergyDrainEffects(const CStateManager& mgr) const {
  const rstl::vector< CEnergyDrainSourceMP1 >& sources = mPlayer.GetEnergyDrain().GetEnergyDrainSources();
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (rstl::vector< CEnergyDrainSourceMP1 >::const_iterator it = sources.begin(); it != sources.end(); ++it) {
    if (const CMetroidBetaMP1* const metroid =
            TCastToConstPtr< CMetroidBetaMP1 >(logic.GetObjectById(it->GetEnergyDrainSourceId()))) {
      metroid->RenderHitBallEffect(mgr);
      return;
    }
  }
}

void CMorphBallMP1::RenderBallShadow(const CStateManager& mgr) const {
  if (mShadow.get() != nullptr && mShadow->Valid()) {
    mShadow->AddToRenderer(*GameLogicMP1(mgr).RenderCommandState());
  }
}

void CMorphBallMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_Deleted:
    DeleteLight(mgr);
    if (mRollSfx.IsValid()) {
      mRollSfx.Stop();
      mRollSfx.SetNull();
    }
    if (mSpiderSfx.IsValid()) {
      mSpiderSfx.Stop();
      mSpiderSfx.SetNull();
    }
    if (mBoostSfx.IsValid()) {
      mBoostSfx.Stop();
      mBoostSfx.SetNull();
    }
    if (x2518_.IsValid()) {
      x2518_.Stop();
      x2518_.SetNull();
    }
    if (mWallHitSfx.IsValid()) {
      mWallHitSfx.Stop();
      mWallHitSfx.SetNull();
    }
    mBallModel.reset(nullptr);
    for (int i = 0; i < 5; ++i) {
      mLowPolyBallModels[i].reset(nullptr);
    }
    mSpiderBallGlassModel.reset(nullptr);
    mFrozenBallModel.reset(nullptr);
    mShadow.reset(nullptr);
    for (int i = 0; i < 5; ++i) {
      mTransitionShells[i].reset(nullptr);
    }
    break;
  case kSM_Registered:
    mBallInnerGlowHandles[0].Initialize(*mBallInnerGlowGens[0], kGlowA, kGlowB, kGlowC, kPowerGlowD, kPowerGlowE,
                                        kPowerGlowF);
    mBallInnerGlowHandles[1].Initialize(*mBallInnerGlowGens[1], kVariaGlowA, kVariaGlowB, kVariaGlowC, kVariaGlowD,
                                        kVariaGlowE, kVariaGlowF);
    mBallInnerGlowHandles[2].Initialize(*mBallInnerGlowGens[2], kGlowA, kGlowB, kGlowC, kSpiderGlowD, kSpiderGlowE,
                                        kSpiderGlowF);
    mBallInnerGlowHandles[3].Initialize(*mBallInnerGlowGens[3], kGlowA, kGlowB, kGlowC, kGravityGlowD, kGravityGlowE,
                                        kGravityGlowF);
    mBallInnerGlowHandles[4].Initialize(*mBallInnerGlowGens[4], kGlowA, kGlowB, kGlowC, kPhazonGlowD, kPhazonGlowE,
                                        kPhazonGlowF);
    if (const CParticleVariablesDescription* const description =
            mSlowBlueTailSwooshGen->GetParticleVariables().GetDescription()) {
      x22ae_ = description->GetReal32Handle(kSwooshVariable);
    }
    if (const CParticleVariablesDescription* const description =
            mSlowBlueTailSwooshGen2->GetParticleVariables().GetDescription()) {
      x22b0_ = description->GetReal32Handle(kSwooshVariable);
    }
    break;
  default:
    break;
  }
}

bool CMorphBallMP1::UpdateMarbleDynamics(CStateManager& mgr, float dt, const CVector3f& point) {
  const float maxAcceleration = gpTweakBall->GetMaxBallTranslationAcceleration(mPlayer.GetSurfaceRestraint());
  bool turnAround = false;
  if (mPlayer.GetSpeed(mgr) < 3.f && mBoostControlForce.Magnitude() > 0.95f * maxAcceleration) {
    CVector3f localForce = mSurfaceToWorld.TransposeRotate(CVector3f(mPlayer.GetConstantForceWR(mgr)));
    CVector3f localControlForce = mSurfaceToWorld.TransposeRotate(mBoostControlForce);
    localForce.SetY(0.f);
    localControlForce.SetY(0.f);
    if (localForce.IsNormalizable() && localControlForce.IsNormalizable() &&
        CVector3f::Dot(localForce.AsNormalized(), localControlForce.AsNormalized()) < -0.9f) {
      turnAround = true;
    }
  }

  if (turnAround) {
    const CVector3f axis = CVector3f::Cross(mSurfaceToWorld.GetColumn(1), mBoostControlForce);
    const float radius = gpTweakPlayer->GetPlayerBallHalfExtent();
    if (axis.IsNormalizable()) {
      SpinToSpeed(mgr, 25.f / radius, axis.AsNormalized(), 800.f);
    }
  } else {
    const CVector3f velocity = mPlayer.GetVelocityWR(mgr);
    const CVector3f ballToPoint =
        point - (mPlayer.GetTranslation() + CVector3f(0.f, gpTweakPlayer->GetPlayerBallHalfExtent(), 0.f));
    const CVector3f spinVelocity = CVector3f::Cross(mPlayer.GetAngularVelocityWR(mgr), ballToPoint);
    CVector3f slipVelocity = velocity - spinVelocity;
    const float minLiftSpeed = mSpiderBallState == kSBS_Active ? -1.f : 0.4f;
    float liftSpeed = 0.f;
    if (uint(mLiftSpeedAvg.size()) > 3) {
      liftSpeed = mLiftSpeedAvg[0];
      liftSpeed = rstl::min_val(liftSpeed, mLiftSpeedAvg[1]);
      liftSpeed = rstl::min_val(liftSpeed, mLiftSpeedAvg[2]);
    }
    if (slipVelocity.MagSquared() > 0.16000001f && liftSpeed > minLiftSpeed) {
      if (slipVelocity.Magnitude() > 25.132742f) {
        slipVelocity = slipVelocity.AsNormalized() * 3.1415927f * 8.f;
      }
      const CVector3f newVelocity = velocity + spinVelocity;
      if (newVelocity.IsNormalizable()) {
        const float tireFactor = mTireMode && mSpiderBallState != kSBS_Active ? 0.25f : 1.f;
        const float slipFactor = gpTweakBall->GetBallSlipFactor(
            mSpiderBallState == kSBS_Active ? CPlayerMP1::kSR_Normal : mPlayer.GetSurfaceRestraint());
        const float scale = tireFactor * (slipVelocity.Magnitude() * slipFactor) * -0.5f /
                            gpTweakPlayer->GetPlayerBallHalfExtent();
        const CVector3f force = scale * newVelocity.AsNormalized();
        mPlayer.ApplyTorqueWR(mgr, CVector3f::Cross(ballToPoint.AsNormalized(), force));
      }
    }
  }

  if (!(mPlayer.GetSpeed(mgr) >= GetMinimumAlignmentSpeed())) {
    return false;
  }
  const CVector3f playerRight = mPlayer.GetTransform().GetColumn(0);
  CVector3f surfaceRight = mSurfaceToWorld.GetColumn(0);
  if (CVector3f::Dot(playerRight, surfaceRight) < 0.f) {
    surfaceRight = -surfaceRight;
  }
  const CVector3f up = CVector3f::Cross(playerRight, surfaceRight);
  if (up.IsNormalizable()) {
    if (!mTireMode) {
      const CVector3f impulse = 2.f * gpTweakBall->GetTireness() * up.AsNormalized();
      mPlayer.SetAngularImpulseWR(mgr, CAxisAngle(impulse + mPlayer.GetAngularImpulseWR(mgr)));
    } else {
      const CVector3f right(1.f, 0.f, 0.f);
      const CVector3f localRight = GetBallToWorld().TransposeRotate(surfaceRight);
      mPlayer.RotateInOneFrameOR(mgr, CQuaternion::ShortestRotationArc(right, localRight), dt);
    }
  }
  return up.Magnitude() < (GetIsInHalfPipeMode() ? 0.2f : 0.05f);
}

void CMorphBallMP1::ComputeLiftForces(const CVector3f& controlForce, const CVector3f& velocity, CStateManager& mgr) {
  mLiftSpeedAvg.push_front(velocity.Magnitude());
  mLiftControlForceAvg.push_front(controlForce);

  const NPlayer::EPlayerMovementState state = mPlayer.GetPlayerMovementState();
  if (state == NPlayer::kMS_ApplyJump) {
    // In the air: up an edge that it touches from below.
    const CCollisionContact* contact = nullptr;
    for (int i = 0; i < mCollisionInfos.GetImpacts().size(); ++i) {
      const CCollisionContact& other = mCollisionInfos.GetImpact(i).GetOtherContact(mPlayer.GetUniqueId());
      if (other.GetType() == CCollisionContact::kCT_Edge ||
          ((other.GetMaterial().GetFilters() & 1) != 0 && other.GetNormal().GetY() > 0.f)) {
        contact = &other;
        break;
      }
    }
    if (contact == nullptr) {
      return;
    }
    const CVector3f& point = contact->GetCollisionPoint(mCollisionInfos);
    const CVector3f center =
        CVector3f(0.f, mRadius + 0.f, 0.f) + (mPlayer.GetTranslation() + mPlayer.GetPrimitiveOffset());
    if (!(point.GetY() - center.GetY() < 0.f)) {
      return;
    }
    const CVector3f toPoint(point.GetX() - center.GetX(), 0.f, point.GetZ() - center.GetZ());
    const CVector3f direction = CVector3f(controlForce.GetX(), 0.f, controlForce.GetZ()).AsNormalizedOrZero();
    if (!(CVector3f::Dot(toPoint, direction) > 0.f)) {
      return;
    }
    if (GameLogicMP1(mgr).RayStaticIntersection(center, direction, 2.f * mRadius, skSolidFilter).IsValid() ||
        !HasRoomToStepUp(mgr, direction)) {
      return;
    }
    mPlayer.ApplyForceWR(mgr, (direction + CVector3f(0.f, 1.f, 0.f)) * 45000.f, CAxisAngle::ZeroRotation());
    mPlayer.ApplyImpulseWR(mgr, CVector3f::skZeroVector,
                           CAxisAngle(mSurfaceToWorld.GetColumn(0) * -1000.f * 1.5f));
    return;
  }
  if (state != NPlayer::kMS_OnGround && state != NPlayer::kMS_FallingMorphed) {
    return;
  }

  if (mCollisionInfos.GetImpacts().size() == 0) {
    return;
  }
  bool wall = false;
  for (int i = 0; !wall && i < mCollisionInfos.GetImpacts().size(); ++i) {
    wall |= NCollisionUtils::is_wall_normal(
        mCollisionInfos.GetImpact(i).GetOtherContact(mPlayer.GetUniqueId()).GetNormal());
  }
  if (!wall) {
    return;
  }
  const CVector3f force = *mLiftControlForceAvg.GetAverage() * 12000.f;
  const float forceMagnitude = force.Magnitude();
  if (!(forceMagnitude > 11500.f)) {
    return;
  }
  const rstl::optional_object< float > averageSpeed = mLiftSpeedAvg.GetAverage();
  const float speed = averageSpeed.valid() ? *averageSpeed : 0.f;
  if (!(speed < 4.f)) {
    return;
  }
  const CTransform4f primitiveXf = static_cast< const CPhysicsActorMP1& >(mPlayer).GetPrimitiveTransform();
  const CAABox bounds = mPlayer.GetCollisionPrimitive()->GetTransformedAABox(primitiveXf);
  const CAABox liftBounds(bounds.GetMinPoint() + CVector3f(-0.1f, 0.05f, -0.1f),
                          bounds.GetMaxPoint() + CVector3f(0.1f, -0.05f, 0.1f));
  if (!NPhysicsCollision::GetCollisionWithWorld_Boolean(*mgr.PhysicsWorld(), liftBounds, CPassAllCollisionFilter())) {
    return;
  }
  const CVector3f position =
      primitiveXf.GetTranslation() + BallOffset(gpTweakPlayer->GetPlayerBallHalfExtent() * 1.75f);
  const CVector3f direction = 1.f / forceMagnitude * force;
  if (GameLogicMP1(mgr).RayStaticIntersection(position, direction, 1.4f, skSolidFilter).IsValid() ||
      !HasRoomToStepUp(mgr, direction)) {
    return;
  }
  const float scale = 1.f - CMath::NeonMax(speed - 3.f, 0.f);
  mPlayer.ApplyForceWR(mgr, CVector3f(0.f, scale * 40000.f, 0.f), CAxisAngle::ZeroRotation());
  mPlayer.ApplyImpulseWR(mgr, CVector3f::skZeroVector, CAxisAngle(scale * (mSurfaceToWorld.GetColumn(0) * -1000.f)));
}

void CMorphBallMP1::UpdateBallDynamics(CStateManager& mgr, float dt) {
  CVector3f contactNormal(0.f, 0.f, 0.f);
  CVector3f contactPoint(0.f, 0.f, 0.f);
  const float frames = dt * 60.f;
  mPlayer.SetAngularVelocityWR(mgr, CAxisAngle(powf(0.95f, frames) * mPlayer.GetAngularVelocityWR(mgr)));
  mBallCloseToCollision = BallCloseToCollision(mgr, sSpiderTouchDistance, skSolidFilter);
  UpdateHalfPipeStatus(mgr, dt);
  mTimeSinceBombJump = CMath::NeonMin(mTimeSinceBombJump + dt, 100.f);
  mDisableControlCooldown = __builtin_fmaxf(mDisableControlCooldown - dt, 0.f);
  mDisableSpiderBallTime = __builtin_fmaxf(mDisableSpiderBallTime - dt, 0.f);

  if (mSpiderBallState == kSBS_Active) {
    mSurfaceToWorld = CalculateSurfaceToWorld(mPlayerToSpiderNormal, mSpiderTrackPoint, mSpiderInterpBetweenPoints);
    mTireLeanAngle = 0.f;
    if (!mTireMode) {
      SwitchToTire();
    }
    mTireInterpolating = true;
    mTireInterpSpeed = -1.f;
    UpdateMarbleDynamics(mgr, dt, mSpiderTrackPoint);
  } else if (mPlayer.GetSurfaceRestraint() == CPlayerMP1::kSR_Air) {
    mTireLeanAngle = 0.f;
  } else if (CalculateBallContactInfo(contactNormal, contactPoint)) {
    mSurfaceToWorld = CalculateSurfaceToWorld(contactNormal, contactPoint, mPlayer.GetLookDir());
    const float speed = mPlayer.GetSpeed(mgr);
    if (speed < gpTweakBall->GetTireToMarbleThresholdSpeed() && mTireMode) {
      SwitchToMarble();
    }
    if (UpdateMarbleDynamics(mgr, dt, contactPoint) && speed >= gpTweakBall->GetMarbleToTireThresholdSpeed() &&
        !mTireMode) {
      SwitchToTire();
    }
    if (mTireMode) {
      const CVector3f& force = mPlayer.GetForceWR(mgr);
      const float acceleration = mPlayer.GetTransform().TransposeRotate(force).GetX();
      mTireLeanAngle = acceleration / gpTweakBall->GetMaxBallTranslationAcceleration(mPlayer.GetSurfaceRestraint()) *
                       gpTweakBall->GetMaxLeanAngle() * gpTweakBall->GetForceToLeanGain();
      mTireLeanAngle = CMath::Clamp(-gpTweakBall->GetMaxLeanAngle(), mTireLeanAngle, gpTweakBall->GetMaxLeanAngle());
      if (CVector3f::Dot(mPlayer.GetTransform().GetColumn(0), mSurfaceToWorld.GetColumn(0)) > 0.f) {
        mTireLeanAngle = -mTireLeanAngle;
      }
    }
  }

  float tiltDelta = mTireLeanAngle - mBallTiltAngle;
  tiltDelta += float(int(tiltDelta * 0.15915494f)) * -6.2831855f;
  if (tiltDelta > 3.1415927f) {
    tiltDelta -= 6.2831855f;
  } else if (tiltDelta < -3.1415927f) {
    tiltDelta += 6.2831855f;
  }
  const float leanSpeed = __builtin_fabsf(tiltDelta) * gpTweakBall->GetMaxLeanAngle() * gpTweakBall->GetLeanTrackingGain();
  if (tiltDelta > 0.05f) {
    mBallTiltAngle += leanSpeed * dt;
  } else if (tiltDelta < -0.05f) {
    mBallTiltAngle -= leanSpeed * dt;
  } else {
    mBallTiltAngle = mTireLeanAngle;
  }

  if (mSpiderBallState != kSBS_Active) {
    ApplyFriction(mgr, frames * CalculateSurfaceFriction());
  } else {
    DampLinearAndAngularVelocities(mgr, mLinVelDamp, mAngVelDamp, dt);
  }
  if (mSpiderBallState != kSBS_Active) {
    ApplyGravity(mgr);
  }
  mCollisionInfos.Clear();
  mBallOrientAvg.push_front(CQuaternion::FromMatrix(GetBallToWorld()));
  mBallPosAvg.push_front(GetBallToWorld().GetTranslation());
  if (mPlayer.GetPlayerMovementState() == NPlayer::kMS_OnGround) {
    mPlayer.SetConstantForceWR(mgr, mPlayer.GetConstantForceWR(mgr) * 0.76f);
    mPlayer.SetForceWR(mgr, mPlayer.GetForceWR(mgr) * 0.76f);
  }
}

namespace {
constexpr CColor4f kBlack(0.f, 0.f, 0.f, 1.f);
constexpr CColor4f kWhite(1.f, 1.f, 1.f, 1.f);

template < typename T, int N >
inline rstl::optional_object< T > GetEntry(const TReservedAverage< T, N >& average, int i) {
  if (uint(i) < uint(average.size())) {
    return rstl::optional_object< T >(average[i]);
  }
  return rstl::optional_object< T >();
}
} // namespace

void CMorphBallMP1::UpdateEffects(float dt, CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CTransform4f swooshToWorld = GetSwooshToWorld();
  {
    CParticleVariables& variables = mSlowBlueTailSwooshGen->ParticleVariables();
    CParticleVariables& variables2 = mSlowBlueTailSwooshGen2->ParticleVariables();
    const float speed = mPlayer.GetVelocityWR(mgr).Magnitude();
    const float normal = GetBallNormalSwooshIntensity();
    const float boosted = GetBallBoostedSwooshIntensity();
    const float t = mBoostDrainTime > 0.f ? CMath::Clamp(0.f, (speed + -25.f) / 15.f, 1.f) : 0.f;
    const float intensity = normal + (boosted - normal) * t;
    variables.BindReal32(x22ae_, intensity);
    variables2.BindReal32(x22b0_, intensity);
  }

  const auto updateSwoosh = [&swooshToWorld, dt](CParticleSwoosh& swoosh, const CVector3f& offset) {
    swoosh.SetExternalTranslation(swooshToWorld.Rotate(offset) + swooshToWorld.GetTranslation());
    swoosh.SetExternalRotation(CQuaternion::FromMatrix(swooshToWorld.GetRotation()));
    swoosh.Update(dt, NParticle::TUpdateFlags(1));
  };
  updateSwoosh(*mSlowBlueTailSwooshGen, CVector3f(-0.03f, 0.f, 0.f));
  updateSwoosh(*mSlowBlueTailSwooshGen2, CVector3f(0.03f, 0.f, 0.f));
  updateSwoosh(*mSlowBlueTailSwoosh2Gen, CVector3f(-0.f, 0.6f, 0.f));
  updateSwoosh(*mSlowBlueTailSwoosh2Gen2, CVector3f(-0.f, -0.6f, 0.f));

  const auto start = [this, &mgr](CManagedEmitterEffectModule& module) {
    module.Start(*mPlayer.GetOwnerGOC()->EntityGOC(), mgr, NScriptEffect::EStartBehavior(1), mPlayer.GetParticleData(),
                 2);
  };

  // The spray behind it in the rain.
  bool rainWake = false;
  if (mPlayer.GetPlayerMovementState() == NPlayer::kMS_OnGround &&
      logic.GetEnvFxManager()->IsEffectActive(NGameAreaMP1::EEnvFxType(2)) &&
      logic.GetEnvFxManager()->GetRainMagnitude() > 0.f && logic.GetEnvFxManager()->IsSplashActive()) {
    start(*mWakeEffectModules[7]);
    rainWake = true;
  } else {
    mWakeEffectModules[7]->Stop(NScriptEffect::kSB_Reset);
  }
  const float rainMagnitude = logic.GetEnvFxManager()->GetRainMagnitude();
  mWakeEffectModules[7]->SetGeneratorRateScalar(
      __builtin_fminf(2.f * rainMagnitude * mPlayer.GetFlatMoveSpeed() / mPlayer.GetBallMaxVelocity(), 1.f));
  if (rainWake) {
    mWakeEffectModules[7]->SetupTransforms(
        CTransform4f::LookAt(mPlayer.GetTranslation() + mPlayer.GetMovementDirection(), mPlayer.GetTranslation(),
                             CVector3f::skUpVector, 1.9073486e-06f));
  }
  mWakeEffectModules[7]->UpdateEffects(mgr, dt);
  if (mWakeEffectIdx != -1) {
    mWakeEffectModules[mWakeEffectIdx]->UpdateEffects(mgr, dt);
  }
  for (int i = 0; i < 8; ++i) {
    if (mWakeEffectStopped[i] && mWakeEffectIdx != i) {
      if (mWakeEffectModules[i]->IsFinished()) {
        mWakeEffectStopped[i] = false;
      } else {
        mWakeEffectModules[i]->UpdateEffects(mgr, dt);
      }
    }
  }

  if (mWallSparkFrameCountdown > 0 && (mWallSparkFrameCountdown -= PORT_SIXTIETHS) == 0 && mWallSparkEffect.get() != nullptr) {
    mWallSparkEffect->Stop(NScriptEffect::kSB_Reset);
  }
  if (mWallSparkEffect.get() != nullptr) {
    mWallSparkEffect->UpdateEffects(mgr, dt);
  }

  // Bubbles under water, and what it leaves on the surface of lava.
  if (x20e0_.get() != nullptr) {
    if (mPlayer.GetVelocityWR(mgr).Magnitude() >= 5.f && mPlayer.ShouldGenerateUnderWaterBubbles(mgr)) {
      start(*x20e0_);
      CVector3f position = GetBallCenter();
      position.SetY(position.GetY() + gpTweakPlayer->GetPlayerBallHalfExtent() * -0.5f);
      x20e0_->SetupTransforms(CTransform4f::Translate(position));
    } else {
      x20e0_->Stop(NScriptEffect::kSB_Reset);
    }
    x20e0_->UpdateEffects(mgr, dt);
  }
  if (x20e8_.get() != nullptr) {
    const float speed = mPlayer.GetVelocityWR(mgr).Magnitude();
    const CVector3f center = GetBallCenter();
    float depth;
    if (ShouldGenerateUnderLavaVFX(mgr, center, depth)) {
      const CVector3f position =
          center + CVector3f::skUpVector * CMath::FastMax(depth, gpTweakPlayer->GetPlayerBallHalfExtent());
      if (speed > 2.f) {
        start(*x20e8_);
        x20e8_->SetupTransforms(CTransform4f::Translate(position));
        x20f0_->Stop(NScriptEffect::kSB_Reset);
      } else {
        start(*x20f0_);
        x20f0_->SetupTransforms(CTransform4f::Translate(position));
        x20e8_->Stop(NScriptEffect::kSB_Reset);
      }
    } else {
      x20f0_->Stop(NScriptEffect::kSB_Reset);
      x20e8_->Stop(NScriptEffect::kSB_Reset);
    }
    x20e8_->UpdateEffects(mgr, dt);
    x20f0_->UpdateEffects(mgr, dt);
  }

  if (BallInnerGlow().get() != nullptr) {
    NParticleUtilsMP1::elementgen_set_global_translation(*BallInnerGlow(), swooshToWorld.GetTranslation());
    BallInnerGlow()->Update(dt, NParticle::TUpdateFlags(1));
  }
  mSpiderBallMagnetEffectGen->Update(dt, NParticle::TUpdateFlags(1));

  mBoostOverLightFactor = CMath::NeonMax(mBoostOverLightFactor + -0.03f, 0.f);
  if (mBoostOverLightFactor == 0.f) {
    mBoostLightFactor = CMath::NeonMax(mBoostLightFactor + -0.04f, 0.f);
  }
  if (mInBoost) {
    mBoostOverLightFactor = 1.f;
    mBoostLightFactor = 1.f;
  } else {
    mBoostLightFactor = CMath::NeonMin(
        rstl::max_val(mBoostChargeTime / gpTweakBall->GetBoostBallMaxChargeTime(), mBoostLightFactor), 1.f);
  }

  UpdateMorphBallTransitionFlash(mgr, dt);
  UpdateMorphBallIceBreak(mgr, dt);

  if (IsMorphBallTransitionFlashValid() && mMorphBallTransitionFlashGen->SystemHasLight()) {
    CParticleVariables& variables = mMorphBallTransitionFlashGen->ParticleVariables();
    const CColor4f color = GetBallLightColor().AsColor4f();
    variables.BindColor(mTransitionFlashColor, CColor4f16::FromColor4f(color));
    if (mPlayer.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphing) {
      const float t = mPlayer.GetMorphFactor();
      if (t < 0.5f) {
        variables.BindColor(mTransitionFlashColor,
                            CColor4f16::FromColor4f(CColor4f::Lerp(kBlack, color,
                                                                   __builtin_fminf(t + t, 1.f))));
      }
    } else if (mPlayer.GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphing) {
      const float t = mPlayer.GetMorphFactor();
      variables.BindColor(mTransitionFlashColor,
                          CColor4f16::FromColor4f(CColor4f::Lerp(color, kBlack, t)));
    } else {
      variables.BindColor(mTransitionFlashColor, CColor4f16::FromColor4f(CColor4f::Lerp(
                                                     color, kWhite, mBoostLightFactor)));
    }
  } else {
    float boost = 0.f;
    if (mBoostChargeTime != 0.f || mBoostDrainTime != 0.f) {
      boost = mBoostDrainTime == 0.f ? mBoostChargeTime / gpTweakBall->GetBoostBallMaxChargeTime()
                                     : 1.f - mBoostDrainTime / gpTweakBall->GetBoostBallDrainTime();
    }
    float depth = 0.f;
    if (mPlayer.GetX1077_2()) {
      depth = 2.f * gpTweakPlayer->GetPlayerBallHalfExtent();
    } else if (mPlayer.IsInFluid()) {
      const CScriptWaterMP1* const water = TCastToConstPtr< CScriptWaterMP1 >(logic.GetObjectById(mPlayer.InFluidId()));
      if (water != nullptr && water->FluidPlane().GetFluidType() == CFluidPlaneMP1::kFT_NormalWater) {
        depth = mPlayer.GetDistanceUnderWater();
      }
    }
    if (depth > 0.f) {
      const float inFluid = CMath::Clamp(0.f, 2.f * dt + x22a8_, 1.f);
      x22a8_ = CMath::FastMin(inFluid,
                              CMath::Clamp(0.f, depth * 0.5f / gpTweakPlayer->GetPlayerBallHalfExtent(), 1.f));
    } else {
      x22a8_ = CMath::Clamp(0.f, x22a8_ + dt * -4.f, 1.f);
    }
    if (BallInnerGlow().get() != nullptr) {
      const auto mix = [this, boost](float inAir, float boostedInAir, float inFluid, float boostedInFluid) {
        const float air = inAir + boost * (boostedInAir - inAir);
        const float fluid = inFluid + boost * (boostedInFluid - inFluid);
        return air + x22a8_ * (fluid - air);
      };
      const float intensity =
          mix(GetInnerGlowNormalIntensityPrimary(kFS_InAir), GetInnerGlowBoostedIntensityPrimary(kFS_InAir),
              GetInnerGlowNormalIntensityPrimary(kFS_InFluid), GetInnerGlowBoostedIntensityPrimary(kFS_InFluid));
      const float lightIntensity =
          mix(GetInnerGlowNormalLightIntensity(kFS_InAir), GetInnerGlowBoostedLightIntensity(kFS_InAir),
              GetInnerGlowNormalLightIntensity(kFS_InFluid), GetInnerGlowBoostedLightIntensity(kFS_InFluid));
      const float lightRadius =
          mix(GetInnerGlowNormalLightRadius(kFS_InAir), GetInnerGlowBoostedLightRadius(kFS_InAir),
              GetInnerGlowNormalLightRadius(kFS_InFluid), GetInnerGlowBoostedLightRadius(kFS_InFluid));
      const float lightInnerRadius =
          mix(GetInnerGlowNormalLightInnerRadius(kFS_InAir), GetInnerGlowBoostedLightInnerRadius(kFS_InAir),
              GetInnerGlowNormalLightInnerRadius(kFS_InFluid), GetInnerGlowBoostedLightInnerRadius(kFS_InFluid));
      const float lightInnerAngle =
          mix(GetInnerGlowNormalLightInnerAngle(kFS_InAir), GetInnerGlowBoostedLightInnerAngle(kFS_InAir),
              GetInnerGlowNormalLightInnerAngle(kFS_InFluid), GetInnerGlowBoostedLightInnerAngle(kFS_InFluid));
      const float lightOuterAngle =
          mix(GetInnerGlowNormalLightOuterAngle(kFS_InAir), GetInnerGlowBoostedLightOuterAngle(kFS_InAir),
              GetInnerGlowNormalLightOuterAngle(kFS_InFluid), GetInnerGlowBoostedLightOuterAngle(kFS_InFluid));
      BallInnerGlowParticleHandles().BindReal32(*BallInnerGlow(), intensity, lightIntensity, lightRadius,
                                                lightInnerRadius, lightInnerAngle, lightOuterAngle);
    }
  }

  const bool spider = mSpiderBallState == kSBS_Active;
  const CVector3f ballPosition = GetBallToWorld().GetTranslation();
  if (spider) {
    CreateSpiderBallParticles(ballPosition, mSpiderTrackPoint);
  }
  if (mBoostBallGlowGen.get() != nullptr) {
    const CTransform4f rotation = mPlayer.GetTransform().GetRotation();
    mBoostBallGlowGen->EnableSystem(spider);
    mBoostBallGlowGen->EnableSystemLights(spider);
    NParticleUtilsMP1::particlegen_set_global_translation(*mBoostBallGlowGen, ballPosition);
    NParticleUtilsMP1::particlegen_set_global_orientation(*mBoostBallGlowGen, rotation);
    NParticleUtilsMP1::particlegen_update(*mBoostBallGlowGen, dt);
  }
  if (mSpiderBallState == kSBS_Active) {
    mSpiderLightFactor = CMath::NeonMin(mSpiderLightFactor + 0.25f, 1.f);
  } else {
    mSpiderLightFactor = CMath::NeonMax(mSpiderLightFactor + -0.15f, 0.f);
  }
}

void CMorphBallMP1::Render(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CTransform4f ballToWorld = GetBallToWorld();
  if (mTireMode) {
    const CVector3f lookDir = mPlayer.GetLookDir();
    ballToWorld = ballToWorld * CQuaternion::AxisAngle(CUnitVector3f(ballToWorld.TransposeRotate(lookDir)),
                                                       CRelAngle::FromRadians(mBallTiltAngle))
                                    .BuildTransform4f();
  }

  const float deathTime = mPlayer.GetDeathTime();
  if (deathTime > 0.f) {
    const float alpha = 1.f - logic.GetPlayerDeadAlpha(CStateManagerGameLogicMP1::kPDA_Ball);
    mBallModel->Render(*logic.RenderCommandState(), mgr, ballToWorld,
                       CModelFlagsMPT::Additive(CColor4f(1.f, 1.f, 1.f, alpha)).DepthCompareUpdate(true, false),
                       nullptr);
  }

  CModelFlagsMPT flags = CModelFlagsMPT::Normal();
  const bool boosting = !(mBoostChargeTime <= 0.f) || !(mBoostDrainTime <= 0.f);
  if (mDamageEffect > 0.f || boosting) {
    CColor4f color = kBlack;
    if (mDamageEffect > 0.f) {
      color = CColor4f::AddRGB(
          color, CColor4f::ScaleRGB(CColor4f(mDamageEffect, 0.f, 0.f, 1.f), GetBallDamagedHullFlashIntensity()), 1.f);
    }
    if (boosting) {
      const CColor4f glow = CColor4f::ScaleRGB(GetBallBoostedHullGlowColor(), GetBallBoostedHullGlowIntensity());
      const float t = mBoostDrainTime == 0.f ? mBoostChargeTime / gpTweakBall->GetBoostBallMaxChargeTime()
                                             : 1.f - mBoostDrainTime / gpTweakBall->GetBoostBallDrainTime();
      color = CColor4f::AddRGB(color, CColor4f::Lerp(CColor4f(0.f, 0.f, 0.f, 1.f), glow, t), 1.f);
    }
    flags = CModelFlagsMPT::ColorAdd(color).WithOtherFlags(
        CModelFlagsMPT::TFlags(1 << kMF_Unknown14));
  }
  mBallModel->Render(*logic.RenderCommandState(), mgr, ballToWorld, flags, nullptr);
  if (mRainSplashGen.get() != nullptr && mRainSplashGen->IsRaining()) {
    mRainSplashGen->Render(mgr, CTransform4f::Translate(ballToWorld.GetTranslation()));
  }

  const float speed = mPlayer.GetVelocityWR(mgr).Magnitude();
  if (mDamageEffect > 0.25f) {
    RenderDamageEffects(mgr, ballToWorld);
  } else if (!(deathTime > 0.f) && mBoostOverLightFactor > 0.f) {
    // Where it was before, weaker from near.
    const CVector3f cameraPosition =
        mgr.GetDisplayManager()->GetCameraManager()->GetCurrentCamera(mgr)->GetTransform().GetTranslation();
    const float distance = (cameraPosition - GetBallToWorld().GetTranslation()).Magnitude();
    const float t = CMath::Clamp(0.f, (distance + -1.5f) * ReciprocalEstimateF(10.f - 1.5f), 1.f);
    const float fade = (1.f - t) * 0.2f + 0.f;
    const int count = rstl::min_val(int(speed * 0.5f), 5);
    for (int i = 0; i < count; ++i) {
      if (mLowPolyBallModels[i].get() != nullptr) {
        const float alpha =
            (1.f - ReciprocalEstimateF(5.f) * float(i)) * mBoostOverLightFactor * 0.2f - fade;
        if (alpha > 0.f) {
          const CTransform4f xf = CTransform4f::Translate(*GetEntry(mBallPosAvg, i)) *
                                  GetEntry(mBallOrientAvg, i)->BuildTransform4f();
          mLowPolyBallModels[i]->Render(*logic.RenderCommandState(), mgr, xf,
                                        CModelFlagsMPT::Additive(alpha).DepthCompareUpdate(true, false), nullptr);
        }
      }
    }
  }

  const uchar swooshAlpha = uchar(int(mTireFactor / mMaxTireFactor * 255.f));
  const CColor4i normalColor = GetBallNormalSwooshColor();
  const CColor4i normalSwoosh(normalColor.GetRed(), normalColor.GetGreen(), normalColor.GetBlue(), swooshAlpha);
  const CColor4i boostedColor = GetBallBoostedSwooshColor();
  const CColor4i boostedSwoosh(boostedColor.GetRed(), boostedColor.GetGreen(), boostedColor.GetBlue(), swooshAlpha);
  const float boosted = mBoostDrainTime > 0.f ? CMath::Clamp(0.f, (speed + -25.f) / 15.f, 1.f) : 0.f;
  const CColor4f normalSwoosh4f = normalSwoosh.AsColor4f();
  const CColor4f boostedSwoosh4f = boostedSwoosh.AsColor4f();
  const CColor4i swooshColor = CColor4i::FromColor4f(CColor4f::Lerp(normalSwoosh4f, boostedSwoosh4f, boosted));
  CGameRenderCommandState& state = *logic.RenderCommandState();
  mSlowBlueTailSwooshGen->SetModulationColor(swooshColor, true);
  NParticleUtilsMP1::render_particle(mgr, state, *mSlowBlueTailSwooshGen, 1.f);
  mSlowBlueTailSwooshGen2->SetModulationColor(swooshColor, true);
  NParticleUtilsMP1::render_particle(mgr, state, *mSlowBlueTailSwooshGen2, 1.f);
  mSlowBlueTailSwoosh2Gen->SetModulationColor(swooshColor, true);
  NParticleUtilsMP1::render_particle(mgr, state, *mSlowBlueTailSwoosh2Gen, 1.f);
  mSlowBlueTailSwoosh2Gen2->SetModulationColor(swooshColor, true);
  NParticleUtilsMP1::render_particle(mgr, state, *mSlowBlueTailSwoosh2Gen2, 1.f);

  if (logic.GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_SpiderBall) && mSpiderBallGlassModel.get() != nullptr) {
    CModelFlagsMPT glassFlags = CModelFlagsMPT::Normal();
    if (mDamageEffect > 0.f) {
      glassFlags = CModelFlagsMPT::ColorAdd(CColor4f(mDamageEffect, 0.f, 0.f, 1.f));
    }
    mSpiderBallGlassModel->Render(*logic.RenderCommandState(), mgr, ballToWorld, glassFlags, nullptr);
  }

  if (mWallSparkEffect.get() != nullptr) {
    NParticleUtilsMP1::render_particle_effect_module(mgr, state, *mWallSparkEffect);
  }
  if (x20e0_.get() != nullptr) {
    NParticleUtilsMP1::render_particle_effect_module(mgr, state, *x20e0_);
  }
  if (x20e8_.get() != nullptr) {
    NParticleUtilsMP1::render_particle_effect_module(mgr, state, *x20e8_);
  }
  if (x20f0_.get() != nullptr) {
    NParticleUtilsMP1::render_particle_effect_module(mgr, state, *x20f0_);
  }
  if (mWakeEffectModules[7].get() != nullptr) {
    NParticleUtilsMP1::render_particle_effect_module(mgr, state, *mWakeEffectModules[7]);
  }
  if (mWakeEffectIdx != -1 && mWakeEffectModules[mWakeEffectIdx].get() != nullptr) {
    NParticleUtilsMP1::render_particle_effect_module(mgr, state, *mWakeEffectModules[mWakeEffectIdx]);
  }
  if (GetBallInnerGlow().get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, state, *GetBallInnerGlow(), 1.f);
  }
  NParticleUtilsMP1::render_particle(mgr, state, *mSpiderBallMagnetEffectGen, 1.f);
  if (mBoostBallGlowGen.get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, state, *mBoostBallGlowGen, 1.f);
  }
  RenderEnergyDrainEffects(mgr);
  RenderMorphBallTransitionFlash(mgr);
  if (mPlayer.GetFrozenState()) {
    mFrozenBallModel->Render(*logic.RenderCommandState(), mgr,
                             CTransform4f(CMatrix3f::skIdentity, ballToWorld.GetTranslation()),
                             CModelFlagsMPT::Normal(), nullptr);
  }
  RenderMorphBallIceBreak(mgr);
}

void CMorphBallMP1::CollidedWithNew(CStateManager& mgr, const CCollisionInfoList& infos) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mCollisionInfos = infos;

  CCollisionMaterial materials = CCollisionMaterial::EmptyCollisionMaterial();
  bool floor = false;
  bool wall = false;
  for (int i = 0; i < infos.GetImpacts().size(); ++i) {
    const CCollisionMaterial material = infos.GetImpact(i).GetOtherContact(mPlayer.GetUniqueId()).GetMaterial();
    floor |= material.GetOrientation() == NCollisionMaterial::kCO_Floor;
    wall |= material.GetOrientation() == NCollisionMaterial::kCO_Wall;
    materials.UnionWith(material);
  }

  const CVector3f velocity = mPlayer.GetVelocityWR(mgr);
  CVector3f direction = velocity;
  const float speed = direction.NormalizeOrZeroWithMagnitude();
  int wakeMaterial = 0;
  if (speed > 7.f && !mPlayer.IsInFluid()) {
    bool hitWall = false;
    bool hitSpiderWall = false;
    for (int i = 0; i < infos.GetImpacts().size(); ++i) {
      const CCollisionImpact& impact = infos.GetImpact(i);
      const CCollisionContact& contact = impact.GetOtherContact(mPlayer.GetUniqueId());
      const bool isWall = NCollisionUtils::is_wall(contact.GetMaterial(), contact.GetNormal());
      if (!hitWall && isWall) {
        hitWall = true;
        // Stone and metal give sparks.
        if (mPlayer.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed && mWallSparkEffect.get() != nullptr &&
            (int(contact.GetMaterial().GetMaterialType()) == 27 || int(contact.GetMaterial().GetMaterialType()) == 12)) {
          mWallSparkEffect->Start(*mPlayer.GetOwnerGOC()->EntityGOC(), mgr, NScriptEffect::EStartBehavior(1),
                                  mPlayer.GetParticleData(), 2);
          mWallSparkEffect->SetupTransforms(
              CTransform4f::Translate(impact.GetContact(mPlayer.GetUniqueId()).GetCollisionPoint(infos)));
          mWallSparkFrameCountdown = 7;
        }
      }
      if (!hitSpiderWall && mSpiderBallState == kSBS_Active && isWall) {
        if (!mTouchingSpider) {
          hitSpiderWall = true;
        } else {
          static const float skSpiderWallAngle = CMath::FastCosR(0.5235988f);
          hitSpiderWall = CVector3f::Dot(-direction, contact.GetNormal()) >= skSpiderWallAngle;
        }
      }
      if (wakeMaterial == 0 && NCollisionUtils::is_floor(contact.GetMaterial(), contact.GetNormal())) {
        switch (int(contact.GetMaterial().GetMaterialType())) {
        case 3:
        case 9:
        case NCollisionMaterial::kMT_MudSlow:
        case NCollisionMaterial::kMT_Phazon:
        case 22:
        case 25:
          wakeMaterial = contact.GetMaterial().GetMaterialType();
          break;
        default:
          break;
        }
        if (wakeMaterial != 0) {
          int wake = mMaterialToWakeIndex[wakeMaterial];
          if (wake == 0) {
            const rstl::ncrc_ptr< CAreaGameLogicMP1 > area = logic.AreaGameLogic(logic.GetCurrentAreaId());
            const CScriptAreaAttributesMP1* const attributes = area->GetAreaAttributes();
            if (attributes != nullptr && attributes->GetPhazonType() == CScriptAreaAttributesMP1::kPDT_Orange) {
              wake = 1;
            }
          }
          if (wake != mWakeEffectIdx) {
            StopActiveSurfaceWake();
            mWakeEffectIdx = wake;
          }
          if (wake != -1) {
            mWakeEffectModules[wake]->Start(*mPlayer.GetOwnerGOC()->EntityGOC(), mgr, NScriptEffect::EStartBehavior(1),
                                            mPlayer.GetParticleData(), 2);
            mWakeEffectStopped[mWakeEffectIdx] = false;
            const CVector3f& point = impact.GetContact(mPlayer.GetUniqueId()).GetCollisionPoint(infos);
            mWakeEffectModules[mWakeEffectIdx]->SetupTransforms(CTransform4f::Translate(point));
          }
        }
      }
    }
    if (hitWall && !mWallHitSfx.IsPlaying() && !(mSpiderBallState == kSBS_Active && !hitSpiderWall)) {
      const CAudioHandle sound = NMP1AudioUtils::CSfxManager::AddEmitter(
          NMP1AudioSounds::SFXsam_r_mhitwall_00_oneshot, *mPlayer.GetOwnerGOC(), mPlayer.GetTransform(),
          CVector3f::skZeroVector, true, false, 0x7f, 0);
      mWallHitSfx = sound;
      mPlayer.DoSfxEffects(sound);
    }
  }
  if (wakeMaterial == 0) {
    StopActiveSurfaceWake();
  }
  if (mIsProjectile != 0) {
    mIsProjectile = 0;
  }

  const uint kHalfPipe = 1 << 2;
  if ((materials.GetBehaviors() & kHalfPipe) != 0) {
    mTouchHalfPipeCooldown = 4.f;
    mTouchHalfPipeRecentCooldown = 0.05f;
    for (int i = 0; i < infos.GetImpacts().size(); ++i) {
      const CCollisionContact& contact = infos.GetImpact(i).GetOtherContact(mPlayer.GetUniqueId());
      if ((contact.GetMaterial().GetBehaviors() & kHalfPipe) != 0) {
        const CVector3f normal = contact.GetNormal();
        if (CVector3f::Dot(normal, mHalfPipeNormal) < 0.99f) {
          mPrevHalfPipeNormal = mHalfPipeNormal;
          mHalfPipeNormal = normal;
          if (close_enough(mPrevHalfPipeNormal, CVector3f::skZeroVector, 1.1920929e-05f)) {
            mPrevHalfPipeNormal = mHalfPipeNormal;
          }
        }
      }
    }
  }

  if (mTireMode && floor && wall) {
    SwitchToMarble();
  }

  if (!mInHalfPipeMode && speed > 3.f && mInBoost) {
    const CVector3f velocityDirection = velocity.AsNormalized();
    for (int i = 0; i < infos.GetImpacts().size(); ++i) {
      const CCollisionContact& contact = infos.GetImpact(i).GetOtherContact(mPlayer.GetUniqueId());
      if ((contact.GetMaterial().GetBehaviors() & kHalfPipe) == 0 &&
          CVector3f::Dot(velocityDirection, contact.GetNormal()) < -0.4f) {
        LeaveBoosting();
        DampLinearAndAngularVelocities(mgr, 0.4f, 0.01f, mgr.PhysicsWorld()->GetScaledTimeStep());
        break;
      }
    }
  }

  // Against a low edge of the world: up it goes.
  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  for (int i = 0; i < infos.GetCount(); ++i) {
    const CCollisionInfo info = infos.GetInfo(i);
    const CCollisionContact& first = info.GetImpact(infos, 0).GetOtherContact(mPlayer.GetUniqueId());
    const CPhysicsObject* const object = world.GetPhysicsObjectById(first.GetPhysicsObjectId());
    if (object != nullptr && object->GetType() != NPhysicsTypes::kOT_Static) {
      continue;
    }
    const CVector3f ballVelocity = mPlayer.GetVelocityWR(mgr);
    const CVector3f controlForce = mControlForce;
    const float ballSpeed = ballVelocity.Magnitude();
    const float force = controlForce.Magnitude();
    if (!(ballSpeed > 8.f) || !(force > 1000.f)) {
      continue;
    }
    const CVector3f forceDirection = controlForce.AsNormalized();
    const CVector3f ballDirection = ballVelocity.AsNormalized();
    const int count = info.GetImpactCount();
    for (int j = 0; j < count; ++j) {
      if (IsClimbable(info.GetImpact(infos, j).GetOtherContact(mPlayer.GetUniqueId()), infos)) {
        const float forceDot = CVector3f::Dot(forceDirection, first.GetNormal());
        const float velocityDot = CVector3f::Dot(ballDirection, first.GetNormal());
        if (forceDot < -0.4f && velocityDot < -0.6f) {
          const float up = CMath::FastMin(
              CMath::FastMax(ballSpeed * 0.75f,
                             gpTweakBall->GetBallTranslationMaxSpeed(mPlayer.GetSurfaceRestraint()) * 0.15f),
              gpTweakBall->GetBallTranslationMaxSpeed(mPlayer.GetSurfaceRestraint()) * 0.25f);
          x24b4_ = ballVelocity;
          const CVector3f newVelocity = ballVelocity + CVector3f(0.f, up, 0.f);
          x24c0_ = newVelocity;
          mPlayer.SetVelocityWR(mgr, newVelocity);
          ++mFailsafeCounter;
          break;
        }
      }
    }
  }

  if (infos.GetImpacts().size() > 2) {
    const CVector3f& normal = infos.GetImpact(0).GetOtherContact(mPlayer.GetUniqueId()).GetNormal();
    if (normal.GetY() > 0.2f && __builtin_fabsf(CVector3f::Dot(normal, mPlayer.GetVelocityWR(mgr))) > 2.f) {
      float sum = 0.f;
      uint count = 0;
      for (int i = 1; i < infos.GetImpacts().size(); ++i) {
        for (int j = 1; j < infos.GetImpacts().size(); ++j) {
          if (i != j) {
            sum += CVector3f::Dot(infos.GetImpact(i).GetOtherContact(mPlayer.GetUniqueId()).GetNormal(),
                                  infos.GetImpact(j).GetOtherContact(mPlayer.GetUniqueId()).GetNormal());
            ++count;
          }
        }
      }
      if (sum / float(count) < 0.5f) {
        ++mFailsafeCounter;
      }
    }
  }

  // It goes on with the sound that it has while anything it touches makes that one.
  bool sameSound = false;
  for (int i = 0; i < infos.GetImpacts().size(); ++i) {
    const CCollisionMaterial material = infos.GetImpact(i).GetOtherContact(mPlayer.GetUniqueId()).GetMaterial();
    if (mRollSfxId == GetRollSoundEffectForMaterial(material)) {
      sameSound = true;
      break;
    }
  }
  if (!sameSound && infos.GetImpacts().size() != 0) {
    const CCollisionMaterial material = infos.GetImpact(0).GetOtherContact(mPlayer.GetUniqueId()).GetMaterial();
    SetSoundEffectsMaterial(material);
  }
  mPlayer.SetSelectFluidBallSound(false);
}

namespace {
inline CManagedEmitterEffectModule* NewEffectModule(const TToken< CGenDescription >& desc) {
  NScriptEffect::STransformEffectInfo info;
  info.mTransformType = 2;
  info.x4_0_ = false;
  return new (CMemoryPooled::AllocPooled(sizeof(CManagedEmitterEffectModule), true, IAllocator::ECategory(0xf), nullptr))
      CManagedEmitterEffectModule(desc, info, nullptr);
}

// Until the player is registered they are all the first one, not none.
inline CMorphBallMP1::CParticleVariableHandles NoVariableHandles() {
  CMorphBallMP1::CParticleVariableHandles handles;
  for (SParticleVarRealHandle& handle : handles.mHandles) {
    handle = SParticleVarRealHandle(0);
  }
  return handles;
}

inline CParticleSystemParms BuildParms(const CStateManager& mgr, const CPlayerMP1& player) {
  return NParticleUtilsMP1::build_params(mgr, *player.GetOwnerGOC()->EntityGOC()->GetArea(), &player,
                                         player.GetParticleData());
}

inline CElementGen* NewElementGen(const CStateManager& mgr, const CPlayerMP1& player, const TToken< CGenDescription >& desc,
                                  const rstl::ncrc_ptr< CSceneProxy >& sceneProxy) {
  return NParticleUtilsMP1::elementgen_build(TLockedToken< CGenDescription >(desc), sceneProxy, BuildParms(mgr, player));
}

inline CParticleSwoosh* NewSwoosh(const CStateManager& mgr, const CPlayerMP1& player,
                                  const TToken< CSwooshDescription >& desc,
                                  const rstl::ncrc_ptr< CSceneProxy >& sceneProxy) {
  return NParticleUtilsMP1::swoosh_build(TLockedToken< CSwooshDescription >(desc), sceneProxy, BuildParms(mgr, player));
}
} // namespace

CMorphBallMP1::CMorphBallMP1(CStateManager& mgr, CPlayerMP1& player, float radius,
                             const rstl::ncrc_ptr< CSceneProxy >& sceneProxy)
: mPlayer(player)
, mLoadedModelId(-1)
, mBallGlowColorIdx(0)
, mRadius(radius)
, mBoostControlForce(CVector3f::skZeroVector)
, mControlForce(CVector3f::skZeroVector)
, mTireMode(false)
, mTireLeanAngle(0.f)
, mBallTiltAngle(0.f)
, mCollisionSphere(rstl::make_ncrc_ptr< CCollidableSphere >(
      player.GetUniqueId(),
      NGamePhysicsUtilsMP1::TranslateMP1Material(
          CMaterialListMP1(kMT_Solid, kMT_CameraPassthrough, kMT_Player, kMT_GroundCollider)),
      CSphere(BallOffset(radius), radius), CCollidableSphere::ETransformationBehavior(0)))
, mBallModel(GetMorphBallModel(mgr, *player.GetOwnerGOC(), skNormalBalls[0], mRadius))
, mSpiderBallGlassModel(GetMorphBallModel(mgr, *player.GetOwnerGOC(), skGlassModels[0], mRadius))
, mFrozenBallModel(GetMorphBallModel(mgr, *player.GetOwnerGOC(), skBallIceModels[0], mRadius))
, mSpiderBallState(kSBS_Inactive)
, mPlayerToSpiderNormal(CVector3f::skZeroVector)
, mSpiderPullMovement(1.f)
, mSpiderTrackPoint(CVector3f::skZeroVector)
, mSpiderInterpBetweenPoints(CVector3f::skZeroVector)
, mSpiderBetweenPoints(CVector3f::skZeroVector)
, mLinVelDamp(0.f)
, mAngVelDamp(0.f)
, mSpiderNearby(false)
, mTouchingSpider(false)
, mSpiderBallSwinging(false)
, mSpiderSwingInAir(true)
, mIsSpiderSurface(false)
, mSpiderSurfaceTransform(CTransform4f::skIdentity)
, mSpiderSurfacePivotAngle(0.f)
, mSpiderSurfacePivotTargetAngle(0.f)
, mRefPullVel(0.f)
, mPlayerToSpiderTrackDist(0.f)
, mSwingControlDir(0.f)
, mSwingControlTime(0.f)
, mNormSpiderSurfaceForces(0.f, 0.f)
, mSpiderTrackForceMag(0.f)
, mSpiderViewControlMag(0.f)
, mDisableSpiderBallTime(0.f)
, mTimeSinceBombJump(100.f)
, mSpiderForcesReset(false)
, mSurfaceToWorld(CTransform4f::skIdentity)
, mTransitionRotation(CVector3f::skZeroVector)
, mIsProjectile(0)
, mSlowBlueTailSwoosh(gpResourceStore->GetObj(*gpResourceFactory->GetResourceIdByName("SlowBlueTailSwoosh")))
, mSlowBlueTailSwoosh2(gpResourceStore->GetObj(*gpResourceFactory->GetResourceIdByName("SlowBlueTailSwoosh2")))
, mWallSpark(NParticleUtilsMP1::build_gen_description_by_name("WallSpark"))
, x1ff0_(static_cast< CGenDescription* >(nullptr))
, x2000_(static_cast< CGenDescription* >(nullptr))
, x2010_(static_cast< CGenDescription* >(nullptr))
, mSpiderBallMagnetEffect(NParticleUtilsMP1::build_gen_description_by_name("SpiderBallMagnetEffect"))
, mBoostBallGlow(static_cast< CGenDescription* >(nullptr))
, mMorphBallTransitionFlash(NParticleUtilsMP1::build_gen_description_by_name("MorphBallTransitionFlash"))
, mMorphBallIceBreak(NParticleUtilsMP1::build_gen_description_by_name("Effect_MorphBallIceBreak"))
, mSlowBlueTailSwooshGen(NewSwoosh(mgr, player, mSlowBlueTailSwoosh, sceneProxy))
, mSlowBlueTailSwooshGen2(NewSwoosh(mgr, player, mSlowBlueTailSwoosh, sceneProxy))
, mSlowBlueTailSwoosh2Gen(NewSwoosh(mgr, player, mSlowBlueTailSwoosh2, sceneProxy))
, mSlowBlueTailSwoosh2Gen2(NewSwoosh(mgr, player, mSlowBlueTailSwoosh2, sceneProxy))
, mSpiderBallMagnetEffectGen(NewElementGen(mgr, player, mSpiderBallMagnetEffect, sceneProxy))
, mWakeEffectIdx(-1)
, mBallInnerGlowHandles(5, NoVariableHandles())
, x22a8_(0.f)
, mTransitionFlashColor(CParticleVariablesDescription::CreateInvalidHandleInternal())
, x22ae_(0)
, x22b0_(0)
, mAreaId(kInvalidAreaUniqueId)
, mRainSplashGen(NEW CRainSplashGenMP1(mBallModel->GetScale(), 40, 2, 0.15f, 0.5f))
, mTireFactor(0.f)
, mMaxTireFactor(0.5f)
, mTireInterpSpeed(1.f)
, mTireInterpolating(false)
, mBoostOverLightFactor(0.f)
, mBoostLightFactor(0.f)
, mSpiderLightFactor(0.f)
, mBallOrientAvg(CQuaternion::sNoRotation)
, mBallPosAvg(CVector3f::skZeroVector)
, mLiftSpeedAvg(0.f)
, mLiftControlForceAvg(CVector3f::skZeroVector)
, mFailsafeCounter(0)
, x24b4_(CVector3f::skZeroVector)
, x24c0_(CVector3f::skZeroVector)
, mInBoost(false)
, mBoostEnabled(true)
, mBoostChargeTime(0.f)
, mTimeNotInBoost(0.f)
, x24d8_(0.f)
, mBoostDrainTime(0.f)
, mInHalfPipeMode(false)
, mInHalfPipeModeInAir(false)
, mTouchedHalfPipeRecently(false)
, mBallCloseToCollision(false)
, mTouchHalfPipeCooldown(0.f)
, mDisableControlCooldown(0.f)
, mTouchHalfPipeRecentCooldown(0.f)
, mPrevHalfPipeNormal(CVector3f::skZeroVector)
, mHalfPipeNormal(CVector3f::skZeroVector)
, mBallAnimIdx(0)
, mRollSfx(CAudioHandle::NullHandle())
, x2518_(CAudioHandle::NullHandle())
, mSpiderSfx(CAudioHandle::NullHandle())
, mSpringJumpSfx(CAudioHandle::NullHandle())
, mRollSfxId(CObjectId::Invalid())
, mLandSfxId(CObjectId::Invalid())
, mWallSparkFrameCountdown(0)
, mBoostState(kBBS_BoostAvailable)
, mBombJumpState(kBJS_BombJumpAvailable)
, mDamageEffect(0.f)
, mDamageEffectDecaySpeed(0.f)
, mDamageTime(0.f)
, mTransitionFlashRequested(false)
, mPrevPosition(0.f, 0.f, 0.f)
, mMovedVelocity(0.f, 0.f, 0.f)
, mSlowRollFrames(0)
, mExitHalfPipeHack(false) {
  for (int i = 0; i < 5; ++i) {
    mLowPolyBallModels[i].reset(GetMorphBallModel(mgr, *player.GetOwnerGOC(), skNormalLowPolyBalls[0], mRadius));
  }
  for (int i = 0; i < 5; ++i) {
    if (gpResourceFactory->GetResourceIdByName(skTransitionShells[i].mCharacter) != nullptr) {
      mTransitionShells[i].reset(GetMorphBallModel(mgr, *player.GetOwnerGOC(), skTransitionShells[i], mRadius));
    }
  }

  if (mSpiderBallMagnetEffectGen.get() != nullptr) {
    mSpiderBallMagnetEffectGen->SetParticleEmission(false, CParticleGen::kR_Yes);
    mSpiderBallMagnetEffectGen->Update(1.f / 60.f, NParticle::TUpdateFlags(1));
  }
  sSpiderTouchDistance = gpTweakPlayer->GetPlayerBallHalfExtent() + 0.2f + 0.1f;

  mWallSparkEffect.reset(NewEffectModule(mWallSpark));
  if (const CObjectTag* const tag = gpResourceFactory->GetResourceIdByName("MorphBallUnderWaterBubbles")) {
    x1ff0_ = gpResourceStore->GetObj(*tag);
    x20e0_.reset(NewEffectModule(x1ff0_));
  }
  if (const CObjectTag* const tag = gpResourceFactory->GetResourceIdByName("MorphBallUnderLavaMovement")) {
    x2000_ = gpResourceStore->GetObj(*tag);
    x20e8_.reset(NewEffectModule(x2000_));
  }
  if (const CObjectTag* const tag = gpResourceFactory->GetResourceIdByName("MorphBallUnderLavaIdle")) {
    x2010_ = gpResourceStore->GetObj(*tag);
    x20f0_.reset(NewEffectModule(x2010_));
  }
  if (const CObjectTag* const tag = gpResourceFactory->GetResourceIdByName("SpiderBallMagnetGlowEffect")) {
    mBoostBallGlow = gpResourceStore->GetObj(*tag);
    mBoostBallGlowGen.reset(NewElementGen(mgr, player, mBoostBallGlow, sceneProxy));
  }

  mBallInnerGlow.push_back(NParticleUtilsMP1::build_gen_description_by_name("BallInnerGlow_Power"));
  mBallInnerGlow.push_back(NParticleUtilsMP1::build_gen_description_by_name("BallInnerGlow_Varia"));
  mBallInnerGlow.push_back(NParticleUtilsMP1::build_gen_description_by_name("BallInnerGlow_VariaWithSpiderBall"));
  mBallInnerGlow.push_back(NParticleUtilsMP1::build_gen_description_by_name("BallInnerGlow_Gravity"));
  mBallInnerGlow.push_back(NParticleUtilsMP1::build_gen_description_by_name("BallInnerGlow_Phazon"));
  mBallInnerGlowGens.resize(5);
  for (int i = 0; i < 5; ++i) {
    mBallInnerGlowGens[i].reset(NewElementGen(mgr, player, mBallInnerGlow[i], sceneProxy));
  }
  InitBallParticleWakes();
}
