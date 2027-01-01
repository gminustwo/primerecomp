#include "MetroidPrime/Player/CGrappleArmMP1.hpp"

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharRender.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/ISkinnedModelSurfaceDataMPT.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CEnvFxManagerMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CRainSplashGenMP1.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NPlayerUtils.hpp"
#include "MetroidPrime/NSharedPlayerControls.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SGunRenderParams.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakGunResMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "MetroidPrime/Weapons/GunController/CGunControllerMP1.hpp"
#include "MetroidPrime/Weapons/NGunUtilsMP1.hpp"
#include "rstl/string.hpp"

static const char* const kGearLocator = "grapLocator_SDK";
static const char* const kNoz1Locator = "gNozLoc1_SDK";
static const char* const kNoz2Locator = "gNozLoc1_SDK"; // the same one in the game
static const char* const kBeamNozzle = "LGBeam";

static const char* const kSuitCharacters[8] = {"LeftArm", "Gravity", "Varia",   "Phazon",
                                               "Fusion",  "FusionG", "FusionV", "FusionP"};
const CPlayerStateMP1::EPlayerSuit CGrappleArmMP1::skRenderSuitId[8] = {
    CPlayerStateMP1::EPlayerSuit(0), CPlayerStateMP1::EPlayerSuit(1), CPlayerStateMP1::EPlayerSuit(2),
    CPlayerStateMP1::EPlayerSuit(3), CPlayerStateMP1::EPlayerSuit(4), CPlayerStateMP1::EPlayerSuit(5),
    CPlayerStateMP1::EPlayerSuit(6), CPlayerStateMP1::EPlayerSuit(7)};

static const CDataEnumValue kGrappleFireRumble(0x5595ab7e);
static const CDataEnumValue kGrappleSwingRumble(0x85bdf5a5);
static const uint kGrapplePASState = 0x54b6591d; // the hash of the state's name
static const short kSfxPan = 0x36;

float CGrappleArmMP1::kPhaseDelta = 0.875f;
float CGrappleArmMP1::kAmplitudeHorizontal = 0.098f;
float CGrappleArmMP1::kAmplitudeVertical = 0.024f;
float CGrappleArmMP1::kMetresPerSecond = 5.f;
float CGrappleArmMP1::gkGrappleMinAmplitudeHorizontal = 0.f;
float CGrappleArmMP1::gkGrappleMinAmplitudeVertical = 0.f;

static inline CModelDataMP1 BuildStaticModel(IMP1EntityBaseGOC& owner, const char* name, const CVector3f& scale) {
  return CModelDataMP1(owner, CStaticResMPT(NGunUtilsMP1::get_asset_id_from_name(name), CScale3f(scale)),
                       CModelLightingDataMP1::Default());
}

static inline CElementGen* BuildGen(const CStateManager& mgr, const TLockedToken< CGenDescription >& desc,
                                    IMP1EntityBaseGOC& owner,
                                    const rstl::intrusive_ptr< CParticleExternalData >& data) {
  CGameArea& area = *owner.EntityGOC()->GetArea();
  return NParticleUtilsMP1::elementgen_build(desc, area.GetSceneProxy(),
                                             NParticleUtilsMP1::build_params(mgr, area, &owner, data));
}

static inline CParticleSwoosh* BuildSwoosh(const CStateManager& mgr, const TLockedToken< CSwooshDescription >& desc,
                                           IMP1EntityBaseGOC& owner,
                                           const rstl::intrusive_ptr< CParticleExternalData >& data) {
  CGameArea& area = *owner.EntityGOC()->GetArea();
  return NParticleUtilsMP1::swoosh_build(desc, area.GetSceneProxy(),
                                         NParticleUtilsMP1::build_params(mgr, area, &owner, data));
}

static inline CElementGen& ElementGen(const rstl::single_ptr< CParticleGen >& gen) {
  return static_cast< CElementGen& >(*gen);
}

CGrappleArmMP1::CGrappleArmMP1(CStateManager& mgr, IMP1EntityBaseGOC& owner, const CVector3f& scale,
                               rstl::intrusive_ptr< CParticleExternalData >& data)
: mSceneProxy(owner.EntityGOC()->GetArea()->GetSceneProxy())
, mAreaId(kInvalidAreaUniqueId)
, mAreaAssetId(owner.EntityGOC()->GetAreaAssetId())
, mOwnerId(owner.GetEntityUniqueId())
, mGrappleArmModel(CModelDataMP1(mgr, owner,
                                 CAnimResMPT(gpTweakGunRes->mGrappleArm, CScale3f(scale), rstl::string_l("LeftArm"),
                                             rstl::string_l("downAtSide"), false),
                                 CAnimDataMP1::kTM_Unknown1, CModelLightingDataMP1::Default()))
, mXRayModel(CObjectId::Invalid())
, mThermalModel(CObjectId::Invalid())
, mGrappleGearModel(BuildStaticModel(owner, "GrappleGear", scale))
, mGrapNoz1Model(BuildStaticModel(owner, "GrapNoz1", scale))
, mGrapNoz2Model(BuildStaticModel(owner, "GrapNoz2", scale))
, mGrappleGearXRayModel(BuildStaticModel(owner, "GrappleGear_XRAY", scale))
, mGrapNoz1XRayModel(BuildStaticModel(owner, "GrapNoz1_XRAY", scale))
, mGrapNoz2XRayModel(BuildStaticModel(owner, "GrapNoz2_XRAY", scale))
, mGrappleGearThermalModel(BuildStaticModel(owner, "GrappleGear_Thermal", scale))
, mGrapNoz1ThermalModel(BuildStaticModel(owner, "GrapNoz1_Thermal", scale))
, mGrapNoz2ThermalModel(BuildStaticModel(owner, "GrapNoz2_Thermal", scale))
, mXf(CTransform4f::skIdentity)
, mGrapLocatorXf(CTransform4f::skIdentity)
, mGrapNozLoc1Xf(CTransform4f::skIdentity)
, mGrapNozLoc2Xf(CTransform4f::skIdentity)
, mAuxXf(CTransform4f::skIdentity)
, x920_(CTransform4f::skIdentity)
, mGrapplePointPos(CVector3f::skZeroVector)
, mScale(scale)
, mAnimState(kAS_Done)
, mBeamT(0.f)
, mBeamDist(0.f)
, mAnglePhase(0.f)
, mXAmplitude(0.f)
, mZAmplitude(0.f)
, mAnimSfx(CObjectId::Invalid(), CAudioHandle::NullHandle())
, mGrappleSegmentDesc(NParticleUtilsMP1::build_unlocked_gen_description(gpTweakGunRes->mGrappleSegment, mAreaAssetId))
, mGrappleClawDesc(NParticleUtilsMP1::build_unlocked_gen_description(gpTweakGunRes->mGrappleClaw, mAreaAssetId))
, mGrappleHitDesc(NParticleUtilsMP1::build_unlocked_gen_description(gpTweakGunRes->mGrappleHit, mAreaAssetId))
, mGrappleMuzzleDesc(NParticleUtilsMP1::build_unlocked_gen_description(gpTweakGunRes->mGrappleMuzzle, mAreaAssetId))
, mGrappleSwooshDesc(NParticleUtilsMP1::build_swoosh_description(gpTweakGunRes->mGrappleSwoosh, mAreaAssetId))
, mGrappleSegmentGen(BuildGen(mgr, mGrappleSegmentDesc, owner, data))
, mGrappleClawGen(BuildGen(mgr, mGrappleClawDesc, owner, data))
, mGrappleHitGen(BuildGen(mgr, mGrappleHitDesc, owner, data))
, mGrappleMuzzleGen(BuildGen(mgr, mGrappleMuzzleDesc, owner, data))
, mGrappleSwooshGen(BuildSwoosh(mgr, mGrappleSwooshDesc, owner, data))
, mRainSplashGenerator(new ("NA", nullptr) CRainSplashGenMP1(scale, 20, 2, 0.f, 0.125f))
, mLoadedSuit(CPlayerStateMP1::EPlayerSuit(-1))
, mPitchBend(0x2000)
, mActive(false)
, mBeamActive(false)
, mGrappleHit(false)
, mArmMoving(false)
, mIsGrappling(false)
, mSuitLoading(false) {
  SetSkins();
  mGrappleArmModel->SetSortThermal(true);
  mGrappleGearThermalModel.SetSortThermal(true);
  mGrapNoz1ThermalModel.SetSortThermal(true);
  mGrapNoz2ThermalModel.SetSortThermal(true);

  kPhaseDelta = gpTweakPlayer->GetGrappleBeamAnglePhaseDelta();
  kMetresPerSecond = gpTweakPlayer->GetGrappleBeamSpeed();
  mGrappleMuzzleGen->SetParticleEmission(false, CParticleGen::kR_Yes);
  mGrappleSegmentGen->SetParticleEmission(false, CParticleGen::kR_Yes);
  mGrappleSwooshGen->HACK_PreGenerate(mGrappleSwooshGen->GetNodeCount() - 1);
}

CGrappleArmMP1::~CGrappleArmMP1() {}

inline void CGrappleArmMP1::SetSkins() {
  CAnimDataMP1* const animData = mGrappleArmModel->AnimationData();
  const rstl::optional_object< CObjectId > xRayModel =
      animData->GetSubCharacterModelIdByName(CStringHashedCase(rstl::string_l("Skeleton")), true);
  if (xRayModel.valid()) {
    mXRayModel = *xRayModel;
    animData->EnableSkinnedModel(mXRayModel);
    animData->SetXRayModel(mXRayModel);
  }
  const rstl::optional_object< CObjectId > thermalModel =
      animData->GetSubCharacterModelIdByName(CStringHashedCase(rstl::string_l("Thermal")), true);
  if (thermalModel.valid()) {
    mThermalModel = *thermalModel;
    animData->EnableSkinnedModel(mThermalModel);
    animData->SetInfraModel(mThermalModel);
  }
}

void CGrappleArmMP1::BuildSuitDependencyList() {}

void CGrappleArmMP1::LoadAnimations() {}

void CGrappleArmMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& planes) {
  if (!mActive || mSuitLoading) {
    return;
  }
  mGrappleArmModel->AnimationData()->PreRender(mgr);
  const bool raining = GameLogicMP1(mgr).GetEnvFxManager()->IsEffectActive(NGameAreaMP1::EEnvFxType(2));
  mGrappleArmModel->RequestSkinnedModelSurfaceData(CModelDataMP1::GetRenderingModel(mgr),
                                                   NModelSurfaceDataMPT::EGenerationState(raining));
  mGrappleArmModel->OverrideLightProbeWorldPositionEvaluation(NPlayerUtils::GetPlayerPosition(mgr),
                                                              NModelDataMP1::kWM_Normal);
  if (mRainSplashGenerator.get() != nullptr && mSurfaceData.get() != nullptr && mRainSplashGenerator->IsRaining() &&
      mSurfaceData->IsReady()) {
    if (const CChar* const chr = mGrappleArmModel->GetAnimationData()->GetChar()) {
      const CAnimRenderDataRef& renderData = chr->GetRender()->GetRenderData();
      if (renderData.Get() != nullptr) {
        mRainSplashGenerator->GeneratePoints(mSurfaceData, x920_ * CTransform4f::Scale(mGrappleArmModel->GetScale()),
                                             renderData);
      }
    }
  }
}

void CGrappleArmMP1::DrawArmModelWithRain(const CStateManager& mgr, const CModelFlagsMPT& flags) const {
  CGameRenderCommandState& state = *GameLogicMP1(mgr).RenderCommandState();
  const float(&r)[3][3] = mRainParams.mRotation;
  SGunRenderParams params;
  params.mHologram = false;
  params.mRain = SGunRainParams{CVector3f(r[0][0], r[0][1], r[0][2]), CVector3f(r[1][0], r[1][1], r[1][2]),
                                CVector3f(r[2][0], r[2][1], r[2][2]), mRainParams.mIntensity * mRainParams.x4_,
                                float(mRainParams.x8_)};
  mGrappleArmModel->RenderGun(state, CModelDataMP1::GetRenderingModel(mgr), x920_, params, flags);
}

void CGrappleArmMP1::Render(const CStateManager& mgr, const CModelFlagsMPT& flags, bool b) const {
  if (!mActive || mSuitLoading) {
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CGameRenderCommandState& state = *logic.RenderCommandState();
  const CModelFlagsMPT drawFlags = logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_XRay
                                       ? CModelFlagsMPT::AlphaBlended(1.f).WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_WriteZBufferFirst))
                                       : flags;
  if (mRainParams.mIntensity > 1.1920929e-7f && (logic.GetPlayerState()->GetCurrentVisor() & ~2) == 0) {
    DrawArmModelWithRain(mgr, drawFlags);
  } else {
    mGrappleArmModel->Render(state, mgr, x920_, drawFlags, nullptr);
  }
  if (b && (logic.GetPlayerState()->GetActiveVisor(mgr) & ~2) == 0) {
    const CModelFlagsMPT silhouetteFlags = CModelFlagsMPT::Normal().WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_DepthRangeMiddle));
    CGameRenderCommandState& silhouetteState = *logic.RenderCommandState();
    mGrappleArmModel->RenderSilhouette(silhouetteState, CModelDataMP1::GetRenderingModel(mgr),
                                       CTransform4f::skIdentity, NRenderSilhouette::ESilhouetteType(0),
                                       silhouetteFlags);
  }
  if (mRainSplashGenerator.get() != nullptr && mRainSplashGenerator->IsRaining()) {
    mRainSplashGenerator->Render(mgr, x920_);
  }
  if (logic.GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_GrappleBeam)) {
    switch (logic.GetPlayerState()->GetCurrentVisor()) {
    case CPlayerStateMP1::kPV_XRay:
      mGrappleGearXRayModel.Render(state, mgr, x920_ * mGrapLocatorXf, drawFlags, nullptr);
      mGrapNoz1XRayModel.Render(state, mgr, x920_ * mGrapNozLoc1Xf, drawFlags, nullptr);
      mGrapNoz2XRayModel.Render(state, mgr, x920_ * mGrapNozLoc2Xf, drawFlags, nullptr);
      break;
    case CPlayerStateMP1::kPV_Thermal:
      mGrappleGearThermalModel.Render(state, mgr, x920_ * mGrapLocatorXf, drawFlags, nullptr);
      mGrapNoz1ThermalModel.Render(state, mgr, x920_ * mGrapNozLoc1Xf, drawFlags, nullptr);
      mGrapNoz2ThermalModel.Render(state, mgr, x920_ * mGrapNozLoc2Xf, drawFlags, nullptr);
      break;
    default:
      mGrappleGearModel.Render(state, mgr, x920_ * mGrapLocatorXf, drawFlags, nullptr);
      mGrapNoz1Model.Render(state, mgr, x920_ * mGrapNozLoc1Xf, drawFlags, nullptr);
      mGrapNoz2Model.Render(state, mgr, x920_ * mGrapNozLoc2Xf, drawFlags, nullptr);
      break;
    }
  }
}

void CGrappleArmMP1::RenderGrappleBeam(const CStateManager& mgr) const {
  if (!mActive || mSuitLoading) {
    return;
  }
  CGameRenderCommandState& state = *GameLogicMP1(mgr).RenderCommandState();
  if (mBeamActive) {
    if (mGrappleHit) {
      NParticleUtilsMP1::render_particle(mgr, state, *mGrappleHitGen, 1.f);
    }
    NParticleUtilsMP1::render_particle(mgr, state, *mGrappleClawGen, 1.f);
    NParticleUtilsMP1::render_particle(mgr, state, *mGrappleSwooshGen, 1.f);
    NParticleUtilsMP1::render_particle(mgr, state, *mGrappleSegmentGen, 1.f);
    NParticleUtilsMP1::render_particle(mgr, state, *mGrappleMuzzleGen, 1.f);
  }
}

void CGrappleArmMP1::UpdateSwingAction(float swingT, float dt, CStateManager& mgr) {
  if (mSuitLoading) {
    return;
  }
  const CTransform4f beamLoc = mGrappleArmModel->GetScaledLocatorTransform(rstl::string_l(kBeamNozzle));
  const bool connected = UpdateGrappleBeam(dt, beamLoc, mgr);
  if (((swingT > 0.175f && swingT < 0.3f) || (swingT > 0.7f && swingT < 0.9f)) && !mSwooshSfx.IsPlaying()) {
    mSwooshSfx = NGunUtilsMP1::PlaySfx(NMP1AudioSounds::SFXsam_b_swing_00_oneshot, mAreaAssetId, mOwnerId, false, false,
                                       kSfxPan);
    mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, kGrappleSwingRumble, 1.f);
  }
  if (!mGrappleArmModel->AnimationData()->IsAnimTimeRemaining(mAnimState == kAS_OutOfGrapple ? dt + 0.75f : dt)) {
    switch (mAnimState) {
    case kAS_IntoGrapple:
    case kAS_Seven:
      SetAnimState(kAS_IntoGrappleIdle);
      break;
    case kAS_FireGrapple:
      if (connected) {
        SetAnimState(kAS_ConnectGrapple);
        mGrappleHit = true;
        mGrappleHitGen->SetParticleEmission(true, CParticleGen::kR_Yes);
        GrappleBeamConnected();
        mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Stopped, kGrappleSwingRumble, 1.f);
      }
      break;
    case kAS_ConnectGrapple:
      if (mXAmplitude == 0.f) {
        SetAnimState(kAS_Connected);
      }
      break;
    case kAS_OutOfGrapple:
      mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Stopped, kGrappleSwingRumble, 1.f);
      SetAnimState(kAS_Done);
      SetActive(false);
      break;
    default:
      break;
    }
  }
  if (mBeamActive) {
    const CTransform4f xf =
        CTransform4f::Translate(GameLogicMP1(mgr).GetCameraManager()->GetGlobalCameraTranslation(mgr)) * mXf;
    NParticleUtilsMP1::elementgen_set_translation(ElementGen(mGrappleMuzzleGen), xf * beamLoc.GetTranslation());
    mGrappleMuzzleGen->Update(dt, NParticle::TUpdateFlags(1));
    if (mGrappleHit) {
      mGrappleHit = !mGrappleHitGen->IsSystemDeletable();
      NParticleUtilsMP1::elementgen_set_translation(ElementGen(mGrappleHitGen), mGrapplePointPos);
      mGrappleHitGen->Update(dt, NParticle::TUpdateFlags(1));
    }
  }
}

bool CGrappleArmMP1::UpdateGrappleBeam(float dt, const CTransform4f& beamLoc, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  bool connected = false;
  const CActorMP1* const target =
      TCastToConstPtr< CActorMP1 >(logic.GetObjectById(logic.GetPlayer()->GetOrbitTargetId()));
  mGrapplePointPos = target != nullptr ? target->GetTransform().GetTranslation() : mXf.GetTranslation();
  const CVector3f beamGunPos = (mXf * beamLoc).GetTranslation();
  const CVector3f beamAirPos = beamGunPos * (1.f - mBeamT) + mGrapplePointPos * mBeamT;
  switch (mAnimState) {
  case kAS_FireGrapple:
  case kAS_Three: {
    const float distance = (mGrapplePointPos - beamGunPos).Magnitude();
    mBeamT = distance > 0.f ? mBeamDist / distance : 1.f;
    const float speed = logic.GetPlayer()->GetPlayerMovementState() != NPlayer::EPlayerMovementState(0) ? 2.f : 1.f;
    mBeamDist += kMetresPerSecond * dt * speed;
    if (!(mBeamT < 1.f)) {
      mBeamT = 1.f;
      connected = true;
    }
    break;
  }
  case kAS_ConnectGrapple:
    mXAmplitude -= dt * 4.f;
    mZAmplitude -= dt * 4.f;
    if (mXAmplitude < 0.f) {
      mXAmplitude = 0.f;
    }
    if (mZAmplitude < 0.f) {
      mZAmplitude = 0.f;
    }
    break;
  default:
    break;
  }
  if (mBeamActive) {
    mAnglePhase += kPhaseDelta;
    UpdateGrappleBeamFX(beamGunPos, beamAirPos, mgr);
    mGrappleClawGen->Update(dt, NParticle::TUpdateFlags(1));
    mGrappleSegmentGen->Update(dt, NParticle::TUpdateFlags(1));
    mGrappleSwooshGen->HACK_FullUpdateForPreGenerated(dt);
  }
  return connected;
}

void CGrappleArmMP1::SetAnimState(EArmState state) {
  if (mAnimState == state) {
    return;
  }
  CAnimDataMP1& animData = *mGrappleArmModel->AnimationData();
  const auto play = [&animData](int anim, CAnimPlaybackParmsMP1::ELoop loop) {
    const CPASAnimParmData parms(kGrapplePASState, CPASAnimParm::FromEnum(anim));
    animData.SetAnimation(CAnimPlaybackParmsMP1(animData.FindFirstPASAnimation(parms, 100.f).second, loop, false));
  };
  mIsGrappling = true;
  switch (state) {
  case kAS_IntoGrapple:
    ResetAuxParams(true);
    play(0, CAnimPlaybackParmsMP1::kL_No);
    mBeamActive = false;
    mActive = true;
    break;
  case kAS_IntoGrappleIdle:
    play(1, CAnimPlaybackParmsMP1::kL_Yes);
    break;
  case kAS_FireGrapple:
    play(2, CAnimPlaybackParmsMP1::kL_No);
    break;
  case kAS_ConnectGrapple:
  case kAS_Connected:
    play(3, CAnimPlaybackParmsMP1::kL_No);
    break;
  case kAS_OutOfGrapple:
    play(4, CAnimPlaybackParmsMP1::kL_No);
    StopGrappleActivity();
    break;
  case kAS_Done:
    mIsGrappling = false;
    break;
  default:
    break;
  }
  mAnimState = state;
}

void CGrappleArmMP1::GrappleBeamConnected() {
  if (!mGrappleLoopSfx.IsValid()) {
    mGrappleLoopSfx = NGunUtilsMP1::PlaySfx(NMP1AudioSounds::SFXsam_b_grap_lp_00_looped, mAreaAssetId, mOwnerId, false,
                                            true, kSfxPan);
  }
}

void CGrappleArmMP1::SetActive(bool active) {
  if (!active) {
    NMaterialRainMPT::clear_rain_intensity(mRainParams);
  }
  mActive = active;
}

void CGrappleArmMP1::UpdateArmMovement(float dt, CStateManager& mgr, CEntityMP1& entity) {
  if (int(mGunController->Update(dt, mgr, entity)) == 1) {
    ResetAuxParams(false);
  }
}

void CGrappleArmMP1::ResetAuxParams(bool resetGunController) {
  NMaterialRainMPT::clear_rain_intensity(mRainParams);
  mActive = false;
  mArmMoving = false;
  mAnimState = kAS_Done;
  mAuxXf = CTransform4f::skIdentity;
  if (resetGunController) {
    mGunController->Reset();
  }
}

void CGrappleArmMP1::SetCurrentAreaId(CStateManager& mgr, TAreaId area) {
  mAreaId = area;
  if (mGrappleArmModel.valid()) {
    mGrappleArmModel->SetCurrentAreaId(mgr, area);
  }
  mGrappleGearModel.SetCurrentAreaId(mgr, area);
  mGrapNoz1Model.SetCurrentAreaId(mgr, area);
  mGrapNoz2Model.SetCurrentAreaId(mgr, area);
  mGrappleGearXRayModel.SetCurrentAreaId(mgr, area);
  mGrapNoz1XRayModel.SetCurrentAreaId(mgr, area);
  mGrapNoz2XRayModel.SetCurrentAreaId(mgr, area);
  mGrappleGearThermalModel.SetCurrentAreaId(mgr, area);
  mGrapNoz1ThermalModel.SetCurrentAreaId(mgr, area);
  mGrapNoz2ThermalModel.SetCurrentAreaId(mgr, area);
}

void CGrappleArmMP1::UpdateState(IMP1EntityBaseGOC& owner, float swingT, float dt, CStateManager& mgr) {
  if (!mActive || mSuitLoading) {
    if (mSuitLoading) {
      LoadSuitPoll(owner, mgr);
    }
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerStateMP1& state = *logic.GetPlayerState();
  float speed = 1.f;
  if (!mArmMoving && logic.GetPlayer()->GetPlayerMovementState() != NPlayer::EPlayerMovementState(0) &&
      mAnimState != kAS_OutOfGrapple) {
    speed = 4.f;
  }
  mGrappleArmModel->AdvanceAnimation(speed * dt, mgr, *owner.EntityGOC()->GetArea());
  if (mGrappleArmModel->AnimationData() != nullptr) {
    if (CChar* const chr = mGrappleArmModel->AnimationData()->GetChar()) {
      chr->AdvanceEffects(speed * dt, NParticle::DefaultUpdateFlags());
    }
  }
  if (state.HasPowerUp(CPlayerStateMP1::kIT_GrappleBeam)) {
    mGrapLocatorXf = mGrappleArmModel->GetScaledLocatorTransform(rstl::string_l(kGearLocator));
    mGrapNozLoc1Xf = mGrappleArmModel->GetScaledLocatorTransform(rstl::string_l(kNoz1Locator));
    mGrapNozLoc2Xf = mGrappleArmModel->GetScaledLocatorTransform(rstl::string_l(kNoz2Locator));
  }
  if (mArmMoving) {
    UpdateArmMovement(dt, mgr, *owner.EntityMP1());
  } else {
    UpdateSwingAction(swingT, dt, mgr);
  }
}

void CGrappleArmMP1::LoadSuitPoll(IMP1EntityBaseGOC& owner, CStateManager& mgr) {
  const rstl::string character = rstl::string_l(kSuitCharacters[mLoadedSuit]);
  mGrappleArmModel.assign(CModelDataMP1(mgr, owner,
                                   CAnimResMPT(gpTweakGunRes->mGrappleArm, CScale3f(mScale), character,
                                               rstl::string_l("downAtSide"), false),
                                   CAnimDataMP1::kTM_Unknown1, CModelLightingDataMP1::Default()));
  SetSkins();
  mGrappleArmModel->SetSortThermal(true);
  mGunController.reset(new ("NA", nullptr) CGunControllerMP1(*mGrappleArmModel));
  mSuitLoading = false;
  mUserEventConnection = mGrappleArmModel->AnimationData()->ConnectUserEventCallback(
      CAnimDataMP1::TUserEventCallback(this, &CGrappleArmMP1::DoUserAnimEvent), mgr);
  SetCurrentAreaId(mgr, mAreaId);
}

void CGrappleArmMP1::UpdateRenderData(float dt, CStateManager& mgr) {
  if (!mActive || mSuitLoading) {
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  x920_ = CTransform4f::Translate(logic.GetCameraManager()->GetGlobalCameraTranslation(mgr)) * mXf * mAuxXf;
  const bool raining =
      logic.GetEnvFxManager()->IsEffectActiveAtPosition(NGameAreaMP1::EEnvFxType(2), x920_.GetTranslation());
  NMaterialRainMPT::update_rain_params(raining, false, dt, x920_, mRainParams);
  if (mRainSplashGenerator.get() != nullptr) {
    if (mGrappleArmModel->HasSkinnedModelSurfaceData(CModelDataMP1::GetRenderingModel(mgr))) {
      mSurfaceData = mGrappleArmModel->SkinnedModelSurfaceData(CModelDataMP1::GetRenderingModel(mgr));
    }
    mRainSplashGenerator->Update(dt, mgr);
  }
}

void CGrappleArmMP1::UpdateGrappleBeamFX(const CVector3f& beamGunPos, const CVector3f& beamAirPos,
                                         CStateManager& mgr) {
  NParticleUtilsMP1::elementgen_set_translation(ElementGen(mGrappleClawGen), beamAirPos);
  CParticleSwoosh& swoosh = *mGrappleSwooshGen;
  mGrappleSegmentGen->SetParticleEmission(true, CParticleGen::kR_Yes);
  CVector3f segmentDelta = beamAirPos - beamGunPos;
  const int segmentCount = int(segmentDelta.Magnitude() * 2.f + 1.f);
  const CVector3f beam = segmentDelta;
  segmentDelta *= 1.f / float(segmentCount);
  const CVector3f swooshDelta = beam * (1.f / float(swoosh.GetNodeCount()));
  CVector3f segmentPos = beamGunPos;
  const CTransform4f rotation = mXf.GetRotation();
  for (int i = 0; i < segmentCount; ++i) {
    const float x = -CMath::FastCosR(mAnglePhase + float(i)) * mXAmplitude;
    const float y = CMath::FastSinR(float(i)) * mZAmplitude;
    const CVector3f offset = i > 0 ? rotation * CVector3f(x, y, 0.f) : CVector3f(0.f, 0.f, 0.f);
    NParticleUtilsMP1::elementgen_set_translation(ElementGen(mGrappleSegmentGen), segmentPos + offset);
    NParticleUtilsMP1::elementgen_force_particle_creation_after_external_transform_data_was_set(
        ElementGen(mGrappleSegmentGen), 1);
    segmentPos += segmentDelta;
  }
  mGrappleSegmentGen->SetParticleEmission(false, CParticleGen::kR_Yes);

  CVector3f swooshPos = beamGunPos;
  const float xAmplitude = CMath::FastMax(gkGrappleMinAmplitudeHorizontal, mXAmplitude);
  const float yAmplitude = CMath::FastMax(gkGrappleMinAmplitudeVertical, mZAmplitude);
  // Each node takes the orientation of the one before it.
  CQuaternion previous = swoosh.GetNode(swoosh.GetNodeCount() - 1).mOrientation;
  for (int i = 0; i < swoosh.GetNodeCount(); ++i) {
    const float x = xAmplitude * -CMath::FastCosR(mAnglePhase + float(i));
    const float y = yAmplitude * CMath::FastSinR(float(i));
    const CVector3f offset = i > 0 ? rotation * CVector3f(x, y, 0.f) : CVector3f(0.f, 0.f, 0.f);
    SSwooshData& node = swoosh.GetNode(i);
    node.mTranslation = swooshPos + offset;
    swooshPos += swooshDelta;
    const CQuaternion orientation = node.mOrientation;
    node.mOrientation = previous;
    previous = orientation;
  }
}

void CGrappleArmMP1::Activate(bool active) { SetAnimState(active ? kAS_IntoGrapple : kAS_OutOfGrapple); }

static inline void StopParticles(CParticleGen& gen) {
  gen.SetParticleEmission(false, CParticleGen::kR_Yes);
  gen.EnableSystemLights(false);
}

void CGrappleArmMP1::StopGrappleActivity() {
  CParticleGen& segment = *mGrappleSegmentGen;
  CParticleGen& hit = *mGrappleHitGen;
  CParticleGen& muzzle = *mGrappleMuzzleGen;
  CParticleGen& claw = *mGrappleClawGen;
  CParticleGen& swoosh = *mGrappleSwooshGen;
  StopParticles(segment);
  StopParticles(hit);
  StopParticles(muzzle);
  StopParticles(claw);
  StopParticles(swoosh);
  mBeamActive = false;
  if (mGrappleLoopSfx.IsValid()) {
    mGrappleLoopSfx.Stop();
    mGrappleLoopSfx.SetNull();
  }
}

void CGrappleArmMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type, float dt) {
  if (type != EUserEventType(0) || mArmMoving || mAnimState != kAS_FireGrapple) {
    return;
  }
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const rstl::intrusive_ptr< CParticleExternalData >& data = player.GetParticleData();
  mBeamActive = true;
  mGrappleSegmentGen.reset(NParticleUtilsMP1::elementgen_build(
      mGrappleSegmentDesc, mSceneProxy,
      NParticleUtilsMP1::build_params(mgr, *player.GetOwnerGOC()->EntityGOC()->GetArea(), player.GetOwnerGOC()->EntityGOC(), data)));
  mGrappleHitGen.reset(NParticleUtilsMP1::elementgen_build(
      mGrappleHitDesc, mSceneProxy,
      NParticleUtilsMP1::build_params(mgr, *player.GetOwnerGOC()->EntityGOC()->GetArea(), "GrappleArm_Splash", data)));
  mGrappleMuzzleGen.reset(NParticleUtilsMP1::elementgen_build(
      mGrappleMuzzleDesc, mSceneProxy,
      NParticleUtilsMP1::build_params(mgr, *player.GetOwnerGOC()->EntityGOC()->GetArea(), "GrappleArm_Muffle", data)));
  mGrappleClawGen.reset(NParticleUtilsMP1::elementgen_build(
      mGrappleClawDesc, mSceneProxy,
      NParticleUtilsMP1::build_params(mgr, *player.GetOwnerGOC()->EntityGOC()->GetArea(), player.GetOwnerGOC()->EntityGOC(), data)));
  CGameArea& area = *player.GetOwnerGOC()->EntityGOC()->GetArea();
  mGrappleSwooshGen.reset(NParticleUtilsMP1::swoosh_build(mGrappleSwooshDesc, area.GetSceneProxy(),
                                      NParticleUtilsMP1::build_params(mgr, area, player.GetOwnerGOC()->EntityGOC(), data)));
  const CTransform4f cameraXf = GameLogicMP1(mgr).GetCameraManager()->GetCurrentCameraTransform(mgr);
  mGrappleSwooshGen->MPT_SetOrientation(cameraXf.GetRotation());
  mGrappleSwooshGen->HACK_PreGenerate(mGrappleSwooshGen->GetNodeCount() - 1);
  mBeamT = 0.f;
  mBeamDist = 0.f;
  mAnglePhase = 0.f;
  mXAmplitude = kAmplitudeHorizontal;
  mZAmplitude = kAmplitudeVertical;
  mGrappleHitGen->SetParticleEmission(false, CParticleGen::kR_Yes);
  mGrappleClawGen->SetParticleEmission(true, CParticleGen::kR_Yes);
  NGunUtilsMP1::PlaySfx(NMP1AudioSounds::SFXsam_b_grapfire_00_oneshot, mAreaAssetId, mOwnerId, false, false, kSfxPan);
  mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, kGrappleFireRumble, 1.f);
}

void CGrappleArmMP1::GrappleBeamDisonnected() {
  if (mGrappleLoopSfx.IsValid()) {
    mGrappleLoopSfx.Stop();
    mGrappleLoopSfx = CAudioHandle::NullHandle();
  }
}

void CGrappleArmMP1::EnterFreeLook(int gunId, int setId, CStateManager& mgr, CEntityMP1& entity) {
  if (!mSuitLoading) {
    mActive = true;
    mArmMoving = true;
    mAnimState = kAS_GunControllerAnimation;
    mGunController->EnterFreeLook(mgr, gunId, entity, setId);
  }
}

void CGrappleArmMP1::EnterFidget(CStateManager& mgr, int type, int animSet, int gunId, CEntityMP1& entity) {
  if (!mSuitLoading) {
    mActive = true;
    mArmMoving = true;
    mAnimState = kAS_GunControllerAnimation;
    mGunController->EnterFidget(mgr, type, animSet, gunId, entity);
  }
}

void CGrappleArmMP1::EnterComboFire(int gunId, CStateManager& mgr, CEntityMP1& entity) {
  if (mSuitLoading) {
    return;
  }
  if (NSharedPlayerControls::GetUseShortFreeLookLeftArmDelay(mgr)) {
    mActive = true;
    mArmMoving = true;
    mAnimState = kAS_GunControllerAnimation;
    mGunController->EnterComboFire(mgr, gunId, entity);
  } else {
    mGunController->ReturnToDefault(mgr, entity, 0.f, false);
  }
}

void CGrappleArmMP1::ReturnToDefault(CStateManager& mgr, CEntityMP1& entity, float dt, bool setState) {
  if (!mSuitLoading) {
    mGunController->ReturnToDefault(mgr, entity, dt, setState);
  }
}

void CGrappleArmMP1::EnterIdle(CStateManager& mgr, CEntityMP1& entity) {
  if (!mSuitLoading) {
    mGunController->EnterIdle(mgr, entity);
  }
}

void CGrappleArmMP1::EnterStruck(CStateManager& mgr, CEntityMP1& entity, float angle, bool bigStrike,
                                 bool notInFreeLook) {
  if (mSuitLoading) {
    return;
  }
  if (mIsGrappling) {
    StopGrappleActivity();
    mIsGrappling = false;
  }
  if (!mArmMoving) {
    mActive = true;
    mArmMoving = true;
    mAnimState = kAS_GunControllerAnimation;
  }
  mGunController->EnterStruck(mgr, angle, bigStrike, notInFreeLook, entity);
}

void CGrappleArmMP1::AsyncLoadSuit(CStateManager& mgr) {
  const int suit = NGunUtilsMP1::GetRenderSuit(mgr);
  if (suit == mLoadedSuit) {
    return;
  }
  mGrappleArmModel.clear();
  mGunController.reset();
  mSuitLoading = true;
  mLoadedSuit = uint(suit) < 8 ? skRenderSuitId[suit] : CPlayerStateMP1::EPlayerSuit(0);
}

void CGrappleArmMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_Registered:
    AsyncLoadSuit(mgr);
    break;
  case kSM_Deleted:
    mUserEventConnection.reset();
    break;
  default:
    break;
  }
}
