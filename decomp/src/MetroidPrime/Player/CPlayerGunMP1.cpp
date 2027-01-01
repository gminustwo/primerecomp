#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "Reprimed.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEnvFxManagerMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CRainSplashGenMP1.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Components/Entities/CMetroidBetaMP1.hpp"
#include "MetroidPrime/Weapons/CPowerBombMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/HUD/CSamusHudMP1.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NPlayerUtils.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/NSharedPlayerControls.hpp"
#include "MetroidPrime/CStringTableMPT.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakGunResMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerGunMP1.hpp"
#include "MetroidPrime/Weapons/CAuxWeaponMP1.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CGunWeaponMP1.hpp"
#include "MetroidPrime/Weapons/CIceBeamMP1.hpp"
#include "MetroidPrime/Weapons/CPhazonBeamMP1.hpp"
#include "MetroidPrime/Weapons/CPlasmaBeamMP1.hpp"
#include "MetroidPrime/Weapons/CPowerBeamMP1.hpp"
#include "MetroidPrime/Weapons/CWaveBeamMP1.hpp"
#include "MetroidPrime/Weapons/GunController/CGunMotionMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/Components/CBombMP1GOC.hpp"
#include "MetroidPrime/Components/CPowerBombMP1GOC.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlatformMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "MetroidPrime/Weapons/NGunUtilsMP1.hpp"
#include "libm.h"

float kVerticalAngleTable[3] = {-30.f, 0.f, 30.f};
float kHorizontalAngleTable[3] = {30.f, 30.f, 30.f};
float kVerticalVarianceTable[3] = {30.f, 30.f, 30.f};
float CPlayerGunMP1::CMotionState::kGunExtendDistance = 0.125f;

// How a beam charges and repeats, in frames of a 60th of a second. The names are guesses.
struct SBeamTiming {
  int mMaxRapidFireShots;
  int mRapidFireSteps[3];
  int mChargeSoundTriggered;
  int mChargeTriggered;
  int mChargeWarmUp;
  int mChargeFull;
};
static const SBeamTiming kDefaultTiming = {0, {0, 0, 0}, 21, 21, 60, 108};
static const SBeamTiming kPowerBeamTiming = {2, {10, 10, 0}, 22, 22, 22, 82};
static const SBeamTiming kWaveBeamTiming = {1, {30, 0, 0}, 32, 32, 32, 82};
static const SBeamTiming kIceBeamTiming = {0, {0, 0, 0}, 21, 21, 21, 108};
static const SBeamTiming kPlasmaBeamTiming = {1, {22, 0, 0}, 38, 38, 38, 82};
static const SBeamTiming* const kBeamTimings[4] = {&kPowerBeamTiming, &kIceBeamTiming, &kWaveBeamTiming,
                                                   &kPlasmaBeamTiming};

static inline const SBeamTiming& GetBeamTiming(int beam) {
  switch (beam) {
  case CPlayerStateMP1::kBI_Power:
    return kPowerBeamTiming;
  case CPlayerStateMP1::kBI_Ice:
    return kIceBeamTiming;
  case CPlayerStateMP1::kBI_Wave:
    return kWaveBeamTiming;
  case CPlayerStateMP1::kBI_Plasma:
    return kPlasmaBeamTiming;
  default:
    return kDefaultTiming;
  }
}

static inline const SBeamTiming& GetBeamTiming(int firstPhase, int beam) {
  return firstPhase == CPlayerGunMP1::kCP_AnimAndSfx ? kDefaultTiming : GetBeamTiming(beam);
}

static const CObjectId* const kFromMissileSounds[4] = {
    &NMP1AudioSounds::SFXsam_b_misswitch_01_oneshot, &NMP1AudioSounds::SFXsam_b_misswitch_11_oneshot,
    &NMP1AudioSounds::SFXsam_b_misswitch_21_oneshot, &NMP1AudioSounds::SFXsam_b_misswitch_31_oneshot};
static const CObjectId* const kToMissileSounds[4] = {
    &NMP1AudioSounds::SFXsam_b_misswitch_00_oneshot, &NMP1AudioSounds::SFXsam_b_misswitch_10_oneshot,
    &NMP1AudioSounds::SFXsam_b_misswitch_20_oneshot, &NMP1AudioSounds::SFXsam_b_misswitch_30_oneshot};
static const CObjectId* const kChargeSounds[4] = {
    &NMP1AudioSounds::SFXsam_a_cbmcharge_lp_00_looped, &NMP1AudioSounds::SFXsam_a_icecharge_lp_00_looped,
    &NMP1AudioSounds::SFXsam_a_wavcharge_lp_00_looped, &NMP1AudioSounds::SFXsam_a_placharge_lp_00_looped};
static const CObjectId* kToBeamSounds[4] = {
    &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_iceswitch_00_oneshot,
    &NMP1AudioSounds::SFXsam_b_wavswitch_00_oneshot, &NMP1AudioSounds::SFXsam_b_plaswitch_00_oneshot};
static const CObjectId* kFromBeamSounds[4] = {
    &gkInvalidAssetId, &NMP1AudioSounds::SFXsam_b_iceswitch_01_oneshot,
    &NMP1AudioSounds::SFXsam_b_wavswitch_01_oneshot, &NMP1AudioSounds::SFXsam_b_plaswitch_01_oneshot};

struct SBeamSelect {
  CPlayerStateMP1::EItemType mItem;
  CPlayerStateMP1::EBeamId mBeam;
  NControlCommands::ECommand mCommand;
};
static const SBeamSelect kBeamSelects[4] = {
    {CPlayerStateMP1::kIT_PowerBeam, CPlayerStateMP1::kBI_Power, NControlCommands::kC_PowerBeam},
    {CPlayerStateMP1::kIT_IceBeam, CPlayerStateMP1::kBI_Ice, NControlCommands::kC_IceBeam},
    {CPlayerStateMP1::kIT_WaveBeam, CPlayerStateMP1::kBI_Wave, NControlCommands::kC_WaveBeam},
    {CPlayerStateMP1::kIT_PlasmaBeam, CPlayerStateMP1::kBI_Plasma, NControlCommands::kC_PlasmaBeam}};
const CPlayerStateMP1::EItemType CPlayerGunMP1::mBeamArr[4] = {
    CPlayerStateMP1::kIT_PowerBeam, CPlayerStateMP1::kIT_IceBeam, CPlayerStateMP1::kIT_WaveBeam,
    CPlayerStateMP1::kIT_PlasmaBeam};
// By mComboAmmoIdx: nothing, missiles.
const CPlayerStateMP1::EItemType CPlayerGunMP1::mItemArr[2] = {CPlayerStateMP1::kIT_Invalid, CPlayerStateMP1::kIT_Missiles};
const CPlayerStateMP1::EItemType CPlayerGunMP1::mComboArr[4] = {
    CPlayerStateMP1::kIT_SuperMissile, CPlayerStateMP1::kIT_IceSpreader, CPlayerStateMP1::kIT_Wavebuster,
    CPlayerStateMP1::kIT_Flamethrower};
static const CObjectId* kEmptySounds[2] = {&gkInvalidAssetId, &NMP1AudioSounds::SFXsam_a_mislemp_00_oneshot};
const CVector3f CPlayerGunMP1::kGunScaleVector(2.f, 2.f, 2.f);
static constexpr CGuid skGunLightColorVariable(0xb04ae1eb, 0xed74, 0x4881, 0x95, 0xba, 0x3c, 0x2d, 0x85, 0xaf, 0xc2, 0xc4);
static const float kChargeShake[3] = {-0.001f, 0.f, 0.001f};
static constexpr CColor4f skFluidColor(1.f, 1.f, 1.f, 1.f);
static const CDataEnumValue kChargeRumbles[4] = {
    CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("4f8d467b-35b7-4276-99d5-9a2c46a5f7f8")),
    CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("7682c622-0498-49fd-bc66-f4fae8f21175")),
    CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("48484365-1c3c-41a6-8834-25ebdc3afd05")),
    CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("36ea34c0-3286-46ca-9a63-fd94ac23e53b"))};
static const CModelFlagsMPT kThermalFlags = CModelFlagsMPT::Normal();
static const CModelFlagsMPT kHandFlags =
    CModelFlagsMPT::Normal().WithOtherFlags(CModelFlagsMPT::TFlags(kMF_WriteZBufferFirst));

static const CMaterialFilterMP1 skSolidFilter = CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_ProjectilePassthrough, kMT_Player));
static const CMaterialFilterMP1 skAimFilter =
    CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_ProjectilePassthrough));
static const CIncludeExcludeCollisionFilterMP1 skAimCollisionFilter(skAimFilter);
static const CIncludeExcludeCollisionFilterMP1 skCharacterCollisionFilter(CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid, kMT_Character), CMaterialListMP1(kMT_ProjectilePassthrough, kMT_Player)));
static const CIncludeExcludeCollisionFilterMP1 skSolidCollisionFilter(skSolidFilter);

static inline const rstl::ncrc_ptr< CSceneProxy >& PlayerScene(const CStateManager& mgr) {
  return GameLogicMP1(mgr).GetPlayer()->GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy();
}

static inline bool GetDigitalHeldInput(const CStateManager& mgr, const CFinalInput& input,
                                       NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalHeldInput(NControlCommands::GetDataEnumValueForCommand(command), input,
                                                   CCommandFrame::kFM_Filtered);
}

static inline bool GetDigitalPressedInput(const CStateManager& mgr, const CFinalInput& input,
                                          NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalPressedInput(NControlCommands::GetDataEnumValueForCommand(command), input,
                                                      CCommandFrame::kFM_Filtered);
}

static inline void DrawArm(const CStateManager& mgr, const CGrappleArmMP1& arm, const CModelFlagsMPT& flags,
                           bool inPhazonBeam) {
  if (!arm.GetActive() || arm.GetAnimState() == CGrappleArmMP1::kAS_Done) {
    return;
  }
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (CVector3f::Dot(arm.GetTransform().GetColumn(2), player.GetTransform().GetColumn(2)) > 0.1f ||
      player.GetGrappleState() != CPlayerMP1::kGS_None) {
    arm.Render(mgr, arm.IsArmMoving() ? flags : CModelFlagsMPT::Normal(), inPhazonBeam);
  }
}

static inline bool GetDigitalHeldInputUnfiltered(const CStateManager& mgr, const CFinalInput& input,
                                                 NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalHeldInput(NControlCommands::GetDataEnumValueForCommand(command), input,
                                                   CCommandFrame::kFM_Unfiltered);
}

void CPlayerGunMP1::InitBeamData() {
  mSelectableBeams[0] = mPowerBeam.get();
  mSelectableBeams[1] = mIceBeam.get();
  mSelectableBeams[2] = mWaveBeam.get();
  mSelectableBeams[3] = mPlasmaBeam.get();
  SetPrimaryWeapon(mSelectableBeams[0]);
  mNextBeam = mCurrentBeam;
  if (mHoloTransitionGen.get() != nullptr) {
    mHoloTransitionGen->SetParticleEmission(true, CParticleGen::kR_Yes);
  }
}

void CPlayerGunMP1::InitBombData(IMP1EntityBaseGOC& owner) {
  mBombEffects.push_back(rstl::reserved_vector< TLockedToken< CGenDescription >, 3 >());
  mBombEffects.push_back(rstl::reserved_vector< TLockedToken< CGenDescription >, 3 >());
  const CObjectId& area = owner.EntityGOC()->GetAreaAssetId();
  const TToken< CGenDescription > set =
      NParticleUtilsMP1::build_gen_description(CObjectId(gpTweakGunRes->mBombSet), area);
  const TToken< CGenDescription > explode =
      NParticleUtilsMP1::build_gen_description(CObjectId(gpTweakGunRes->mBombExplode), area);
  const TToken< CGenDescription > attract =
      NParticleUtilsMP1::build_gen_description(CObjectId(gpTweakGunRes->mBombAttract), area);
  const TToken< CGenDescription > powerExplode =
      NParticleUtilsMP1::build_gen_description(CObjectId(gpTweakGunRes->mPowerBombExplode), area);
  const TToken< CGenDescription > powerSecondary =
      NParticleUtilsMP1::build_gen_description(CObjectId(gpTweakGunRes->mPowerBombSecondary), area);
  mBombEffects[0].emplace_back(TLockedToken< CGenDescription >(set));
  mBombEffects[0].emplace_back(TLockedToken< CGenDescription >(explode));
  mBombEffects[0].emplace_back(TLockedToken< CGenDescription >(attract));
  mBombEffects[1].emplace_back(TLockedToken< CGenDescription >(powerExplode));
  mBombEffects[1].emplace_back(TLockedToken< CGenDescription >(powerSecondary));
}

void CPlayerGunMP1::InitMuzzleData(CStateManager& mgr, IMP1EntityBaseGOC& owner,
                                   rstl::intrusive_ptr< CParticleExternalData >& data) {
  for (int i = 0; i < 5; ++i) {
    const CObjectId id = gpTweakGunRes->mAuxMuzzle[i];
    if (id == gkInvalidAssetId) {
      mAuxMuzzleEffects.push_back(rstl::optional_object< TLockedToken< CGenDescription > >());
      mAuxMuzzleGenerators.push_back(rstl::auto_ptr< CParticleGen >());
    } else {
      mAuxMuzzleEffects.emplace_back(rstl::optional_object< TLockedToken< CGenDescription > >(
          NParticleUtilsMP1::build_gen_description(id, owner.EntityGOC()->GetAreaAssetId())));
      CGameArea& area = *owner.EntityGOC()->GetArea();
      CElementGen* const gen = NParticleUtilsMP1::elementgen_build(
          *mAuxMuzzleEffects[i], area.GetSceneProxy(), NParticleUtilsMP1::build_params(mgr, area, &owner, data));
      gen->SetParticleEmission(false, CParticleGen::kR_Yes);
      mAuxMuzzleGenerators.push_back(rstl::auto_ptr< CParticleGen >(gen));
    }
  }
}

void CPlayerGunMP1::InitCTData() { mComboXferGen = rstl::auto_ptr< CParticleGen >(); }

void CPlayerGunMP1::LoadHandAnimTokens() {}

void CPlayerGunMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& planes) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan) {
    return;
  }
  const CPlayerStateMP1::EPlayerVisorMP1 visor = logic.GetPlayerState()->GetActiveVisor(mgr);
  if (mGrappleArm->GetActive()) {
    mGrappleArm->PreRender(mgr, planes);
  }
  if (mCurrentBeam->GetSolidModelData().valid()) {
    mCurrentBeam->SolidModelData()->OverrideLightProbeWorldPositionEvaluation(
        NPlayerUtils::GetPlayerPosition(mgr), NModelDataMP1::kWM_Normal);
  }
  if (visor == CPlayerStateMP1::kPV_XRay && mRightHandModel.GetAnimationData() != nullptr) {
    mRightHandModel.AnimationData()->PreRender(mgr);
  }
}

bool CPlayerGunMP1::IsUpperRightArmVisible(const CStateManager& mgr) const {
  if (mInBigStrike && !mLockedOn && !(x6c_ <= 0.35f)) {
    return false;
  }
  if (GameLogicMP1(mgr).GetPlayer()->GetGunHolsterState() != CPlayerMP1::kGH_Drawn) {
    return false;
  }
  if (!mGrappleArm->GetActive()) {
    return true;
  }
  const uint state = mGrappleArm->GetAnimState();
  return state - 2 > 5;
}

bool CPlayerGunMP1::IsRightHandVisible(const CStateManager& mgr) const {
  return GameLogicMP1(mgr).GetPlayer()->GetGunHolsterState() != CPlayerMP1::kGH_Holstered;
}

void CPlayerGunMP1::RenderEnergyDrainEffects(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (const CPlayerMP1* const player = TCastToConstPtr< CPlayerMP1 >(logic.GetObjectById(mPlayerId))) {
    const rstl::vector< CEnergyDrainSourceMP1 >& sources = player->GetEnergyDrain().GetEnergyDrainSources();
    for (const CEnergyDrainSourceMP1& source : sources) {
      if (const CMetroidBetaMP1* const metroid =
              TCastToConstPtr< CMetroidBetaMP1 >(logic.GetObjectById(source.GetEnergyDrainSourceId()))) {
        metroid->RenderHitGunEffect(mgr);
        return;
      }
    }
  }
}

void CPlayerGunMP1::Render(const CStateManager& mgr, const CVector3f& pos, const CModelFlagsMPT& flags) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CGameRenderCommandState& state = *logic.RenderCommandState();
  if (mUnderWaterBubbles.get() != nullptr) {
    NParticleUtilsMP1::render_particle_effect_module(mgr, state, *mUnderWaterBubbles);
  }
  const CGameRenderCommandState::TModelFlags newFlags(state.GetOverrideFlags().GetBits() | 0x100);
  const CGameRenderCommandState::TModelFlags oldFlags = state.GetOverrideFlags();
  state.SetOverrideFlags(newFlags);
  const CPlayerStateMP1::EPlayerVisorMP1 visor = logic.GetPlayerState()->GetCurrentVisor();

  CTransform4f gunXf = CTransform4f::Translate(pos) * GetGunWorldTransform();
  const CTransform4f elbowXf = gunXf * mElbowLocalXf;
  if (mChargePhase != kCP_NotCharging && (mStateFlags & 0x10) == 0) {
    gunXf.AddTranslation(CVector3f(mShakeX, mShakeZ, 0.f));
  }
  const CGunMorph::EGunState gunState = mMorph.GetGunState();
  if (mChargePhase == kCP_FxGrown && mAuxMuzzleGenerators[mCurrentAuxBeam].get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, state, *mAuxMuzzleGenerators[mCurrentAuxBeam], 1.f);
  }
  mCurrentBeam->DrawMuzzleFx(mgr);
  if (gunState == CGunMorph::kGS_InWipe || gunState == CGunMorph::kGS_OutWipe) {
    NParticleUtilsMP1::render_particle(mgr, state, *mHoloTransitionGen, 1.f);
  }
  if ((mStateFlags & 0x10) != 0) {
    mAuxWeapon->RenderMuzzleFx(mgr);
  }
  mAuxWeapon->RenderEffectModules(mgr);
  mCurrentBeam->PreRender(mgr, gunXf);
  mCurrentBeam->PreRenderGunFx(mgr, gunXf);
  const bool drawSuitArm = IsUpperRightArmVisible(mgr);
  mGunMotion->Draw(mgr, gunXf);

  switch (gunState) {
  case CGunMorph::kGS_OutWipeDone:
    if (visor == CPlayerStateMP1::kPV_XRay && IsRightHandVisible(mgr)) {
      const CTransform4f handXf = elbowXf * CTransform4f::Translate(CVector3f(-0.f, 0.02f, -0.2f));
      const bool inFluid = logic.GetCameraManager()->GetInsideFluid(mgr);
      const float exposure = mgr.SceneManager()->GetPostFXManager()->GetInverseExposure(EExposureUsage(1));
      CModelFlagsMPT handFlags = kHandFlags;
      if (inFluid) {
        handFlags = kHandFlags.WithColorAdd(CColor4f::ScaleRGB(skFluidColor, exposure));
      }
      mRightHandModel.Render(state, mgr, handXf, handFlags, nullptr);
    }
    if (flags.ShouldRender()) {
      CModelFlagsMPT useFlags = flags;
      if (visor == CPlayerStateMP1::kPV_Thermal) {
        useFlags = kThermalFlags;
      } else if (mPhazonBeamMorphing) {
        useFlags = CModelFlagsMPT::ColorDarken(1.f - mPhazonMorphT);
      }
      mCurrentBeam->Draw(mgr, gunXf, useFlags,
                         CGunWeaponMP1::TDrawFlags(uchar(drawSuitArm ? CGunWeaponMP1::kDF_SuitArm : CGunWeaponMP1::kDF_None)));
    }
    DrawArm(mgr, *mGrappleArm, CModelFlagsMPT::Normal(), mInPhazonBeam);
    break;
  case CGunMorph::kGS_InWipeDone:
  case CGunMorph::kGS_InWipe:
  case CGunMorph::kGS_OutWipe: {
    const CTransform4f handXf = elbowXf * CTransform4f::Translate(CVector3f(-0.f, 0.02f, -0.2f));
    if (visor == CPlayerStateMP1::kPV_XRay) {
      mRightHandModel.Render(state, mgr, handXf, kHandFlags, nullptr);
    }
    mCurrentBeam->DrawHologramTransition(mgr, gunXf, elbowXf.GetColumn(2), x5a0_);
    mCurrentBeam->DrawUpperArmForTransition(mgr, gunXf, flags);
    DrawArm(mgr, *mGrappleArm, CModelFlagsMPT::Normal(), mInPhazonBeam);
    break;
  }
  default:
    break;
  }
  mCurrentBeam->PostRenderGunFx(mgr, gunXf);
  if (mComboFiring && mComboXferGen.get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, state, *mComboXferGen, 1.f);
  }
  RenderEnergyDrainEffects(mgr);
  state.SetOverrideFlags(oldFlags);
}

void CPlayerGunMP1::GetLctrWithShake(CTransform4f& xfOut, const CModelDataMP1& mData, const rstl::string& name,
                                     bool shake, bool dynamic) {
  xfOut = mData.GetScaledLocatorTransform(name);
  if (mCharging && shake) {
    xfOut.AddTranslation(CVector3f(mShakeX, mShakeZ, 0.f));
  }
}

void CPlayerGunMP1::PlayAnim(SamusGun::ELegacyAnimType type, bool loop) {
  if (mNextState != kNS_ChangeWeapon) {
    mCurrentBeam->PlayAnim(type, loop);
  }
  CObjectId sfx = CObjectId::Invalid();
  switch (type) {
  case SamusGun::kGAT_FromMissile:
    mStateFlags &= ~4;
    sfx = *kFromMissileSounds[mCurrentBeamId];
    break;
  case SamusGun::kGAT_ToMissile:
    mStateFlags &= ~1;
    sfx = *kToMissileSounds[mCurrentBeamId];
    break;
  case SamusGun::kGAT_MissileReload:
    sfx = NMP1AudioSounds::SFXsam_a_mislload_00_oneshot;
    break;
  case SamusGun::kGAT_FromBeam:
    sfx = *kFromBeamSounds[mCurrentBeamId];
    break;
  default:
    break;
  }
  if (sfx != CObjectId::Invalid()) {
    NGunUtilsMP1::PlaySfx(sfx, mUnderwater, false, 0x4a);
  }
}

void CPlayerGunMP1::CancelFiring(CStateManager& mgr, CEntityMP1& entity) {
  if (mChargePhase == kCP_ComboFireDone) {
    ReturnArmAndGunToDefault(mgr, entity, true);
  }
  if ((mStateFlags & 0x10) != 0) {
    StopContinuousBeam(mgr, entity, true);
    if ((mStateFlags & 8) == 0) {
      mStateFlags = (mStateFlags & ~0x17) | 1;
    }
    mComboAmmoIdx = 0;
    mMissileMode = kMM_Inactive;
  }
  if (mChargePhase != kCP_NotCharging) {
    mCurrentBeam->ActivateCharge(mgr, false, false);
    ResetCharge(mgr, true);
  }
  Reset(mgr, false);
}

void CPlayerGunMP1::ChangeWeapon(const CPlayerStateMP1& playerState, CStateManager& mgr, CEntityMP1& entity) {
  if (mOutgoingBeam != nullptr && mOutgoingBeam != mCurrentBeam) {
    mOutgoingBeam->Unload(mgr, PlayerScene(mgr));
  }
  mLoadingBeam = mSelectableBeams[mNextBeamId];
  if (mLoadingBeam != nullptr && mLoadingBeam != mCurrentBeam) {
    mLoadingBeam->Load(mgr, CGunWeaponMP1::kDA_One);
    mAuxWeapon->Load(mNextBeamId, mgr);
  }
  mCurrentBeam->EnableFx(false);
  mRequestImmediateRecharge = mChargePhase != kCP_NotCharging;
  ResetBeamParams(mgr, entity, playerState, true);
  mMorph.StartWipe(CGunMorph::kD_In);
}

float CPlayerGunMP1::GetChargePercentage() const {
  if (!mCharging) {
    return 0.f;
  }
  const float full = GetChargeFullTime();
  return full > 0.f ? CMath::Clamp(0.f, mChargeBeamFactor / full, 1.f) : 0.f;
}

void CPlayerGunMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type, float dt) {
  if (type != kUE_Projectile || mChargePhase != kCP_ComboFireDone) {
    return;
  }
  bool fired = false;
  if ((mCurrentBeamId != CPlayerStateMP1::kBI_Wave && mCurrentBeamId != CPlayerStateMP1::kBI_Plasma) ||
      (mLastFireButtonStates & 1) != 0) {
    FireSecondary(dt, mgr);
    fired = true;
  }
  if ((mStateFlags & 0x10) == 0) {
    mStateFlags |= 0x10;
  }
  SwitchToRecoil(mgr, true);
  if (fired) {
    mCurrentBeam->EnableSecondaryFx(mgr, CGunWeaponMP1::kSFT_ToCombo, PlayerScene(mgr));
  }
}

void CPlayerGunMP1::UpdatePenetration(const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVector3f eye = logic.GetPlayer()->GetEyePosition();
  const CVector3f toMuzzle = (GetGunWorldTransform() * mBeamLocalXf).GetTranslation() - eye;
  TUniqueId id = kInvalidUniqueId;
  rstl::reserved_vector< TUniqueId, 1024 > nearList;
  logic.BuildNearList(nearList, eye, toMuzzle.AsNormalized(), toMuzzle.MagSquared(), skSolidFilter, nullptr);
  const CRayCastResultMP1 result = logic.RayWorldIntersection(id, eye, toMuzzle.AsNormalized(), toMuzzle.MagSquared(),
                                                              skSolidCollisionFilter, nearList);
  mPenetrating = result.IsValid();
}

CTransform4f CPlayerGunMP1::ComputeGunModelViewTransform(const CStateManager& mgr) const {
  CTransform4f xf =
      CTransform4f::Translate(GameLogicMP1(mgr).GetCameraManager()->GetGlobalCameraTranslation(mgr)) * GetGunWorldTransform();
  if (mChargePhase != kCP_NotCharging && (mStateFlags & 0x10) == 0) {
    xf.AddTranslation(CVector3f(mShakeX, mShakeZ, 0.f));
  }
  return xf;
}

void CPlayerGunMP1::UpdateGunLight(const CTransform4f& xf, CStateManager& mgr) {
  if (mChargePhase == kCP_NotCharging) {
    return;
  }
  CParticleVariables& variables = mCurrentBeam->GetChargeMuzzleFx()->mParticleVariables;
  if (variables.GetDescription() == nullptr ||
      !CParticleVariablesDescription::IsHandleValidInternal(mGunLightColor.mIdx)) {
    return;
  }
  variables.BindColor(mGunLightColor,
                      CColor4f16::FromColor4f(CColor4f::Lerp(CColor4f(0.f, 0.f, 0.f, 1.f), x79c_, GetChargePercentage())));
}

void CPlayerGunMP1::UpdateGunHeatVisual(CStateManager& mgr, float dt) {
  const float smoke = CMath::Clamp(0.f, mShotSmokeTimer * 0.5f, 1.f);
  float heat = rstl::max_val(GetChargePercentage(), smoke);
  if (__builtin_fabsf(heat) < 0.00001f) {
    heat = CMath::NeonMax(mHeat - 0.5f * dt, 0.f);
  }
  mHeat = heat;
  if (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Thermal &&
      mCurrentBeam != nullptr) {
    mCurrentBeam->SetHeatVisualLevel(mHeat);
  }
}

void CPlayerGunMP1::ProcessGunMorph(float dt, CStateManager& mgr) {
  const CGunMorph::EGunState gunState = mMorph.GetGunState();
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPlayerMP1& player = *logic.GetPlayer();
  const CPlayerMP1::EPlayerMorphBallStateMP1 morphState = player.GetMorphballTransitionState();
  CPlayerStateMP1& playerState = *logic.PlayerState();
  switch (gunState) {
  case CGunMorph::kGS_InWipeDone:
    if (mCurrentBeamId != mNextBeamId && mLoadingBeam != nullptr && mLoadingBeam->IsLoaded() &&
        mAuxWeapon->IsLoaded()) {
      CGunWeaponMP1* const loaded = mLoadingBeam;
      mLoadingBeam = nullptr;
      mOutgoingBeam = loaded != mCurrentBeam ? mCurrentBeam : nullptr;
      mCurrentBeamId = mNextBeamId;
      mCurrentAuxBeam = mNextBeamId;
      mCanShowAuxMuzzleEffect = true;
      SetPrimaryWeapon(mSelectableBeams[mCurrentBeamId]);
      mNextBeam = mCurrentBeam;
      mMorph.SetWeaponChanged();
      playerState.SetCurrentBeam(mNextBeamId);
    }
    break;
  case CGunMorph::kGS_InWipe:
  case CGunMorph::kGS_OutWipe: {
    const float scale = gunState == CGunMorph::kGS_InWipe ? 3.f : 2.f;
    x5a0_ = ComputeGunModelViewTransform(mgr) * CVector3f(-0.f, 0.f, mMorph.GetYLerp() - 0.646196f);
    CElementGen& gen = static_cast< CElementGen& >(*mHoloTransitionGen);
    NParticleUtilsMP1::elementgen_set_global_scale(gen, CVector3f(scale, scale, scale));
    NParticleUtilsMP1::elementgen_set_global_translation(static_cast< CElementGen& >(*mHoloTransitionGen), x5a0_);
    mHoloTransitionGen->Update(dt, NParticle::TUpdateFlags(NParticle::kUF_Default));
    break;
  }
  default:
    break;
  }
  mHoloTransitionGen->EnableSystem(gunState == CGunMorph::kGS_InWipe || gunState == CGunMorph::kGS_OutWipe);
  switch (mMorph.Update(0.44619602f, 1.938588f, dt)) {
  case CGunMorph::kME_OutWipeDone:
    if (mOutgoingBeam != nullptr && mOutgoingBeam != mCurrentBeam) {
      mOutgoingBeam->Unload(mgr, player.GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy());
      mOutgoingBeam = nullptr;
    }
    if (morphState != CPlayerMP1::kMS_Morphed) {
      NGunUtilsMP1::PlaySfx(*kToBeamSounds[mCurrentBeamId], mUnderwater, false, 0x4a);
    }
    mCurrentBeam->SetRainSplashGenerator(mRainSplashGenerator.get());
    mCurrentBeam->EnableFx(true);
    PlayAnim(SamusGun::kGAT_ToBeam, false);
    if (mInFreeLook) {
      EnterFreeLook(mgr, player);
    } else if (mRequestReturnToDefault) {
      ReturnArmAndGunToDefault(mgr, player, false);
    }
    if (mRequestImmediateRecharge || (mLastFireButtonStates & 1) != 0) {
      if (playerState.GetCurrentVisor() != CPlayerStateMP1::kPV_Scan) {
        mChargePhase = kCP_ChargeRequested;
      }
      mRequestImmediateRecharge = false;
    }
    mRequestReturnToDefault = false;
    mNextState = kNS_SetupBeam;
    break;
  case CGunMorph::kME_InWipeDone:
    NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXsam_b_wpnswitch_01_oneshot, 0x7f, 0x40, true, 0xff,
                                          false, 0);
    break;
  default:
    break;
  }
}

void CPlayerGunMP1::ProcessPhazonMorph(IMP1EntityBaseGOC& owner, float dt, CStateManager& mgr) {
  if (mPhazonBeamMorphing) {
    if (mIntoPhazonBeam) {
      mPhazonMorphT += 15.f * dt;
      if (mPhazonMorphT > 1.f) {
        mPhazonMorphT = 1.f;
      }
    } else {
      mPhazonMorphT -= 2.f * dt;
      if (mPhazonMorphT < 0.f) {
        mPhazonBeamMorphing = false;
        mPhazonMorphT = 0.f;
      }
    }
  }
  switch (mPhazonBeamState) {
  case kPBS_Entering:
    if (mPhazonBeam.get() != nullptr) {
      mPhazonBeam->Update(owner, dt, mgr);
      if (mPhazonBeam->IsLoaded()) {
        MorphToPhazon(true, mgr, *GameLogicMP1(mgr).GetPlayerState(), *owner.EntityMP1());
        PhazonColorRamp(false);
        mNextState = kNS_SetupBeam;
        mPhazonBeamState = kPBS_Active;
      }
    }
    break;
  case kPBS_Exiting:
    if (mNextBeam != nullptr) {
      mNextBeam->Update(owner, dt, mgr);
      if (mNextBeam->IsLoaded()) {
        mInPhazonBeam = false;
        MorphToPhazon(false, mgr, *GameLogicMP1(mgr).GetPlayerState(), *owner.EntityMP1());
        PhazonColorRamp(false);
        mNextState = kNS_SetupBeam;
        mPhazonBeamState = kPBS_Inactive;
      }
    }
    break;
  default:
    break;
  }
}

bool CPlayerGunMP1::IsRapidFireEnabled() const {
  return (mStateFlags & 1) != 0 && GetBeamTiming(mCurrentBeamId).mMaxRapidFireShots > 0;
}

float CPlayerGunMP1::GetChargeTriggeredTime() const { return GetBeamTiming(mFirstChargePhase, mCurrentBeamId).mChargeTriggered / 60.f; }

float CPlayerGunMP1::GetChargeFullTime() const { return GetBeamTiming(mFirstChargePhase, mCurrentBeamId).mChargeFull / 60.f; }

float CPlayerGunMP1::GetChargeSoundTriggeredTime() const { return GetBeamTiming(mFirstChargePhase, mCurrentBeamId).mChargeSoundTriggered / 60.f; }

float CPlayerGunMP1::GetChargeWarmUpTime() const { return GetBeamTiming(mFirstChargePhase, mCurrentBeamId).mChargeWarmUp / 60.f; }

int CPlayerGunMP1::GetMaxRapidFireShots() const { return GetBeamTiming(mFirstChargePhase, mCurrentBeamId).mMaxRapidFireShots; }

float CPlayerGunMP1::GetNextRapidFireTime() const {
  const SBeamTiming& timing = GetBeamTiming(mFirstChargePhase, mCurrentBeamId);
  switch (mRapidFireStep) {
  case 1:
    return timing.mRapidFireSteps[0] / 60.f;
  case 2:
    return timing.mRapidFireSteps[1] / 60.f;
  case 3:
    return timing.mRapidFireSteps[2] / 60.f;
  default:
    return 0.f;
  }
}

float CPlayerGunMP1::GetChargeRumbleTriggeredTime() const {
  const SBeamTiming& timing = GetBeamTiming(mCurrentBeamId);
  return (timing.mChargeTriggered - timing.mChargeFull + GetBeamTiming(mFirstChargePhase, mCurrentBeamId).mChargeFull) / 60.f;
}

float CPlayerGunMP1::GetChargeTriggeredPercentage() const {
  const float full = GetChargeFullTime();
  return full > 0.f ? CMath::Clamp(0.f, GetChargeTriggeredTime() / full, 1.f) : 0.f;
}

float CPlayerGunMP1::GetGunScale() { return 2.f; }

void CPlayerGunMP1::UpdateChargeRumbleTriggered(CStateManager& mgr) {
  if (mChargeBeamFactor > GetChargeRumbleTriggeredTime() && !x770_.IsValid() && uint(mCurrentBeamId) < 4) {
    x770_ = kChargeRumbles[mCurrentBeamId];
    mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::ERumbleEventType(0), x770_, 1.f);
  }
}

void CPlayerGunMP1::UpdateGunChargeEffects(const CStateManager& mgr, float t) {
  if (mCurrentBeam != nullptr) {
    mCurrentBeam->UpdateChargeEffects(t);
  }
}

void CPlayerGunMP1::ResetGunChargeEffects() {
  if (mCurrentBeam != nullptr) {
    mCurrentBeam->UpdateChargeEffects(0.f);
  }
}

void CPlayerGunMP1::UpdateAuxWeapons(float dt, const CTransform4f& targetXf, CStateManager& mgr, CEntityMP1& entity) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVector3f firePos = GetGunWorldTransform() * mBeamLocalXf.GetTranslation();
  const CVector3f shake = logic.GetCameraManager()->GetGlobalCameraTranslation(mgr);
  const CTransform4f shakenXf = targetXf.AsTranslated(shake);
  const bool comboFx =
      mAuxWeapon->UpdateComboFx(dt, kGunScaleVector, firePos + shake, shakenXf, mgr);
  if ((mStateFlags & 0x10) != 0) {
    if (mCurrentBeamId == CPlayerStateMP1::kBI_Wave && mAuxWeapon->HasTarget(mgr) == kInvalidUniqueId) {
      TUniqueId target = GetHomingTargetId(mgr);
      if (target == kInvalidUniqueId) {
        target = logic.GetPlayer()->GetAimTarget();
      }
      mAuxWeapon->SetNewTarget(target, mgr);
    }
    if (!comboFx) {
      const bool over = mCurrentBeamId == CPlayerStateMP1::kBI_Wave || mCurrentBeamId == CPlayerStateMP1::kBI_Plasma ||
                        mCurrentBeam->ComboFireOver();
      mCurrentBeam->EnableSecondaryFx(mgr, CGunWeaponMP1::kSFT_CancelCharge, PlayerScene(mgr));
      if (over) {
        mChargePhase = kCP_ChargeDone;
        ReturnArmAndGunToDefault(mgr, entity, false);
        if ((mStateFlags & 8) == 0) {
          mStateFlags = (mStateFlags & ~0x17) | 1;
        }
        mComboAmmoIdx = 0;
        mMissileMode = kMM_Inactive;
      }
    }
  } else if (mPhazonBeamActive) {
    static_cast< CPhazonBeamMP1* >(mCurrentBeam)->UpdateBeam(dt, targetXf, mBeamLocalXf, mgr);
  } else if (mCurrentBeamId == CPlayerStateMP1::kBI_Plasma) {
    static_cast< CPlasmaBeamMP1* >(mCurrentBeam)->UpdateBeam(dt, targetXf, mBeamLocalXf, mgr);
  }
}

TUniqueId CPlayerGunMP1::GetHomingTargetId(const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1& player = *logic.GetPlayer();
  TUniqueId target = player.GetOrbitTargetId();
  if (mComboFiring && target == kInvalidUniqueId && mCurrentBeamId == CPlayerStateMP1::kBI_Wave) {
    target = player.GetOrbitNextTargetId();
  }
  if (target == kInvalidUniqueId) {
    return kInvalidUniqueId;
  }
  if (const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(target))) {
    if (!actor->GetMaterialList().HasMaterial(kMT_Target)) {
      return kInvalidUniqueId;
    }
  }
  return target;
}

void CPlayerGunMP1::ReturnArmAndGunToDefault(CStateManager& mgr, CEntityMP1& entity, bool returnToDefault) {
  if (returnToDefault || !mInFreeLook) {
    mGunMotion->ReturnToDefault(mgr, entity, false);
    mGrappleArm->ReturnToDefault(mgr, entity, 0.f, false);
  }
  if (!mGunMotionFidgeting) {
    mCurrentBeam->ReturnToDefault(mgr, entity);
  }
  mGunMotionFidgeting = false;
}

void CPlayerGunMP1::CancelLockOn() {
  if (mLockedOn) {
    mLockedOn = false;
    mMotionState.SetState(CMotionState::kMS_CancelLockOn);
    if (mChargePhase == kCP_NotCharging && mComboAmmoIdx != 1) {
      PlayAnim(SamusGun::kGAT_BasePosition, false);
    }
  }
}

void CPlayerGunMP1::UpdateWeaponFire(float dt, CPlayerStateMP1& playerState, CStateManager& mgr, CEntityMP1& entity) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const uint oldStates = mLastFireButtonStates;
  mLastFireButtonStates = mFireButtonStates;
  mPressedFireButtonStates = mFireButtonStates & ~oldStates;
  uint pressed = mPressedFireButtonStates;
  const uint released = oldStates & ~mFireButtonStates;
  const CPlayerMP1::EPlayerMorphBallStateMP1 morphState = logic.GetPlayer()->GetMorphballTransitionState();
  const bool charging = mChargePhase != kCP_NotCharging;
  mReadyForShot = false;
  if (!mInBigStrike && !mCoolingCharge) {
    const CPlayerMP1& player = *logic.GetPlayer();
    const float coolDown = mCurrentBeam->GetWeaponInfo().mCoolDown;
    if ((pressed & 1) != 0) {
      if (mCooldown >= coolDown) {
        if (logic.GetPlayerState()->GetTransitioningVisor() != CPlayerStateMP1::kPV_Scan &&
            logic.GetPlayerState()->GetCurrentVisor() != CPlayerStateMP1::kPV_Scan) {
          mReadyForShot = true;
        }
        mCooldown = 0.f;
      }
    } else if (mCooldown >= coolDown) {
      mCooldown = coolDown;
      if (morphState == CPlayerMP1::kMS_Unmorphed && playerState.ItemEnabled(CPlayerStateMP1::kIT_ChargeBeam) &&
          player.GetGunHolsterState() == CPlayerMP1::kGH_Drawn && player.GetGrappleState() == CPlayerMP1::kGS_None &&
          logic.GetPlayerState()->GetTransitioningVisor() != CPlayerStateMP1::kPV_Scan &&
          logic.GetPlayerState()->GetCurrentVisor() != CPlayerStateMP1::kPV_Scan && !charging &&
          (mLastFireButtonStates & 1) != 0) {
        mReadyForShot = true;
        pressed |= 1;
        mCooldown = 0.f;
      }
    }
    mCooldown += dt;
  }
  if (mRequestImmediateRecharge) {
    mRequestImmediateRecharge = (mLastFireButtonStates & 1) != 0;
  }
  if (mPowerBomb != kInvalidUniqueId && logic.CanCreateProjectile(mPlayerId, kWT_PowerBomb, 1)) {
    const TUniqueId none = kInvalidUniqueId;
    mPowerBombStatusChanged.Send(mgr, none);
    mPowerBomb = kInvalidUniqueId;
  }

  if (morphState == CPlayerMP1::kMS_Morphed) {
    mBombReady = false;
    mPowerBombReady = false;
    if (mActorAttached) {
      return;
    }
    mBombReady = true;
    if (mPowerBomb != kInvalidUniqueId && !logic.CanCreateProjectile(mPlayerId, kWT_PowerBomb, 1)) {
      const CEntityMP1* const bomb = logic.GetObjectById(mPowerBomb);
      if (bomb != nullptr && !static_cast< const CPowerBombMP1* >(bomb)->IsEnding()) {
        mBombReady = false;
      }
    }
    if (((pressed & 1) != 0 || charging) && playerState.HasPowerUp(CPlayerStateMP1::kIT_MorphBallBombs)) {
      if (mBombReady) {
        DropBomb(kBW_Bomb, mgr);
      }
      return;
    }
    mPowerBombReady = playerState.HasPowerUp(CPlayerStateMP1::kIT_PowerBombs) &&
                      playerState.GetItemAmount(CPlayerStateMP1::kIT_PowerBombs) > 0 &&
                      logic.CanCreateProjectile(mPlayerId, kWT_PowerBomb, 1) &&
                      logic.CanCreateProjectile(mPlayerId, kWT_Bomb, 1);
    if ((pressed & 2) != 0 && mPowerBombReady) {
      DropBomb(kBW_PowerBomb, mgr);
    }
    return;
  }

  if ((mStateFlags & 8) != 0 || morphState != CPlayerMP1::kMS_Unmorphed) {
    return;
  }
  if ((pressed & 2) != 0 && mComboAmmoIdx == 0 && (mStateFlags & 2) == 0 && mChargePhase == kCP_NotCharging) {
    const int missiles = playerState.GetItemAmount(CPlayerStateMP1::kIT_Missiles);
    if (mNextState == kNS_EnterMissile || mNextState == kNS_ExitMissile) {
      return;
    }
    if (playerState.HasPowerUp(CPlayerStateMP1::kIT_Missiles) && missiles > 0) {
      mRemainingMissiles = missiles > 5 ? 5 : missiles;
      if (!mInPhazonBeam) {
        mStateFlags = (mStateFlags & ~7) | 6;
        mComboAmmoIdx = 1;
        mMissileMode = kMM_Active;
      }
      FireSecondary(dt, mgr);
    } else if (mInvalidSfx.IsPlaying()) {
      mInvalidSfx.SetNull();
    } else {
      mInvalidSfx = NGunUtilsMP1::PlaySfx(NMP1AudioSounds::SFXsam_b_malfxn_00_oneshot, mUnderwater, false, 0x4a);
    }
    return;
  }
  if (mFidget.GetState() != CFidgetMP1::kS_NoFidget) {
    return;
  }
  if ((mStateFlags & 0x10) != 0 && mAuxWeapon->IsComboFxFiring(mgr)) {
    if ((mCurrentBeamId == CPlayerStateMP1::kBI_Wave && mPointBlankWorldSurface) || mLastFireButtonStates == 0) {
      StopContinuousBeam(mgr, entity, (mStateFlags & 8) != 0);
    }
    return;
  }
  if ((((mStateFlags & 1) != 0 && uint(mCurrentBeamId) < 4 && kBeamTimings[mCurrentBeamId]->mMaxRapidFireShots > 0) ||
       playerState.ItemEnabled(CPlayerStateMP1::kIT_ChargeBeam)) &&
      mPhazonBeamState == kPBS_Inactive) {
    ProcessChargeState(released, pressed, mgr, dt);
  } else {
    ProcessNormalState(released, pressed, mgr, dt);
  }
}

bool CPlayerGunMP1::InGunMode() {
  if ((mStateFlags & 1) != 0) {
    return true;
  }
  if ((mStateFlags & 0x10) == 0 && mNextState != kNS_ExitMissile) {
    mNextState = kNS_ExitMissile;
    PlayAnim(SamusGun::kGAT_FromMissile, false);
  }
  return false;
}

void CPlayerGunMP1::ProcessInput(const CFinalInput& input, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPlayerMP1& player = *logic.GetPlayer();
  CPlayerStateMP1& state = *logic.PlayerState();
  const bool struck = mInBigStrike && player.GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed;
  if (mCoolingCharge || struck || (mStateFlags & 8) != 0) {
    return;
  }
  const bool hasCharge = state.HasPowerUp(CPlayerStateMP1::kIT_ChargeBeam);
  const bool chargeEnabled = state.ItemEnabled(CPlayerStateMP1::kIT_ChargeBeam);
  if (hasCharge) {
    if (!chargeEnabled) {
      state.EnableItem(CPlayerStateMP1::kIT_ChargeBeam);
    }
  } else if (chargeEnabled) {
    state.DisableItem(CPlayerStateMP1::kIT_ChargeBeam);
    ResetCharge(mgr, false);
  }
  switch (player.GetMorphballTransitionState()) {
  case CPlayerMP1::kMS_Morphing:
  case CPlayerMP1::kMS_Unmorphing:
    mFireButtonStates = 0;
    break;
  case CPlayerMP1::kMS_Unmorphed:
    if ((mStateFlags & 0x10) == 0) {
      HandleWeaponChange(input, mgr, *logic.GetPlayer());
    }
  case CPlayerMP1::kMS_Morphed:
    mFireButtonStates = GetDigitalHeldInput(mgr, input, NControlCommands::kC_FireOrBomb) ? 1 : 0;
    mFireButtonStates |= GetDigitalHeldInput(mgr, input, NControlCommands::kC_MissileOrPowerBomb) ? 2 : 0;
    break;
  default:
    break;
  }
  if (mInPhazonBeam && player.GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed) {
    HandlePhazonChange(mgr, *logic.GetPlayer());
  }
}

void CPlayerGunMP1::HandleWeaponChange(const CFinalInput& input, CStateManager& mgr, CEntityMP1& entity) {
  x785_2_ = false;
  if (GetDigitalPressedInput(mgr, input, NControlCommands::kC_MorphBall)) {
    StopContinuousBeam(mgr, entity, true);
  }
  if ((mStateFlags & 8) == 0) {
    if (mInPhazonBeam) {
      HandlePhazonChange(mgr, entity);
    } else {
      HandleBeamChange(input, mgr, entity);
    }
  }
}

void CPlayerGunMP1::ResetCharge(CStateManager& mgr, bool resetBeam) {
  if (mChargePhase != kCP_NotCharging) {
    StopChargeSound(mgr);
  }
  if ((mStateFlags & 0x18) == 0) {
    const bool morphed = GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed;
    if (morphed || resetBeam || mChargeAnimStarted) {
      PlayAnim(SamusGun::kGAT_BasePosition, false);
    }
    if (morphed || resetBeam) {
      mCurrentBeam->EnableSecondaryFx(mgr, CGunWeaponMP1::kSFT_None, PlayerScene(mgr));
    }
    if ((mStateFlags & 2) == 0 || mChargeState != CPlayerStateMP1::kCS_Normal) {
      if ((mStateFlags & 8) == 0) {
        mStateFlags = (mStateFlags & ~0x17) | 1;
      }
      mComboAmmoIdx = 0;
      mMissileMode = kMM_Inactive;
    }
  }
  mCurrentAuxBeam = mCurrentBeamId;
  mChargePhase = kCP_NotCharging;
  mChargeState = CPlayerStateMP1::kCS_Normal;
  x64_ = 0.f;
  mRapidFireStep = 0;
  x74_ = 0.f;
  mComboXferTimer = 0.f;
  mComboFiring = false;
  mChargeAnimStarted = false;
  mCanShowAuxMuzzleEffect = true;
}

void CPlayerGunMP1::HandlePhazonChange(CStateManager& mgr, CEntityMP1& entity) {
  switch (mPhazonBeamState) {
  case kPBS_Inactive:
    PhazonColorRamp(true);
    mNextState = kNS_EnterPhazonBeam;
    break;
  case kPBS_Active:
    if (mCanFirePhazon) {
      return;
    }
    PhazonColorRamp(true);
    mNextState = kNS_ExitPhazonBeam;
    if (mPhazonBeam.get() != nullptr) {
      mPhazonBeam->StartWipe();
    }
    break;
  default:
    return;
  }
  ResetBeamParams(mgr, entity, *GameLogicMP1(mgr).GetPlayerState(), true);
  mStateFlags = 8;
  PlayAnim(SamusGun::kGAT_FromBeam, false);
  if (mInFreeLook) {
    mRequestReturnToDefault = true;
    mGrappleArm->EnterIdle(mgr, entity);
  }
  SwitchToRecoil(mgr, false);
}

void CPlayerGunMP1::ResetCharged(float dt, CStateManager& mgr) {
  if (mComboFiring) {
    return;
  }
  if (mChargePhase >= kCP_FxGrowing || (mChargePhase == kCP_AnimAndSfx && mChargeAnimStarted)) {
    mCanShowAuxMuzzleEffect = false;
    FirePrimary(dt, mgr);
    mCoolingCharge = true;
    SwitchToRecoil(mgr, true);
  } else if (mChargePhase != kCP_NotCharging) {
    mCurrentAuxBeam = mCurrentBeamId;
    mCanShowAuxMuzzleEffect = true;
    mChargePhase = kCP_ChargeDone;
  }
  StopChargeSound(mgr);
}

void CPlayerGunMP1::FirePrimary(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPlayerMP1& player = *logic.GetPlayer();
  if (!InGunMode() || logic.GetCameraManager()->IsInCinematicCamera()) {
    return;
  }
  mChargeEffectVisible = (mPhazonBeamActive || mCurrentBeamId == CPlayerStateMP1::kBI_Plasma)
                     ? mChargePhase != kCP_NotCharging
                     : true;
  ++mRapidFireShots;
  const bool homing = mCurrentBeam->GetVelocityInfo().GetTargetHoming(mChargeState);
  const CFinalInput& input = mgr.GetFinalInput();
  const bool noOrbitAssist = mgr.GetCommandFrame().GetDigitalHeldInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::ECommand(0x4a)), input,
      CCommandFrame::kFM_Unfiltered);
  const bool noFreeAssist = mgr.GetCommandFrame().GetDigitalHeldInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::ECommand(0x4b)), input,
      CCommandFrame::kFM_Unfiltered);
  const bool orbiting = player.GetOrbitState() != CPlayerMP1::kOS_NoOrbit;
  const bool assist = player.GetAimTarget() != kInvalidUniqueId && (orbiting ? !noOrbitAssist : !noFreeAssist);
  CTransform4f xf = mPointBlankWorldSurface && assist ? mElbowWorldXf : GetGunWorldTransform() * mBeamLocalXf;
  AdjustFiringTransformForPenetration(mgr, xf);
  if (assist) {
    if (player.IsAimingAtProjectile()) {
      xf = CTransform4f::LookAt(xf.GetTranslation(), player.GetAssistedTargetAim(), CVector3f::skUpVector, 1.9073486e-06f);
    } else if (orbiting && player.GetAimTarget() != kInvalidUniqueId) {
      xf = CTransform4f::LookAt(xf.GetTranslation(), player.GetTargetAimPosition(), CVector3f::skUpVector, 1.9073486e-06f);
    } else if (!mPointBlankWorldSurface && mGunStrikeCoolTimer <= 0.f) {
      const CVector3f pos = xf.GetTranslation();
      xf = mAssistAimXf;
      xf.SetTranslation(pos);
    }
  } else {
    xf = CTransform4f::LookAt(xf.GetTranslation(), player.GetAimingCursor().GetCursorInWorld(), CVector3f::skUpVector, 1.9073486e-06f);
  }
  xf.AddTranslation(logic.GetCameraManager()->GetGlobalCameraTranslation(mgr));
  mMuzzleEffectVisTimer = 0.0625f;
  const float charge = GetChargePercentage();
  const float scale = CalculateWeaponFXScale(charge);
  mCurrentBeam->Fire(dt, mUnderwater, charge * 0.9f + 0.1f, scale, mChargeState, xf, mgr, *logic.GetPlayer(),
                     homing ? GetHomingTargetId(mgr) : kInvalidUniqueId, 0.f);
  logic.InformListeners(mGunWorldXf.GetTranslation(), EListenNoiseType(0));
  GenerateUnderWaterBubbles(mgr);
}

void CPlayerGunMP1::ActivateCombo(CStateManager& mgr) {
  if (mComboFiring) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerStateMP1& state = *logic.GetPlayerState();
  if (state.GetItemAmount(mItemArr[mComboAmmoIdx]) < state.GetComboMinimumFuelAmount()) {
    NGunUtilsMP1::PlaySfx(NMP1AudioSounds::SFXsam_b_malfxn_00_oneshot, mUnderwater, false, 0x4a);
    return;
  }
  if (mCurrentBeamId == CPlayerStateMP1::kBI_Plasma && mUnderwater) {
    return;
  }
  mComboFiring = true;
  if (mCurrentBeam->XferEffect().TryToCache()) {
    CPlayerMP1& player = *logic.GetPlayer();
    CGameArea& area = *player.GetOwnerGOC()->EntityGOC()->GetArea();
    mComboXferGen = rstl::auto_ptr< CParticleGen >(NParticleUtilsMP1::elementgen_build(
        area.GetSceneProxy(), mCurrentBeam->XferEffect(),
        NParticleUtilsMP1::build_params(mgr, *player.GetOwnerGOC()->EntityGOC()->GetArea(), "PlayerGunMP1",
                                        player.GetParticleData())));
    NParticleUtilsMP1::elementgen_set_global_scale(static_cast< CElementGen& >(*mComboXferGen),
                                                   kGunScaleVector);
  }
  mCurrentBeam->EnableCharge(true);
  StopChargeSound(mgr);
  NGunUtilsMP1::PlaySfx(NMP1AudioSounds::SFXsam_a_combochg_00_oneshot, mUnderwater, false, 0x4a);
  mChargePhase = kCP_ComboXfer;
}

void CPlayerGunMP1::FireSecondary(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPlayerStateMP1& state = *logic.PlayerState();
  if (logic.GetCameraManager()->IsInCinematicCamera() ||
      state.GetTransitioningVisor() == CPlayerStateMP1::kPV_Scan ||
      state.GetCurrentVisor() == CPlayerStateMP1::kPV_Scan) {
    return;
  }
  if (mInPhazonBeam || mComboAmmoIdx == 0 || !state.HasPowerUp(mItemArr[mComboAmmoIdx]) || (mStateFlags & 4) == 0) {
    NGunUtilsMP1::PlaySfx(NMP1AudioSounds::SFXsam_b_malfxn_00_oneshot, mUnderwater, false, 0x4a);
    return;
  }
  bool fire = false;
  if (mComboAmmoIdx == 1) {
    mRemainingMissiles = state.GetItemAmount(CPlayerStateMP1::kIT_Missiles);
    if (logic.GetWeaponIdCount(mPlayerId, kWT_Missile) < 8) {
      if (mRemainingMissiles == 0) {
        mRemainingMissiles = -1;
        NGunUtilsMP1::PlaySfx(*kEmptySounds[mComboAmmoIdx], mUnderwater, false, 0x4a);
        return;
      }
      state.DecrPickUp(CPlayerStateMP1::kIT_Missiles, mComboFiring ? state.GetComboMinimumFuelAmount() : 1);
      fire = true;
    }
    mRemainingMissiles = int(mRemainingMissiles) > 5 ? 5 : mRemainingMissiles - 1;
  }
  if (!fire) {
    NGunUtilsMP1::PlaySfx(*kEmptySounds[mComboAmmoIdx], mUnderwater, false, 0x4a);
    return;
  }
  TUniqueId target = GetHomingTargetId(mgr);
  if (mComboFiring && target == kInvalidUniqueId && mCurrentBeamId == CPlayerStateMP1::kBI_Wave) {
    target = logic.GetPlayer()->GetAimTarget();
  }
  CTransform4f xf = mPointBlankWorldSurface ? mElbowWorldXf : GetGunWorldTransform() * mBeamLocalXf;
  CPlayerMP1& player = *logic.GetPlayer();
  xf = CTransform4f::LookAt(xf.GetTranslation(), player.GetAimingCursor().GetCursorInWorld(), CVector3f::skUpVector, 1.9073486e-06f);
  xf.AddTranslation(logic.GetCameraManager()->GetGlobalCameraTranslation(mgr));
  mAuxWeapon->Fire(dt, mUnderwater, mCurrentBeamId, mChargeState, xf, mgr, player, mCurrentBeam->GetType(),
                   player.GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), player.GetParticleData(), target);
  logic.InformListeners(mGunWorldXf.GetTranslation(), EListenNoiseType(0));
  GenerateUnderWaterBubbles(mgr);
  mMissileExitTimer = 7.f;
  if (!mComboFiring) {
    PlayAnim(SamusGun::kGAT_MissileShoot, false);
    mNextState = int(mRemainingMissiles) > 0 ? kNS_MissileReload : kNS_MissileShotDone;
    mStateFlags &= ~4;
  }
}

void CPlayerGunMP1::ResetNormal(CStateManager& mgr) {
  Reset(mgr, false);
  mReadyForShot = false;
}

void CPlayerGunMP1::Reset(CStateManager& mgr, bool b) {
  mCurrentBeam->Reset(mgr);
  mCoolingCharge = false;
  mChargeEffectVisible = false;
  x785_3_ = false;
  mChargeCooldownTimer = 0.f;
  if ((mStateFlags & 0x10) != 0) {
    mStateFlags &= ~7;
  } else if ((mStateFlags & 2) == 0 && !b) {
    if ((mStateFlags & 8) == 0) {
      mStateFlags = (mStateFlags & ~0x17) | 1;
    }
    mComboAmmoIdx = 0;
    mMissileMode = kMM_Inactive;
  }
}

void CPlayerGunMP1::SwitchToRecoil(CStateManager& mgr, bool b) {
  if (b) {
    mChargePhase = kCP_ChargeCooldown;
    mCurrentBeam->EnableSecondaryFx(mgr, CGunWeaponMP1::kSFT_CancelCharge, PlayerScene(mgr));
  } else {
    mCurrentBeam->EnableSecondaryFx(mgr, CGunWeaponMP1::kSFT_None, PlayerScene(mgr));
  }
  mChargeCooldownTimer = 0.f;
  mCharging = false;
  mCurrentBeam->ActivateCharge(mgr, false, false);
}

void CPlayerGunMP1::StopChargeSound(CStateManager& mgr) {
  if (mChargeSfx.IsValid()) {
    mChargeSfx.Stop();
    mChargeSfx.SetNull();
  }
  if (x770_.IsValid()) {
    mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::ERumbleEventType(1), x770_, 1.f);
    x770_ = CDataEnumValue::Invalid();
  }
}

void CPlayerGunMP1::AdjustFiringTransformForPenetration(const CStateManager& mgr, CTransform4f& xf) const {
  if (!mPenetrating) {
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CVector3f target = logic.GetPlayer()->GetAimingCursor().GetCursorInWorldForGun();
  const CVector3f eye = logic.GetCameraManager()->GetCurrentCamera(mgr).GetTranslation();
  CVector3f dir = target - eye;
  dir.Normalize();
  TUniqueId id = kInvalidUniqueId;
  const rstl::reserved_vector< TUniqueId, 1024 > nearList;
  const CRayCastResultMP1 result = logic.RayWorldIntersection(id, eye, dir, 3.f, skCharacterCollisionFilter, nearList);
  if (result.IsValid()) {
    target = result.GetPoint();
  }
  xf = CTransform4f::LookAt(xf.GetTranslation() - xf.GetColumn(2) * 3.f, target, CVector3f::skUpVector, 1.9073486e-06f);
}

float CPlayerGunMP1::CalculateWeaponFXScale(float t) const {
  static const float kScales[4] = {0.2f, 0.75f, 0.2f, 0.2f};
  const float start = uint(mCurrentBeamId) < 4 ? kScales[mCurrentBeamId] : 1.f;
  const float end = uint(mCurrentBeamId) < 4 ? 1.85f : 1.f;
  return start + (end - start) * t;
}

void CPlayerGunMP1::GenerateUnderWaterBubbles(CStateManager& mgr) {
  if (mUnderWaterBubbles.get() == nullptr) {
    return;
  }
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (player.ShouldGenerateUnderWaterBubbles(mgr)) {
    mUnderWaterBubbles->Start(*player.GetOwnerGOC()->EntityGOC(), mgr, NScriptEffect::EStartBehavior(1),
                              player.GetParticleData(), 2);
    const CTransform4f xf = GetGunWorldTransform() * mBeamLocalXf;
    mUnderWaterBubbles->SetupTransforms(CTransform4f::Translate(xf.GetTranslation() + xf.GetColumn(2) * 0.55f));
    mUnderWaterBubblesTimer = 0.25f;
  }
}

void CPlayerGunMP1::UpdateUnderWaterBubbles(CStateManager& mgr, float dt) {
  if (mUnderWaterBubbles.get() == nullptr) {
    return;
  }
  const bool generate = GameLogicMP1(mgr).GetPlayer()->ShouldGenerateUnderWaterBubbles(mgr);
  mUnderWaterBubblesTimer = CMath::FastMax(0.f, mUnderWaterBubblesTimer - dt);
  if (!generate || mUnderWaterBubblesTimer <= 0.f) {
    mUnderWaterBubbles->Stop(NScriptEffect::EStopBehavior(0));
  }
  mUnderWaterBubbles->UpdateEffects(mgr, dt);
}

void CPlayerGunMP1::EnableChargeFx(CPlayerStateMP1::EChargeStage stage, CStateManager& mgr, CEntityMP1& entity) {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  CGameArea& area = *player.GetOwnerGOC()->EntityGOC()->GetArea();
  mCurrentBeam->ActivateCharge(mgr, true, false);
  mCurrentBeam->EnableSecondaryFx(mgr, CGunWeaponMP1::kSFT_Charge, area.GetSceneProxy());
  StopContinuousBeam(mgr, entity, false);
  CreateGunLight(mgr);
  if (mCurrentBeamId == CPlayerStateMP1::kBI_Power || mCurrentBeamId == CPlayerStateMP1::kBI_Plasma) {
    mChargeEffectVisible = true;
  }
  mStateFlags |= 7;
  mComboAmmoIdx = 1;
  mNextState = kNS_StatusQuo;
  mCanShowAuxMuzzleEffect = true;
  if (mAuxMuzzleEffects[mCurrentAuxBeam].valid()) {
    mAuxMuzzleGenerators[mCurrentAuxBeam] = rstl::auto_ptr< CParticleGen >(NParticleUtilsMP1::elementgen_build(
        *mAuxMuzzleEffects[mCurrentAuxBeam], area.GetSceneProxy(),
        NParticleUtilsMP1::build_params(mgr, *player.GetOwnerGOC()->EntityGOC()->GetArea(), "PlayerGunMP1",
                                        player.GetParticleData())));
    if (mAuxMuzzleGenerators[mCurrentAuxBeam].get() != nullptr) {
      mAuxMuzzleGenerators[mCurrentAuxBeam]->SetParticleEmission(true, CParticleGen::kR_Yes);
    }
  }
}

void CPlayerGunMP1::SetGunLightActive(bool active, CStateManager& mgr) {}

void CPlayerGunMP1::StopContinuousBeam(CStateManager& mgr, CEntityMP1& entity, bool b) {
  if ((mStateFlags & 0x10) != 0) {
    ReturnArmAndGunToDefault(mgr, entity, false);
    mAuxWeapon->StopComboFx(mgr, b);
    if (mCurrentBeamId == CPlayerStateMP1::kBI_Wave || mCurrentBeamId == CPlayerStateMP1::kBI_Plasma ||
        (mCurrentBeamId == CPlayerStateMP1::kBI_Power && mPhazonBeamActive)) {
      mCurrentBeam->EnableSecondaryFx(mgr, b ? CGunWeaponMP1::kSFT_None : CGunWeaponMP1::kSFT_CancelCharge,
                                      PlayerScene(mgr));
    }
  } else if (mPhazonBeamActive) {
    CPhazonBeamMP1* const beam = static_cast< CPhazonBeamMP1* >(mCurrentBeam);
    if (beam->IsFiring(mgr)) {
      beam->StopBeam(mgr, b);
    }
  } else if (mCurrentBeamId == CPlayerStateMP1::kBI_Plasma) {
    CPlasmaBeamMP1* const beam = static_cast< CPlasmaBeamMP1* >(mCurrentBeam);
    if (beam->IsFiring(mgr)) {
      beam->StopBeam(mgr, b);
    }
  }
}

void CPlayerGunMP1::CreateGunLight(CStateManager& mgr) {
  if (mCurrentBeam == nullptr) {
    return;
  }
  const CParticleVariablesDescription* const description =
      mCurrentBeam->GetChargeMuzzleFx()->mParticleVariables.GetDescription();
  if (description == nullptr) {
    return;
  }
  mGunLightColor = description->GetColorHandle(skGunLightColorVariable);
  if (const CColor4f16* const color = description->GetDefaultColor(mGunLightColor)) {
    x79c_ = CColor4f(color->GetRed(), color->GetGreen(), color->GetBlue(), color->GetAlpha());
  }
}

void CPlayerGunMP1::DeleteGunLight(CStateManager& mgr) {}

void CPlayerGunMP1::SetAimMode(EAimMode mode) {
  mAimMode = mode;
  x3a0_ = kVerticalAngleTable[mode] * 0.017453292f;
  x3a4_ = kHorizontalAngleTable[mode] * 0.017453292f;
  x3a8_ = kVerticalVarianceTable[mode] * 0.017453292f;
}

CPlayerStateMP1::EBeamId CPlayerGunMP1::GetNextBeamId(const CPlayerStateMP1& playerState, int beam,
                                                      EWeaponChangeDir dir) {
  int next = beam;
  bool has;
  if (dir == EWeaponChangeDir(1)) {
    do {
      next = next < 3 ? next + 1 : 0;
      has = playerState.HasPowerUp(mBeamArr[next]);
    } while (next != beam && next != 1 && !has);
  } else {
    do {
      next = next > 0 ? next - 1 : 3;
      has = playerState.HasPowerUp(mBeamArr[next]);
    } while (next != beam && next != 1 && !has);
  }
  return CPlayerStateMP1::EBeamId(next);
}

void CPlayerGunMP1::ResetBeamParams(CStateManager& mgr, CEntityMP1& entity, const CPlayerStateMP1& playerState,
                                    bool playSelectionSfx) {
  StopContinuousBeam(mgr, entity, true);
  if (((mStateFlags & 1) != 0 && uint(mCurrentBeamId) < 4 && kBeamTimings[mCurrentBeamId]->mMaxRapidFireShots > 0) ||
      playerState.ItemEnabled(CPlayerStateMP1::kIT_ChargeBeam)) {
    ResetCharge(mgr, false);
  }
  CAnimDataMP1& animData = *mRightHandModel.AnimationData();
  const CPASAnimParmData parms(0x9af442ab, CPASAnimParm::FromEnum(mNextBeamId));
  animData.SetAnimation(CAnimPlaybackParmsMP1(animData.FindFirstPASAnimation(parms, 100.f).second,
                                              CAnimPlaybackParmsMP1::kL_Default, false));
  Reset(mgr, false);
  if (playSelectionSfx) {
    NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXsam_b_wpnswitch_00_oneshot, *entity.GetOwnerGOC(), 0x7f,
                                          0x40, true, 0xff, false, 0);
  }
  mCurrentAuxBeam = mCurrentBeamId;
  mLastFireButtonStates &= ~1;
  mCanShowAuxMuzzleEffect = true;
}

void CPlayerGunMP1::MorphToPhazon(bool intoPhazon, CStateManager& mgr, const CPlayerStateMP1& playerState,
                                  CEntityMP1& entity) {
  if (mPhazonBeamActive == intoPhazon) {
    return;
  }
  mSelectableBeams[mCurrentBeamId]->Unload(mgr, PlayerScene(mgr));
  mSelectableBeams[mCurrentBeamId] = intoPhazon ? mPhazonBeam.get() : mNextBeam;
  ResetBeamParams(mgr, entity, playerState, false);
  SetPrimaryWeapon(mSelectableBeams[mCurrentBeamId]);
  mPhazonBeamActive = intoPhazon;
  ActivatePhazonMessage(intoPhazon);
  mPhazonBeamStateChanged.Send(mgr, intoPhazon);
  mCurrentBeam->SetRainSplashGenerator(mRainSplashGenerator.get());
  mCurrentBeam->EnableFx(true);
  mCurrentBeam->SetX610_4(false);
  PlayAnim(SamusGun::kGAT_ToBeam, false);
  if (mInFreeLook) {
    EnterFreeLook(mgr, entity);
  } else if (mRequestReturnToDefault) {
    ReturnArmAndGunToDefault(mgr, entity, false);
  }
  mRequestReturnToDefault = false;
}

void CPlayerGunMP1::SetPrimaryWeapon(CGunWeaponMP1* weapon) {
  mCurrentBeam = weapon;
  mUserEventConnection.reset();
}

void CPlayerGunMP1::ActivatePhazonMessage(bool active) {
  CSamusHudMP1::DisplayHudMemo(CStringTableMPT::GetString("[0552A456]_HyperMode"), "[0552A456]_HyperMode",
                               CHUDMemoParmsMP1(5.f, true, !active, false));
  if (active) {
    if (!mPhazonBeamSfx.IsValid()) {
      mPhazonBeamSfx = NGunUtilsMP1::PlaySfx(NMP1AudioSounds::SFXsam_a_phazup_lp_00_looped, mUnderwater, true, 0x4a);
    }
  } else if (mPhazonBeamSfx.IsValid()) {
    mPhazonBeamSfx.Stop();
    mPhazonBeamSfx.SetNull();
  }
}

void CPlayerGunMP1::EnterFreeLook(CStateManager& mgr, CEntityMP1& entity) {
  if (!mRequestReturnToDefault) {
    mGunMotion->PlayPasAnim(SamusGun::kAS_FreeLook, mgr, entity, 0.f, false);
  }
  const int setId = mGunMotion->GetFreeLookSetId();
  mGrappleArm->EnterFreeLook(mInPhazonBeam ? CPlayerStateMP1::kBI_Phazon : mCurrentBeamId, setId, mgr, entity);
  x774_ = 0.5f;
}

void CPlayerGunMP1::HandleBeamChange(const CFinalInput& input, CStateManager& mgr, CEntityMP1& entity) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPlayerMP1& player = *logic.GetPlayer();
  const CPlayerStateMP1& state = *logic.GetPlayerState();
  if (state.GetCurrentVisor() == CPlayerStateMP1::kPV_Scan) {
    return;
  }
  int beam = -1;
  if (NSharedPlayerControls::GetBeamSelectCommandPressed(mgr, NControlCommands::kC_NextBeam, player.GetX115c(),
                                                         player.GetX115d())) {
    const uint current = state.GetCurrentBeam();
    for (uint i = 1; i <= 4; ++i) {
      const SBeamSelect& select = kBeamSelects[(current + i) & 3];
      if (state.HasPowerUp(select.mItem)) {
        beam = select.mBeam;
        break;
      }
    }
  } else {
    for (int i = 0; i < 4; ++i) {
      if (state.HasPowerUp(kBeamSelects[i].mItem) &&
          NSharedPlayerControls::GetBeamSelectCommandPressed(mgr, kBeamSelects[i].mCommand, player.GetX115c(),
                                                             player.GetX115d())) {
        beam = kBeamSelects[i].mBeam;
      }
    }
  }
  if (beam == -1) {
    return;
  }
  x785_2_ = true;
  if (mCurrentBeamId == beam || !state.HasPowerUp(mBeamArr[beam])) {
    return;
  }
  mStateFlags = (mStateFlags & 0x10) | 8;
  mNextBeamId = CPlayerStateMP1::EBeamId(beam);
  PlayAnim(SamusGun::kGAT_FromBeam, false);
  if (mInFreeLook || mAuxWeapon->IsComboFxFiring(mgr) || mComboFiring) {
    mRequestReturnToDefault = true;
    mGrappleArm->EnterIdle(mgr, entity);
  }
  mCurrentBeam->EnableSecondaryFx(mgr, CGunWeaponMP1::kSFT_None,
                                  player.GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy());
  mNextState = kNS_ChangeWeapon;
  mInvalidSfx.SetNull();
}

void CPlayerGunMP1::PhazonColorRamp(bool in) {
  mPhazonMorphT = in ? 0.f : 1.f;
  mPhazonBeamMorphing = true;
  mIntoPhazonBeam = in;
}

float CPlayerGunMP1::GetBeamVelocity() const {
  return mCurrentBeam->IsLoaded() ? mCurrentBeam->GetVelocityInfo().GetVelocity(mChargeState).GetZ() : 10.f;
}

float CPlayerGunMP1::GetBombFuseTime() const { return mBombFuseTime; }

void CPlayerGunMP1::ResetIdle(CStateManager& mgr, CEntityMP1& entity) {
  const CFidgetMP1::EState state = mFidget.GetState();
  mGunMotionSpeedMult = 1.f;
  mCameraBob.SetState(CPlayerCameraBobMP1::ECameraBobState(4), mgr, entity);
  if (state != CFidgetMP1::kS_NoFidget) {
    if (state == CFidgetMP1::kS_Loading) {
      UnLoadFidget();
    }
    ReturnArmAndGunToDefault(mgr, entity, true);
  }
  mFidget.ResetAll();
  ReturnToRestPose();
  if (mIdleState != kIS_NotIdle) {
    mIdleState = kIS_NotIdle;
  }
  if (!mGrappleArm->GetActive()) {
    mAnimPlaying = false;
  }
}

void CPlayerGunMP1::UnLoadFidget() {
  if ((mFidgetAnimBits & 1) != 0) {
    mGunMotion->GunController().Fidget().UnLoadAnim();
  }
  if ((mFidgetAnimBits & 2) != 0) {
    mCurrentBeam->UnLoadFidget();
  }
  if ((mFidgetAnimBits & 4) != 0 && mGrappleArm->GunController() != nullptr) {
    mGrappleArm->GunController()->Fidget().UnLoadAnim();
  }
  mFidgetAnimBits = 0;
}

void CPlayerGunMP1::ReturnToRestPose() {
  if (mInRestPose) {
    return;
  }
  if ((mStateFlags & 1) != 0) {
    PlayAnim(SamusGun::kGAT_BasePosition, false);
  } else if ((mStateFlags & 4) != 0) {
    PlayAnim(SamusGun::kGAT_ToMissile, false);
  }
  mInRestPose = true;
}

void CPlayerGunMP1::AsyncLoadFidget(CStateManager& mgr) {
  const CFidgetMP1::EState state = mFidget.GetState();
  const SamusGun::EFidgetType type = mFidget.GetType();
  const int animSet = mFidget.GetAnimSet();
  SetFidgetAnimBits(animSet, state == CFidgetMP1::kS_HolsterBeam);
  if ((mFidgetAnimBits & 1) != 0) {
    mGunMotion->GunController().LoadFidgetAnimAsync(mgr, type, mCurrentBeamId, animSet);
  }
  if ((mFidgetAnimBits & 2) != 0) {
    mCurrentBeam->AsyncLoadFidget(mgr, state == CFidgetMP1::kS_HolsterBeam ? SamusGun::kFT_Minor : type, animSet);
    mInRestPose = false;
  }
  if ((mFidgetAnimBits & 4) != 0 && mGrappleArm->GunController() != nullptr) {
    mGrappleArm->GunController()->LoadFidgetAnimAsync(
        mgr, type, type != SamusGun::kFT_Minor ? mCurrentBeamId : CPlayerStateMP1::kBI_Power, animSet);
  }
}

bool CPlayerGunMP1::IsFidgetLoaded() {
  int loaded = 0;
  if ((mFidgetAnimBits & 1) != 0 && mGunMotion->GunController().Fidget().IsAnimLoaded()) {
    loaded |= 1;
  }
  if ((mFidgetAnimBits & 2) != 0 && mCurrentBeam->IsFidgetLoaded()) {
    loaded |= 2;
  }
  if ((mFidgetAnimBits & 4) != 0 && mGrappleArm->GunController() != nullptr &&
      mGrappleArm->GunController()->Fidget().IsAnimLoaded()) {
    loaded |= 4;
  }
  return loaded == mFidgetAnimBits;
}

void CPlayerGunMP1::EnterFidget(CStateManager& mgr, CEntityMP1& entity) {
  const SamusGun::EFidgetType type = mFidget.GetType();
  const int animSet = mFidget.GetAnimSet();
  if ((mFidgetAnimBits & 1) != 0) {
    mGunMotion->EnterFidget(mgr, type, animSet, entity);
    mGunMotionFidgeting = true;
  } else {
    mGunMotionFidgeting = false;
  }
  if ((mFidgetAnimBits & 2) != 0) {
    mCurrentBeam->EnterFidget(mgr, entity, type, animSet);
  }
  if ((mFidgetAnimBits & 4) != 0) {
    mGrappleArm->EnterFidget(mgr, type, type != SamusGun::kFT_Minor ? mCurrentBeamId : CPlayerStateMP1::kBI_Power,
                             animSet, entity);
  }
  UnLoadFidget();
  mFidget.DoneLoading();
}

void CPlayerGunMP1::TakeDamage(float damage, const CVector3f& location, CStateManager& mgr) {
  mDamageAmt = damage;
  mDamageLocation = location;
}

void CPlayerGunMP1::ReactToDamage(bool bigStrike, bool notFromMetroid, CStateManager& mgr, CEntityMP1& entity) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  float angle = 0.f;
  bool struck = bigStrike;
  if (mDamageAmt >= 10.f && !bigStrike && (mStateFlags & 0x10) == 0 && !mComboFiring &&
      mGunStrikeDelayTimer <= 0.f) {
    mGunStrikeDelayTimer = 20.f;
    mGunStrikeCoolTimer = 0.75f;
    if (mMorph.GetGunState() == CGunMorph::kGS_OutWipeDone) {
      const CVector3f local = logic.GetPlayer()->GetTransform().TransposeRotate(mDamageLocation);
      angle = CRelAngle::FromRadians(atan2f(local.GetZ(), -local.GetX())).AsRadians();
      angle = angle - int(angle * 0.15915494f) * 6.2831855f;
      if (angle < 0.f) {
        angle += 6.2831855f;
      }
      angle *= 57.295776f;
      struck = true;
    }
  }
  if (struck && logic.GetPlayerState()->GetCurrentVisor() != CPlayerStateMP1::kPV_Scan) {
    mGunMotion->PlayPasAnim(SamusGun::kAS_Struck, mgr, entity, angle, bigStrike);
    if (mInFreeLook || (bigStrike && notFromMetroid)) {
      mGrappleArm->EnterStruck(mgr, entity, angle, bigStrike, !mInFreeLook);
    }
  }
  mDamageAmt = 0.f;
  mDamageLocation = CVector3f(0.f, 0.f, 0.f);
}

void CPlayerGunMP1::SetFidgetAnimBits(int animSet, bool beamOnly) {
  mFidgetAnimBits = 0;
  if (beamOnly) {
    mFidgetAnimBits = 2;
    return;
  }
  switch (mFidget.GetType()) {
  case SamusGun::kFT_Minor:
    mFidgetAnimBits = animSet != 1 ? 1 : 5;
    break;
  case SamusGun::kFT_Major:
    mFidgetAnimBits = 6;
    break;
  default:
    break;
  }
}

void CPlayerGunMP1::AsyncLoadSuit(CStateManager& mgr) {
  mGrappleArm->AsyncLoadSuit(mgr);
  mCurrentBeam->LockSuitArm();
}

void CPlayerGunMP1::SetTransform(const CTransform4f& xf) { mXf = xf; }

void CPlayerGunMP1::UpdateLeftArmTransform(const CModelDataMP1& mData, const CStateManager& mgr) {
  const CVector3f offset(0.9f, 0.4f, -0.4f);
  CTransform4f& auxXf = mGrappleArm->AuxTransform();
  if (mAnimPlaying) {
    auxXf = CTransform4f::skIdentity;
  } else {
    GetLctrWithShake(auxXf, mData, rstl::string_l("elbow"), true, false);
  }
  auxXf.SetTranslation(auxXf * offset);

  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const int gunState = mGrappleArm->GunController()->GetGunState();
  if (gunState == 6 || gunState == 7) {
    mGrappleArm->SetTransform(mXf);
  } else {
    const float bob = CMath::FastMin(1.f, x774_ / 0.1f);
    CTransform4f xf = mXf;
    if (mNoGunBob) {
      xf = CTransform4f::Translate(CVector3f::skUpVector * 0.02f * bob) * mGunWorldXf;
    }
    const CVector3f forward = mXf.GetColumn(2);
    const CVector3f toCursor =
        (player.GetAimingCursor().GetCursorInWorldForGun() - xf.GetTranslation()).AsNormalizedOrZero();
    const CVector3f look = toCursor * x780_ + forward * (1.f - x780_);
    mGrappleArm->SetTransform(CTransform4f::LookAt(xf.GetTranslation(), look + xf.GetTranslation(),
                                                   CVector3f::skUpVector, 1.9073486e-06f));
  }
  mXf = CTransform4f::LookAt(mXf.GetTranslation(), player.GetAimingCursor().GetCursorInWorldForGun(),
                             CVector3f::skUpVector, 1.9073486e-06f);
}

void CPlayerGunMP1::ProcessChargeState(int releasedStates, int pressedStates, CStateManager& mgr, float dt) {
  if ((releasedStates & 1) != 0) {
    ResetCharged(dt, mgr);
    return;
  }
  if ((pressedStates & 1) != 0) {
    if (mChargePhase == kCP_NotCharging && mChargeCooldownTimer == 0.f && mReadyForShot) {
      FirePrimary(dt, mgr);
      mChargePhase = kCP_ChargeRequested;
    }
    return;
  }
  const CPlayerStateMP1& state = *GameLogicMP1(mgr).GetPlayerState();
  const bool hasMissiles = state.HasPowerUp(CPlayerStateMP1::kIT_Missiles);
  if ((pressedStates & 2) == 0 || !hasMissiles) {
    return;
  }
  if (mChargePhase >= kCP_FxGrown) {
    if (state.HasPowerUp(mComboArr[mCurrentBeamId])) {
      ActivateCombo(mgr);
    }
  } else if (mChargePhase == kCP_NotCharging) {
    FireSecondary(dt, mgr);
  }
}

void CPlayerGunMP1::ProcessNormalState(int releasedStates, int pressedStates, CStateManager& mgr, float dt) {
  if ((releasedStates & 1) != 0) {
    ResetNormal(mgr);
  } else if ((pressedStates & 1) != 0 && mChargeCooldownTimer == 0.f && mReadyForShot) {
    FirePrimary(dt, mgr);
  } else if ((pressedStates & 2) != 0) {
    FireSecondary(dt, mgr);
  }
}

void CPlayerGunMP1::DropBomb(EBWeapon weapon, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (weapon) {
  case kBW_Bomb: {
    if (mChargePhase != kCP_NotCharging) {
      mChargePhase = kCP_ChargeDone;
      break;
    }
    if (mBombCount <= 0) {
      break;
    }
    CPlayerMP1& player = *logic.GetPlayer();
    const float ballHalfExtent = gpTweakPlayer->GetPlayerBallHalfExtent();
    uint attributes = 0x100;
    if ((player.GetPlayerMovementState() == NPlayer::EPlayerMovementState(2) ||
         player.GetPlayerMovementState() == NPlayer::EPlayerMovementState(4)) &&
        player.GetMorphBall()->GetSpiderBallState() != CMorphBallMP1::kSBS_Active) {
      attributes = 0x40100;
    }
    const TUniqueId id = CBombMP1GOC::CreateBombGameObject(
        true, mgr, mBombEffects[0][0], mBombEffects[0][1], mBombEffects[0][2], mPlayerId,
        player.GetOwnerGOC()->EntityGOC()->GetAreaId(), mBombFuseTime,
        CTransform4f::Translate(logic.GetPlayer()->GetTransform().GetTranslation() +
                                CVector3f(0.f, ballHalfExtent, 0.f)),
        gpTweakPlayerGun->GetBombInfo(), attributes);
    if (mBombCount == 3) {
      mBombTime = mBombDropDelayTime;
    }
    --mBombCount;
    if (CEntityMP1* const entity = logic.ObjectById(logic.GetPlayer()->GetRidingPlatform())) {
      if (CScriptPlatformMP1* const platform = TCastToPtr< CScriptPlatformMP1 >(entity)) {
        platform->AddSlave(id, mgr);
      }
    }
    break;
  }
  case kBW_PowerBomb:
    logic.PlayerState()->DecrPickUp(CPlayerStateMP1::kIT_PowerBombs, 1);
    mPowerBomb = DropPowerBomb(mgr);
    if (const CEntityMP1* const bomb = logic.ObjectById(mPowerBomb)) {
      if (CEntityMP1* const entity = logic.ObjectById(logic.GetPlayer()->GetRidingPlatform())) {
        if (CScriptPlatformMP1* const platform = TCastToPtr< CScriptPlatformMP1 >(entity)) {
          platform->AddSlave(mPowerBomb, mgr);
          platform->AddSlave(static_cast< const CPowerBombMP1* >(bomb)->GetExplosionId(), mgr);
        }
      }
    }
    break;
  default:
    break;
  }
}

TUniqueId CPlayerGunMP1::DropPowerBomb(CStateManager& mgr) const {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CDamageInfoMP1 damage = player.GetDeathTime() <= 0.f
                                    ? gpTweakPlayerGun->GetPowerBombInfo()
                                    : CDamageInfoMP1(CWeaponModeMP1(kWT_PowerBomb), 0.f, 0.f, 0.f, CObjectId::Invalid(),
                                                     1.f, CDataEnumValue::Invalid(), false);
  const CColor4f color = gpTweakPlayerGun->GetPowerBombColor();
  const CObjectId sound = gpTweakPlayerGun->GetXe4();
  const float ballHalfExtent = gpTweakPlayer->GetPlayerBallHalfExtent();
  const CTransform4f xf =
      CTransform4f::Translate(player.GetTransform().GetTranslation() + CVector3f(-0.f, ballHalfExtent, 0.f));
  const TUniqueId id = CPowerBombMP1GOC::CreatePowerBombGameObject(
      true, mgr, mBombEffects[1][0], mBombEffects[1][1], color, sound, mPlayerId,
      player.GetOwnerGOC()->EntityGOC()->GetAreaId(), xf, damage);
  mPowerBombStatusChanged.Send(mgr, id);
  return id;
}

void CPlayerGunMP1::SetCurrentAreaId(CStateManager& mgr, TAreaId area) {
  mRightHandModel.SetCurrentAreaId(mgr, area);
  if (mPowerBeam.get() != nullptr) {
    mPowerBeam->SetCurrentAreaId(mgr, area);
  }
  if (mIceBeam.get() != nullptr) {
    mIceBeam->SetCurrentAreaId(mgr, area);
  }
  if (mWaveBeam.get() != nullptr) {
    mWaveBeam->SetCurrentAreaId(mgr, area);
  }
  if (mPlasmaBeam.get() != nullptr) {
    mPlasmaBeam->SetCurrentAreaId(mgr, area);
  }
  if (mPhazonBeam.get() != nullptr) {
    mPhazonBeam->SetCurrentAreaId(mgr, area);
  }
  if (mGunMotion.get() != nullptr) {
    mGunMotion->SetCurrentAreaId(mgr, area);
  }
  if (mGrappleArm.get() != nullptr) {
    mGrappleArm->SetCurrentAreaId(mgr, area);
  }
}

void CPlayerGunMP1::SetGunWeaponCurrentAreaId(rstl::single_ptr< CGunWeaponMP1 >& weapon, CStateManager& mgr,
                                              TAreaId area) {
  if (weapon.get() != nullptr) {
    weapon->SetCurrentAreaId(mgr, area);
  }
}

rstl::single_ptr< ISlot > CPlayerGunMP1::ConnectPhazonBeamStateChangedCallback(
    const TFunctorR< void, CStateManager&, const bool >& callback) {
  return mPhazonBeamStateChanged.Connect(callback);
}

rstl::single_ptr< ISlot > CPlayerGunMP1::RS14_ConnectPowerBombStatusChangedCallback(
    const TFunctorR< void, CStateManager&, const TUniqueId& >& callback) {
  return mPowerBombStatusChanged.Connect(callback);
}

CPlayerGunMP1::CGunMorph::CGunMorph(float gunTransformTime, float holoHoldTime, float yLerp)
: mYLerp(yLerp)
, mGunTransformTime(gunTransformTime <= 0.f ? 1.f : gunTransformTime)
, mRemTime(0.f)
, mSpeed(0.1f)
, mHoloHoldTime(__builtin_fabsf(holoHoldTime))
, mRemHoldTime(2.f)
, mTransitionFactor(1.f)
, mDir(kD_Done)
, mGunState(kGS_OutWipeDone)
, mMorphing(false)
, mWeaponChanged(false) {}

void CPlayerGunMP1::CGunMorph::StartWipe(EDir dir) {
  mRemHoldTime = mHoloHoldTime;
  if (dir == kD_In && mGunState == kGS_InWipeDone) {
    return;
  }
  if (mDir != dir && mGunState != kGS_OutWipe) {
    mRemTime = mGunTransformTime;
    mSpeed = 1.f / mGunTransformTime;
  } else if (mGunState != kGS_InWipe) {
    mRemTime = mGunTransformTime - mRemTime;
  }
  mDir = dir;
  mGunState = dir == kD_In ? kGS_InWipe : kGS_OutWipe;
  mMorphing = true;
}

CPlayerGunMP1::CGunMorph::EMorphEvent CPlayerGunMP1::CGunMorph::Update(float inY, float outY, float dt) {
  EMorphEvent event = kME_None;
  if (mGunState == kGS_InWipeDone) {
    mRemHoldTime -= dt;
    if (mRemHoldTime <= 0.f && mWeaponChanged) {
      StartWipe(kD_Out);
      mWeaponChanged = false;
      mRemHoldTime = 0.f;
      event = kME_InWipeDone;
    }
  }
  if (mMorphing) {
    const float left = mRemTime * mSpeed;
    const float done = 1.f - left;
    if (mDir == kD_In) {
      mYLerp = inY * done + outY * left;
      mTransitionFactor = left;
    } else {
      mYLerp = outY * done + inY * left;
      mTransitionFactor = done;
    }
    if (mRemTime <= 0.f) {
      mMorphing = false;
      mRemTime = 0.f;
      if (mDir == kD_In) {
        mGunState = kGS_InWipeDone;
        mTransitionFactor = 0.f;
      } else {
        mTransitionFactor = 1.f;
        mDir = kD_Done;
        mGunState = kGS_OutWipeDone;
        event = kME_OutWipeDone;
      }
    } else {
      mRemTime -= dt;
    }
  }
  return event;
}

void CPlayerGunMP1::CMotionState::Update(bool firing, float dt, CTransform4f& xf, CStateManager& mgr,
                                         CEntityMP1& entity, bool b) {
  if (firing) {
    mFireState = kFS_StartFire;
    mFireTime = 0.f;
  } else if (mFireState != kFS_NotFiring) {
    if (mFireTime > dt) {
      mFireState = kFS_Firing;
    }
    mFireTime += dt;
  }

  if (!b && mExtendParabola && mState == kMS_LockOn) {
    const float t = mCurExtendDist * (1.f / kGunExtendDistance);
    CTransform4f extend = CTransform4f::RotateX(CRelAngle::FromDegrees(-4.f * t * (t - 1.f) * 10.f));
    extend.SetTranslation(CVector3f(0.f, 0.f, mCurExtendDist));
    xf = xf * extend;
  } else if (mFireState == kFS_StartFire || mFireState == kFS_Firing) {
    if (__builtin_fabsf(mRotationT - 1.f) < 0.1f) {
      mRotationT = 0.f;
      mStartRotation = mEndRotation;
      if (mFireState == kFS_StartFire) {
        mEndRotation = static_cast< short >(entity.Area()->Random().Next() % 15);
        mEndRotation = entity.Area()->Random().Next() % 100 > 45 ? mEndRotation : -mEndRotation;
      } else {
        mEndRotation = 0.f;
        if (mStartRotation == 0.f) {
          mCurRotation = 0.f;
          mFireState = kFS_NotFiring;
        }
      }
    } else {
      mCurRotation = mStartRotation + mRotationT * (mEndRotation - mStartRotation);
    }
    mRotationT += dt * 10.f * ((1.f - mRotationT) * 0.8f);
    CTransform4f turned = CQuaternion::AxisAngle(CUnitVector3f(xf.GetColumn(2)), CRelAngle::FromDegrees(mCurRotation))
                              .BuildTransform4f() *
                          xf.GetRotation();
    turned.SetTranslation(xf.GetTranslation());
    xf = turned * CTransform4f::Translate(CVector3f(-0.f, 0.f, mCurExtendDist));
  } else {
    xf = xf * CTransform4f::Translate(CVector3f(-0.f, 0.f, mCurExtendDist));
  }

  switch (mState) {
  case kMS_LockOn:
    mCurExtendDist += 3.f * dt;
    if (mCurExtendDist > kGunExtendDistance) {
      mState = kMS_One;
      mExtendParabola = false;
      mCurExtendDist = kGunExtendDistance;
    }
    break;
  case kMS_CancelLockOn:
    mCurExtendDist -= 3.f * dt;
    if (mCurExtendDist < 0.f) {
      mCurExtendDist = 0.f;
      mState = kMS_Zero;
    }
    break;
  default:
    break;
  }
  if (!mExtendParabola) {
    if (mExtendParabolaDelayTimer < 30.f) {
      mExtendParabolaDelayTimer += dt;
    } else {
      mExtendParabola = true;
      mExtendParabolaDelayTimer = 0.f;
    }
  }
}

void CPlayerGunMP1::UpdateChargeState(float dt, CStateManager& mgr, CEntityMP1& entity) {
  switch (mChargePhase) {
  case kCP_ChargeRequested:
    mChargeBeamFactor = 0.f;
    mChargeState = CPlayerStateMP1::kCS_Normal;
    mChargeAnimStarted = false;
    mCharging = true;
    mFirstChargePhase = IsRapidFireEnabled() ? kCP_RapidFire : kCP_AnimAndSfx;
#ifdef REPRIMED
    if (reprimed_charge_at_once() &&
        GameLogicMP1(mgr).GetPlayerState()->ItemEnabled(CPlayerStateMP1::kIT_ChargeBeam)) {
      mFirstChargePhase = kCP_AnimAndSfx;
    }
#endif
    mChargePhase = mFirstChargePhase;
    x64_ = dt;
    mRapidFireStep = 1;
    break;
  case kCP_RapidFire:
    if ((mStateFlags & 8) == 0) {
      x64_ += dt;
      if (!(x64_ >= GetNextRapidFireTime())) {
        break;
      }
      FirePrimary(dt, mgr);
      x64_ = 0.f;
      if (mRapidFireStep++ < GetMaxRapidFireShots()) {
        break;
      }
    }
    if (GameLogicMP1(mgr).GetPlayerState()->ItemEnabled(CPlayerStateMP1::kIT_ChargeBeam)) {
      mChargePhase = kCP_AnimAndSfx;
      mCooldown = 0.f;
    } else {
      mChargePhase = kCP_ChargeDone;
    }
    break;
  case kCP_AnimAndSfx:
    if (!mChargeAnimStarted) {
      if (mChargeBeamFactor > 0.01388889f && mChargeEffectVisible) {
        mChargeEffectVisible = false;
      }
      if (mChargeBeamFactor > GetChargeSoundTriggeredTime() && !mChargeSfx.IsValid()) {
        mChargeSfx = NGunUtilsMP1::PlaySfx(*kChargeSounds[mCurrentBeamId], mUnderwater, true, 0x4a);
      }
      if (mChargeBeamFactor > GetChargeTriggeredTime()) {
        PlayAnim(SamusGun::kGAT_ChargeUp, false);
        mChargeAnimStarted = true;
        mChargeState = CPlayerStateMP1::kCS_Charged;
      }
    } else if (mChargeBeamFactor >= GetChargeWarmUpTime() && (mStateFlags & 8) == 0) {
      mChargeEffectVisible = true;
      mChargeAnimStarted = false;
      mChargePhase = kCP_FxGrowing;
      EnableChargeFx(CPlayerStateMP1::kCS_Charged, mgr, entity);
      PlayAnim(SamusGun::kGAT_ChargeLoop, true);
    }
    UpdateChargeRumbleTriggered(mgr);
    break;
  case kCP_FxGrowing:
    if (mChargeBeamFactor >= GetChargeFullTime()) {
      mChargePhase = kCP_FxGrown;
    }
    UpdateChargeRumbleTriggered(mgr);
    break;
  case kCP_ComboXfer:
    if (mComboXferTimer >= 1.f) {
      mChargePhase = kCP_ComboXferDone;
      mChargeEffectVisible = false;
    }
    break;
  case kCP_ComboXferDone:
    mChargePhase = kCP_ComboFire;
    mChargeCooldownTimer = 0.f;
    break;
  case kCP_ComboFire:
    mGrappleArm->EnterComboFire(mCurrentBeamId, mgr, entity);
    mGunMotion->PlayPasAnim(SamusGun::kAS_ComboFire, mgr, entity, 0.f, false);
    mCurrentBeam->PlayPasAnim(SamusGun::kAS_ComboFire, mgr, entity, 0.f);
    mInFreeLook = false;
    mChargePhase = kCP_ComboFireDone;
    break;
  case kCP_ChargeCooldown:
    if ((mStateFlags & 0x10) == 0) {
      mChargeCooldownTimer += dt;
      if (mChargeCooldownTimer >= 0.3f && mCurrentBeam->IsChargeAnimOver()) {
        mChargePhase = kCP_ChargeDone;
      }
    } else {
      mCoolingCharge = false;
    }
    break;
  case kCP_ChargeDone:
    ResetCharge(mgr, false);
    Reset(mgr, false);
    break;
  default:
    break;
  }

  if (mChargeSfx.IsValid()) {
    mChargeSfx.SetPitchBend(0.f);
    mChargeSfx.SetSpatialUserFactor(NMP1AudioUtils::kUserFactor_UnderWater.GetId(), mUnderwater ? 1.f : 0.f);
  }
  if (mChargePhase == kCP_AnimAndSfx || mChargePhase == kCP_FxGrowing) {
    mChargeBeamFactor = CMath::FastMin(mChargeBeamFactor + dt, GetChargeFullTime());
  }
  if (mCharging) {
    GenerateUnderWaterBubbles(mgr);
  }
}

void CPlayerGunMP1::UpdateGunIdle(bool inStrikeCooldown, float cameraBobT, float dt, CStateManager& mgr,
                                  CEntityMP1& entity) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPlayerMP1& player = *logic.GetPlayer();

  if (!player.GetAllowGunFidgets() && !mLockedOn && !mGrappleArm->IsGrappling() &&
      mFidget.GetState() != CFidgetMP1::kS_HolsterBeam && !mInBigStrike && !mInPhazonBeam &&
      player.GetGunHolsterState() == CPlayerMP1::kGH_Drawn && player.GetAimingCursor().GetCursorValid() &&
      player.GetAimingCursor().GetCursor2D().Magnitude() < 0.4f &&
      !(player.GetAimingCursor().GetRaycastResult().IsValid() &&
        player.GetAimingCursor().GetRaycastResult().GetTime() < 5.f) &&
      player.GetPlayerMovementState() == NPlayer::kMS_OnGround && !player.GetFrozenState() &&
      player.GetVelocityWR(mgr).Magnitude() < 1.f && !logic.GetCameraManager()->IsInCinematicCamera()) {
    x780_ = CMath::FastMin(x780_ + 2.f * dt, 1.f);
    if ((mStateFlags & 8) != 0) {
      return;
    }
    if (!mInFreeLook && !mAnimPlaying) {
      const float delay = NSharedPlayerControls::GetUseShortFreeLookLeftArmDelay(mgr) ? 0.25f : 3.25f;
      if (mEnterFreeLookDelayTimer < delay) {
        mEnterFreeLookDelayTimer += dt;
      }
      if (mEnterFreeLookDelayTimer >= delay && !mGrappleArm->IsSuitLoading()) {
        EnterFreeLook(mgr, entity);
        mInFreeLook = true;
      }
    } else {
      mEnterFreeLookDelayTimer = 0.f;
      if (mAnimPlaying) {
        ResetIdle(mgr, entity);
      }
    }
    return;
  }

  x780_ = CMath::FastMax(0.f, x780_ + dt * -3.f);
  if (mInFreeLook) {
    if ((mStateFlags & 0x10) == 0) {
      mGunMotion->ReturnToDefault(mgr, entity, mInBigStrike);
      mGrappleArm->ReturnToDefault(mgr, entity, 0.f, false);
    }
    mInFreeLook = false;
  }
  mEnterFreeLookDelayTimer = 0.f;
  const CPlayerStateMP1& state = *logic.GetPlayerState();
  const bool firing = (mFireButtonStates & 3) != 0;
  const bool moving = cameraBobT > 0.01f;
  mNotFidgeting =
      player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed ||
      player.GetSurfaceRestraint() == CPlayerMP1::kSR_Water || firing ||
      state.GetCurrentVisor() == CPlayerStateMP1::kPV_Scan || mChargePhase != kCP_NotCharging || mLockedOn ||
      (mStateFlags & 8) != 0 || mGunStrikeCoolTimer > 0.f ||
      player.GetPlayerMovementState() != NPlayer::kMS_OnGround || !player.GetAllowGunFidgets() ||
      player.GetFreeLookStickState() || player.GetOrbitState() != CPlayerMP1::kOS_NoOrbit ||
      __builtin_fabsf(player.GetAngularVelocityOR(mgr).Magnitude()) > 0.1f || moving ||
      logic.GetCameraManager()->IsInCinematicCamera() ||
      player.GetGunHolsterState() != CPlayerMP1::kGH_Drawn || player.GetGrappleState() != CPlayerMP1::kGS_None ||
      mInBigStrike || player.GetFrozenState() || mPenetrating || mInPhazonBeam ||
      GetDigitalHeldInput(mgr, mgr.GetFinalInput(), NControlCommands::kC_OrbitObject);

  if (mNotFidgeting) {
    if (!mInBigStrike) {
      const bool wander = moving && !firing;
      if (wander) {
        mGunMotionSpeedMult = 1.f;
        xa8_ = 0.f;
        if (mGunStrikeCoolTimer <= 0.f && mIdleWanderDelayTimer <= 0.f) {
          mIdleWanderDelayTimer = 8.f;
          mGunMotion->PlayPasAnim(SamusGun::kAS_Wander, mgr, entity, 0.f, false);
          mIdleState = kIS_Wander;
          mCameraBob.SetState(CPlayerCameraBobMP1::kCBS_Walk, mgr, entity);
        }
        mIdleWanderDelayTimer -= dt;
        x94_ += dt;
      }
      if (!wander || mAnimPlaying) {
        ResetIdle(mgr, entity);
      }
    } else if (mDamageTimer > 0.f) {
      mDamageTimer -= dt;
      if (mDamageTimer > 0.2f) {
        mDamageT = CMath::FastMin(dt / 0.2f + mDamageT, 1.f);
      } else {
        mDamageT = mDamageTimer / 0.2f;
      }
    } else {
      mDamageT = 0.f;
      if (!mGunMotionInFidgetBasePosition) {
        mDamageTimer = 0.f;
        mGunMotionInFidgetBasePosition = true;
        mGunMotion->BasePosition(true);
      } else if (!mGunMotion->GetModelData().GetAnimationData()->IsAnimTimeRemaining(0.001f)) {
        mInBigStrike = false;
        mGunMotionInFidgetBasePosition = false;
        mGunMotion->BasePosition(false);
      }
    }
  } else {
    switch (mFidget.Update(mLastFireButtonStates, false, inStrikeCooldown, dt, mgr, entity)) {
    case CFidgetMP1::kS_NoFidget:
      if (mIdleState != kIS_Idle) {
        mGunMotion->PlayPasAnim(SamusGun::kAS_Idle, mgr, entity, 0.f, false);
        mIdleState = kIS_Idle;
      }
      mCameraBob.SetState(CPlayerCameraBobMP1::kCBS_WalkNoBob, mgr, entity);
      break;
    case CFidgetMP1::kS_MinorFidget:
    case CFidgetMP1::kS_MajorFidget:
    case CFidgetMP1::kS_HolsterBeam:
      if (mIdleState != kIS_NotIdle) {
        mGunMotion->BasePosition(false);
        mIdleState = kIS_NotIdle;
      }
      AsyncLoadFidget(mgr);
      break;
    case CFidgetMP1::kS_Loading:
      if (IsFidgetLoaded()) {
        EnterFidget(mgr, entity);
      }
      break;
    case CFidgetMP1::kS_StillMinorFidget:
    case CFidgetMP1::kS_StillMajorFidget:
      mCameraBob.SetState(CPlayerCameraBobMP1::kCBS_Walk, mgr, entity);
      mNotFidgeting = false;
      mAnimPlaying = mGunMotionFidgeting
                         ? mGunMotion->IsAnimPlaying()
                         : mCurrentBeam->GetSolidModelData()->GetAnimationData()->IsAnimTimeRemaining(0.001f);
      if (!mAnimPlaying) {
        mFidget.ResetMinor();
        ReturnToRestPose();
      }
      break;
    default:
      break;
    }
  }
  mCameraBob.Update(dt, mgr, entity);
}

void CPlayerGunMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPlayerMP1& player = *logic.GetPlayer();
  const CPlayerStateMP1& state = *logic.GetPlayerState();
  const bool unmorphed = player.GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed;

  switch (msg) {
  case kSM_Registered: {
    static const CPlayerStateMP1::EBeamId kBeamIds[4] = {CPlayerStateMP1::kBI_Power, CPlayerStateMP1::kBI_Ice,
                                                         CPlayerStateMP1::kBI_Wave, CPlayerStateMP1::kBI_Plasma};
    const CPlayerStateMP1::EBeamId current = state.GetCurrentBeam();
    const CPlayerStateMP1::EBeamId beam = kBeamIds[current];
    mCurrentAuxBeam = beam;
    mNextBeamId = beam;
    mCurrentBeamId = beam;
    SetPrimaryWeapon(mSelectableBeams[beam]);
    mNextBeam = mCurrentBeam;
    mCurrentBeam->Load(mgr, CGunWeaponMP1::kDA_Zero);
    mCurrentBeam->SetRainSplashGenerator(mRainSplashGenerator.get());
    mAuxWeapon->Load(mCurrentBeamId, mgr);
    if (CAnimDataMP1* const anim = mRightHandModel.AnimationData()) {
      const CPASAnimParmData parms(0x9af442ab, CPASAnimParm::FromEnum(current));
      anim->SetAnimation(
          CAnimPlaybackParmsMP1(anim->FindFirstPASAnimation(parms, 100.f).second, CAnimPlaybackParmsMP1::kL_Default, false));
    }
    break;
  }
  case kSM_Deleted:
    StopChargeSound(mgr);
    mUserEventConnection.reset();
    break;
  case kSM_UpdateSplashInhabitant:
    if (state.HasPowerUp(CPlayerStateMP1::kIT_PhazonSuit) && unmorphed) {
      if (const CScriptWaterMP1* const water =
              TCastToConstPtr< CScriptWaterMP1 >(logic.GetObjectById(player.InFluidId()))) {
        if (water->FluidPlane().GetFluidType() == CFluidPlaneMP1::kFT_PhazonFluid) {
          mCanFirePhazon = true;
          mInPhazonBeam = true;
        }
      }
    }
    if (player.GetDistanceUnderWater() > player.GetEyeHeight()) {
      mUnderwater = true;
      if (mAuxWeapon->IsComboFxFiring(mgr) && mCurrentBeamId != CPlayerStateMP1::kBI_Wave) {
        StopContinuousBeam(mgr, player, false);
      }
    } else {
      mUnderwater = false;
    }
    break;
  case kSM_RemoveSplashInhabitant:
    mUnderwater = false;
    mCanFirePhazon = false;
    break;
  case kSM_AddPhazonPoolInhabitant:
    mInPhazonPool = true;
    if (state.HasPowerUp(CPlayerStateMP1::kIT_PhazonSuit) && unmorphed &&
        player.GetPlayerMovementState() == NPlayer::kMS_OnGround) {
      mCanFirePhazon = true;
    }
    break;
  case kSM_UpdatePhazonPoolInhabitant: {
    mInPhazonPool = true;
    const bool hasSuit = state.HasPowerUp(CPlayerStateMP1::kIT_PhazonSuit);
    if (player.GetPlayerMovementState() != NPlayer::kMS_OnGround) {
      mInPhazonPool = false;
      mCanFirePhazon = false;
    } else if (hasSuit && unmorphed) {
      mCanFirePhazon = true;
      mInPhazonBeam = true;
      if (mPhazonBeamActive && static_cast< CPhazonBeamMP1* >(mCurrentBeam)->IsFiring(mgr)) {
        if (CEntityMP1* const pool = TCastToPtr< CEntityMP1 >(logic.ObjectById(sender))) {
          logic.DeliverScriptMsg(pool, mPlayerId, kSM_Decrement);
        }
      }
    }
    break;
  }
  case kSM_RemovePhazonPoolInhabitant:
    mInPhazonPool = false;
    mCanFirePhazon = false;
    break;
  case kSM_Damage: {
    bool bigStrike = false;
    bool notFromMetroid = true;
    const CEnergyProjectileMP1* const projectile =
        TCastToConstPtr< CEnergyProjectileMP1 >(logic.GetObjectById(sender));
    if (projectile != nullptr && projectile->HasAttrib(CWeaponMP1::kPA_BigStrike)) {
      mDamageTimer = projectile->GetDamageDuration();
      bigStrike = true;
    } else if (const CPatternedMP1* const enemy = TCastToConstPtr< CPatternedMP1 >(logic.GetObjectById(sender))) {
      if (enemy->IsMakingBigStrike()) {
        mDamageTimer = enemy->GetDamageDuration();
        bigStrike = true;
        if (player.GetAttachedActor() != kInvalidUniqueId) {
          notFromMetroid = TCastToConstPtr< CMetroidMP1 >(logic.GetObjectById(player.GetAttachedActor())) == nullptr;
        }
      }
    }
    if (!mInBigStrike) {
      if (bigStrike) {
        mGunMotionInFidgetBasePosition = false;
        CancelFiring(mgr, player);
      }
      ReactToDamage(bigStrike, notFromMetroid, mgr, player);
      mInBigStrike = bigStrike;
    }
    break;
  }
  case kSM_OnFloor:
    if (player.GetControlsFrozen() && !mInBigStrike) {
      mFireButtonStates = 0;
      mLastFireButtonStates = 0;
      CancelFiring(mgr, player);
      ReactToDamage(true, false, mgr, player);
      mDamageTimer = 0.75f;
      mInBigStrike = true;
    }
    break;
  default:
    break;
  }

  mGrappleArm->AcceptScriptMsg(msg, sender, mgr);
  mPlasmaBeam->AcceptScriptMsg(msg, sender, mgr);
  mPhazonBeam->AcceptScriptMsg(msg, sender, mgr);
  mAuxWeapon->AcceptScriptMsg(msg, sender, mgr);
}

void CPlayerGunMP1::UpdateTransform(float dt, const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1& player = *logic.GetPlayer();

  // The gun turns with the player.
  CQuaternion turn = CQuaternion::sNoRotation;
  if (CVector3f::Dot(player.GetTransform().GetColumn(2), x78c_) < 0.999999f) {
    turn = CQuaternion::LookAt(CUnitVector3f(x78c_), CUnitVector3f(player.GetTransform().GetColumn(2)),
                               CRelAngle::FromRadians(6.2831855f));
  }
  const CVector3f oldPos = mGunWorldXf.GetTranslation();
  const CVector3f turnedPos = turn.Transform(oldPos - player.GetTranslation()) + oldPos;
  mGunWorldXf = CTransform4f::LookAt(turnedPos, turnedPos + turn.Transform(mGunWorldXf.GetColumn(2)),
                                     CVector3f::skUpVector, 1.9073486e-06f);
  x78c_ = player.GetTransform().GetColumn(2);

  const CTransform4f bob =
      mNoGunBob ? CTransform4f::skIdentity : player.GetCameraBob()->GetGunBobTransformation(mgr);
  const CVector3f offset = bob.GetTranslation() + gpTweakPlayerGun->GetGunPosition();
  const CTransform4f& playerXf = player.GetTransform();
  const CTransform4f& cameraXf = logic.GetCameraManager()->GetFirstPersonCamera()->GetTransform();
  const bool noBob = player.GetCameraBob()->GetState() == CPlayerCameraBobMP1::kCBS_WalkNoBob;
  CTransform4f gunXf = cameraXf;
  CVector3f look = cameraXf.GetColumn(2);
  CVector3f pos;
  if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphing ||
      logic.GetCameraManager()->IsInCinematicCamera()) {
    pos = cameraXf * offset;
  } else {
    // The gun moves aside when the cursor nears the edge.
    CVector3f moved = offset;
    const CVector2f& cursor2D = player.GetAimingCursor().GetCursor2D();
    CVector2f cursor(noBob ? CVector2f::skZeroVector.GetX() : cursor2D.GetX(),
                     noBob ? CVector2f::skZeroVector.GetY() : cursor2D.GetY());
    const CVector2f delta(cursor.GetX() - x778_.GetX(), cursor.GetY() - x778_.GetY());
    if (delta.IsNormalizable()) {
      float speed = dt * 0.75f;
      if (delta.Magnitude() < 0.1f) {
        speed *= delta.Magnitude() / 0.1f;
      }
      const CVector2f step = delta.AsNormalized() * speed;
      cursor = CVector2f(x778_.GetX() + step.GetX(), x778_.GetY() + step.GetY());
    }
    x778_ = cursor;
    const float up = CMath::Clamp(0.f, cursor.GetY(), 1.f);
    const float left = CMath::Clamp(0.f, -cursor.GetX(), 1.f);
    const float down = left * CMath::Clamp(-1.f, cursor.GetY() * 2.f + 1.f, 1.f);
    const float most = up > down ? up : down;
    moved.SetY(moved.GetY() + (up * -0.35f + down * -0.15f * 0.5f));
    moved.SetX(moved.GetX() + left * -0.2f);
    moved.SetZ(moved.GetZ() + up * 0.45f);
    pos = player.GetEyePosition() +
          CVector3f(-0.f, player.GetCameraBob()->GetLastLandingTranslation() * 1.1f, 0.f) + cameraXf.Rotate(moved);

    CVector3f target = player.GetAimingCursor().GetCursorInWorldForGun();
    const CVector3f toTarget = target - cameraXf.GetTranslation();
    const float distance = toTarget.Magnitude();
    if (distance < 3.f) {
      if (__builtin_fabsf(distance) < 1e-05f) {
        target = cameraXf.GetTranslation() + cameraXf.GetColumn(2) * 3.f;
      } else {
        target = cameraXf.GetTranslation() + toTarget.AsNormalized() * 3.f;
      }
    }
    const float lowered = CMath::FastMax(player.GetGunHolsterFraction(), mDamageT);
    const CVector3f ahead = player.GetTranslation() + player.GetTransform().GetColumn(2);
    look = target * (1.f - lowered) + ahead * lowered - pos;
    look.Normalize();
    const CVector3f oldLook = mGunWorldXf.GetColumn(2);
    if (noBob && __builtin_fabsf(player.GetFreeLookPitchAngle().AsDegrees()) < 2.f) {
      look = playerXf.GetColumn(2);
    }

    const CUnitVector3f from(oldLook);
    const CUnitVector3f to(look);
    CVector3f dir = to;
    if (CVector3f::Cross(from, to).IsNormalizable()) {
      const float angle = CVector3f::GetAngleDiff(oldLook, look);
      const float speed = CMath::FastMin(angle * (180.f / 3.1415927f) / 20.f, 1.f);
      const float most = dt * 360.f * speed * (3.1415927f / 180.f);
      dir = CVector3f::Slerp(from, to, CRelAngle::FromRadians(CMath::FastMin(angle, most)));
    }
    gunXf = CTransform4f::LookAt(pos, dir + pos, cameraXf.GetColumn(1), 1.9073486e-06f);
    const float down2 = lowered * (lowered * (3.f - lowered * 2.f)) * 0.2f;
    pos += gunXf.Rotate(CVector3f(-0.f, 0.f - down2, down2 - most * 0.65f));
  }
  gunXf.SetTranslation(pos);
  mGunWorldXf = gunXf;
}

CPlayerGunMP1::CPlayerGunMP1(CStateManager& mgr, IMP1EntityBaseGOC& owner,
                             rstl::intrusive_ptr< CParticleExternalData >& data)
: mLastFireButtonStates(0)
, mPressedFireButtonStates(0)
, mFireButtonStates(0)
, mStateFlags(1)
, mFidgetAnimBits(0)
, mRemainingMissiles(0)
, x24_(0)
, mBombCount(3)
, mRapidFireShots(0)
, mCurrentBeamId(CPlayerStateMP1::kBI_Power)
, mNextBeamId(CPlayerStateMP1::kBI_Power)
, mComboAmmoIdx(0)
, mMissileMode(kMM_Inactive)
, mCurrentAuxBeam(CPlayerStateMP1::kBI_Power)
, mIdleState(kIS_NotIdle)
, mAnimSfxPitch(0x2000)
, mChargePhase(kCP_NotCharging)
, mFirstChargePhase(kCP_NotCharging)
, mChargeState(CPlayerStateMP1::kCS_Normal)
, x58_(0)
, mNextState(kNS_StatusQuo)
, mPhazonBeamState(kPBS_Inactive)
, x64_(0.f)
, mRapidFireStep(0)
, x6c_(0.f)
, mChargeBeamFactor(0.f)
, x74_(0.f)
, mComboXferTimer(0.f)
, mChargeCooldownTimer(0.f)
, mShakeX(0.f)
, mShakeZ(0.f)
, mBombFuseTime(gpTweakPlayerGun->GetBombFuseTime())
, mBombDropDelayTime(gpTweakPlayerGun->GetBombDropDelayTime())
, mBombTime(0.f)
, x94_(0.f)
, mGunStrikeCoolTimer(0.f)
, mIdleWanderDelayTimer(0.f)
, xa0_(1.f)
, mGunMotionSpeedMult(1.f)
, xa8_(0.f)
, mShotSmokeStartTimer(0.f)
, mRapidFireShotsDecayTimer(0.f)
, mShotSmokeTimer(0.f)
, mGunStrikeDelayTimer(0.f)
, mEnterFreeLookDelayTimer(0.f)
, mMuzzleEffectVisTimer(0.f)
, mCooldown(0.f)
, mDamageTimer(0.f)
, mDamageT(0.f)
, mDamageAmt(0.f)
, mPhazonMorphT(0.f)
, mMissileExitTimer(0.f)
, mHeat(0.f)
, mDamageLocation(0.f, 0.f, 0.f)
, mXf(CTransform4f::skIdentity)
, mBeamLocalXf(CTransform4f::skIdentity)
, mElbowWorldXf(CTransform4f::skIdentity)
, mAssistAimXf(CTransform4f::skIdentity)
, mGunWorldXf(CTransform4f::skIdentity)
, mGunLocalXf(CTransform4f::skIdentity)
, mElbowLocalXf(CTransform4f::skIdentity)
, mPlayerId(owner.GetUniqueId())
, mPowerBomb(kInvalidUniqueId)
, mCameraBob(CPlayerCameraBobMP1::kCBT_One)
, mAimMode(EAimMode(1))
, x3a0_(0.f)
, x3a4_(0.f)
, x3a8_(0.f)
, mAimVerticalSpeed(gpTweakPlayerGun->GetAimVerticalSpeed())
, mAimHorizontalSpeed(gpTweakPlayerGun->GetAimHorizontalSpeed())
, mAnimSfx(CObjectId::Invalid(), CAudioHandle::NullHandle())
, mMorph(gpTweakPlayerGun->GetGunTransformTime(), gpTweakPlayerGun->GetHoloHoldTime(), 1.938588f)
, mHologramClipCube(CVector3f(-0.29329199f, -0.2481945f, -0.646196f), CVector3f(0.29329199f, 0.2481945f, 0.646196f))
, mRightHandModel(mgr, owner,
                  CAnimResMPT(gpTweakGunRes->mRightHand, CScale3f(3.f, 3.f, 3.f), rstl::string_l("RightHand"),
                              rstl::string_l("handPowerIdle"), true),
                  CAnimDataMP1::kTM_Unknown2, CModelLightingDataMP1::Default())
, mCurrentBeam(nullptr)
, mOutgoingBeam(nullptr)
, mLoadingBeam(nullptr)
, mNextBeam(nullptr)
, mGunMotion(NEW CGunMotionMP1(mgr, owner, CObjectId(gpTweakGunRes->mGunMotion), kGunScaleVector))
, mGrappleArm(NEW CGrappleArmMP1(mgr, owner, kGunScaleVector, data))
, mAuxWeapon(NEW CAuxWeaponMP1(owner.GetUniqueId()))
, mRainSplashGenerator(NEW CRainSplashGenMP1(kGunScaleVector, 20, 2, 0.f, 0.125f))
, mPowerBeam(NEW CPowerBeamMP1(mgr, CObjectId(gpTweakGunRes->mPowerBeam), kWT_Power, owner, kMT_Player, kGunScaleVector))
, mIceBeam(NEW CIceBeamMP1(mgr, CObjectId(gpTweakGunRes->mIceBeam), kWT_Ice, owner, kMT_Player, kGunScaleVector))
, mWaveBeam(NEW CWaveBeamMP1(mgr, CObjectId(gpTweakGunRes->mWaveBeam), kWT_Wave, owner, kMT_Player, kGunScaleVector))
, mPlasmaBeam(NEW CPlasmaBeamMP1(mgr, CObjectId(gpTweakGunRes->mPlasmaBeam), kWT_Plasma, owner, kMT_Player, kGunScaleVector))
, mPhazonBeam(NEW CPhazonBeamMP1(mgr, CObjectId(gpTweakGunRes->mPhazonBeam), kWT_Phazon, owner, kMT_Player, kGunScaleVector))
, mSelectableBeams(4)
, mUserEventConnection(nullptr)
, mHoloTransitionGen(NParticleUtilsMP1::elementgen_build(
      NParticleUtilsMP1::build_gen_description(CObjectId(gpTweakGunRes->mHoloTransition),
                                               owner.EntityGOC()->GetAreaAssetId()),
      owner.EntityGOC()->GetArea()->GetSceneProxy(),
      NParticleUtilsMP1::build_params(mgr, *owner.EntityGOC()->GetArea(), &owner, data)))
, x5a0_(0.f, 0.f, 0.f)
, mUnderWaterBubblesDesc(static_cast< CGenDescription* >(nullptr))
, mUnderWaterBubbles(nullptr)
, mUnderWaterBubblesTimer(0.f)
, x76c_(0.f)
, x770_(CDataEnumValue::Invalid())
, x774_(0.f)
, x778_(0.f, 0.f)
, x780_(0.f)
, mPenetrating(false)
, mCoolingCharge(false)
, mChargeEffectVisible(false)
, mComboFiring(false)
, mChargeAnimStarted(false)
, mReadyForShot(false)
, mLockedOn(false)
, mRequestReturnToDefault(false)
, mInRestPose(true)
, mNotFidgeting(true)
, x785_2_(false)
, x785_3_(false)
, x785_4_(false)
, mPhazonBeamActive(false)
, mPointBlankWorldSurface(false)
, mCanShowAuxMuzzleEffect(true)
, mInFreeLook(false)
, mCharging(false)
, mGunMotionFidgeting(false)
, mAnimPlaying(false)
, mUnderwater(false)
, mRequestImmediateRecharge(false)
, mFrozen(false)
, mInBigStrike(false)
, mGunMotionInFidgetBasePosition(false)
, mCanFirePhazon(false)
, mInPhazonBeam(false)
, mPhazonBeamMorphing(false)
, mIntoPhazonBeam(false)
, mBombReady(false)
, mPowerBombReady(false)
, mInPhazonPool(false)
, mActorAttached(false)
, x789_(false)
, mNoGunBob(false)
, x78c_(0.f, 0.f, 1.f)
, mGunLightColor(CParticleVariablesDescription::CreateInvalidHandleInternal())
, x79c_(0.f, 0.f, 0.f, 1.f) {
  mRightHandModel.SetSortThermal(true);
  kVerticalAngleTable[2] = gpTweakPlayerGun->GetUpLookAngle();
  kVerticalAngleTable[0] = gpTweakPlayerGun->GetDownLookAngle();
  kHorizontalAngleTable[1] = gpTweakPlayerGun->GetHorizontalSpread();
  kHorizontalAngleTable[2] = gpTweakPlayerGun->GetHighHorizontalSpread();
  kHorizontalAngleTable[0] = gpTweakPlayerGun->GetLowHorizontalSpread();
  kVerticalVarianceTable[1] = gpTweakPlayerGun->GetVerticalSpread();
  kVerticalVarianceTable[2] = gpTweakPlayerGun->GetHighVerticalSpread();
  kVerticalVarianceTable[0] = gpTweakPlayerGun->GetLowVerticalSpread();
  CMotionState::SetExtendDistance(gpTweakPlayerGun->GetGunExtendDistance());
  InitBeamData();
  InitBombData(owner);
  InitMuzzleData(mgr, owner, data);
  InitCTData();
  mCameraBob.SetPlayerVelocity(CVector3f::skZeroVector);
  mCameraBob.SetBobMagnitude(0.f);
  mCameraBob.SetBobTimeScale(0.f);
  if (const CObjectTag* const tag = gpResourceFactory->GetResourceIdByName("UnderWaterBubblesWeaponFire")) {
    mUnderWaterBubblesDesc = gpResourceStore->GetObj(*tag);
    NScriptEffect::STransformEffectInfo effect;
    effect.mTransformType = 2;
    effect.x4_0_ = false;
    mUnderWaterBubbles.reset(
        new (CMemoryPooled::AllocPooled(sizeof(CManagedEmitterEffectModule), true, IAllocator::ECategory(0xf), nullptr))
            CManagedEmitterEffectModule(mUnderWaterBubblesDesc, effect, nullptr));
  }
}

CPlayerGunMP1::~CPlayerGunMP1() {}

static inline bool JustFroze(bool frozen, bool playerFrozen) { return !frozen && playerFrozen; }
static inline bool JustThawed(bool frozen, bool playerFrozen) { return frozen && !playerFrozen; }

void CPlayerGunMP1::Update(IMP1EntityBaseGOC& owner, float grappleSwingT, float cameraBobT, float dt,
                           CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CEntityMP1& entity = *owner.EntityMP1();
  const CGunMorph::EGunState gunState = mMorph.GetGunState();
  CPlayerMP1& player = *logic.GetPlayer();
  CPlayerStateMP1& state = *logic.PlayerState();
  const bool unmorphed = player.GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed;
  const bool justFroze = unmorphed ? JustFroze(mFrozen, player.GetFrozenState()) : false;
  const bool justThawed = unmorphed ? JustThawed(mFrozen, player.GetFrozenState()) : false;
  mFrozen = unmorphed ? player.GetFrozenState() : false;
  const float advDt = mFrozen ? 0.f : dt;

  x774_ = CMath::FastMax(0.f, x774_ - advDt);
  x6c_ = mInBigStrike ? x6c_ + advDt : 0.f;
  if (logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_XRay) {
    mRightHandModel.AdvanceAnimation(advDt, mgr, *owner.EntityGOC()->GetArea());
  }
  if (gunState != CGunMorph::kGS_OutWipeDone && mLoadingBeam != nullptr && mLoadingBeam != mCurrentBeam) {
    mAuxWeapon->LoadIdle();
    mLoadingBeam->Update(owner, advDt, mgr);
  }
  if (!mAuxWeapon->IsLoaded()) {
    mAuxWeapon->LoadIdle();
  }

  if (justFroze) {
    mCurrentBeam->EnableSecondaryFx(mgr, CGunWeaponMP1::kSFT_None, owner.EntityGOC()->GetArea()->GetSceneProxy());
    mCurrentBeam->Freeze(mgr, owner, CGunWeaponMP1::kFP_Frozen);
  } else if (justThawed) {
    mCurrentBeam->Freeze(mgr, owner, CGunWeaponMP1::kFP_Thawed);
  }
  if (justFroze || justThawed) {
    mFireButtonStates = 0;
    mLastFireButtonStates = 0;
    CancelFiring(mgr, entity);
  }

  mCurrentBeam->Update(owner, advDt, mgr);
  mGunMotion->Update(advDt * mGunMotionSpeedMult, mgr, entity);
  mGrappleArm->UpdateState(owner, grappleSwingT, advDt, mgr);

  if (mNextState != kNS_StatusQuo) {
    if (gunState == CGunMorph::kGS_InWipeDone) {
      if (mNextState == kNS_ChangeWeapon) {
        ChangeWeapon(state, mgr, entity);
        mNextState = kNS_StatusQuo;
      }
    } else {
      const CAnimDataMP1* const anim = mCurrentBeam->GetSolidModelData()->GetAnimationData();
      if ((anim != nullptr && !anim->IsAnimTimeRemaining(0.001f)) || mRequestReturnToDefault) {
        bool statusQuo = true;
        switch (mNextState) {
        case kNS_EnterMissile:
          mStateFlags = (mStateFlags & ~7) | 6;
          mComboAmmoIdx = 1;
          mMissileMode = kMM_Active;
          break;
        case kNS_ExitMissile:
          if ((mStateFlags & 8) == 0) {
            mStateFlags = (mStateFlags & ~0x17) | 1;
          }
          mComboAmmoIdx = 0;
          mMissileMode = kMM_Inactive;
          mCooldown = mCurrentBeam->GetWeaponInfo().mCoolDown;
          break;
        case kNS_MissileReload:
          PlayAnim(SamusGun::kGAT_MissileReload, false);
          mNextState = kNS_MissileShotDone;
          statusQuo = false;
          break;
        case kNS_MissileShotDone:
          mStateFlags |= 4;
          break;
        case kNS_ChangeWeapon:
          ChangeWeapon(state, mgr, entity);
          break;
        case kNS_SetupBeam:
          mCooldown = mCurrentBeam->GetWeaponInfo().mCoolDown;
          mStateFlags = (mStateFlags & ~0x1f) | 1;
          mComboAmmoIdx = 0;
          mMissileMode = kMM_Inactive;
          break;
        case kNS_EnterPhazonBeam:
          if (!mPhazonBeam->IsLoaded()) {
            mCurrentBeam->SetX610_4(true);
            mPhazonBeam->Load(mgr, CGunWeaponMP1::EDefaultAnim(1));
            mPhazonBeamState = kPBS_Entering;
          }
          break;
        case kNS_ExitPhazonBeam:
          if (!mNextBeam->IsLoaded()) {
            mCurrentBeam->SetX610_4(true);
            mNextBeam->Load(mgr, CGunWeaponMP1::EDefaultAnim(2));
            mPhazonBeamState = kPBS_Exiting;
          }
          break;
        default:
          break;
        }
        if (statusQuo) {
          mNextState = kNS_StatusQuo;
        }
      }
    }
  }

  if (mRapidFireShotsDecayTimer < 0.2f) {
    mRapidFireShotsDecayTimer += advDt;
  } else {
    mRapidFireShotsDecayTimer = 0.f;
    if (mRapidFireShots > 0) {
      --mRapidFireShots;
    }
  }

  if (mChargePhase != kCP_NotCharging && !player.GetFrozenState()) {
    const float charge = mCharging ? GetChargePercentage() : 0.f;
    mShakeX = charge * kChargeShake[entity.Area()->Random().Next() % 3];
    mShakeZ = charge * kChargeShake[entity.Area()->Random().Next() % 3];
  }

  if (!mCurrentBeam->IsLoaded()) {
    return;
  }
  if (mUserEventConnection.get() == nullptr) {
    mUserEventConnection = mCurrentBeam->GetSolidModelData()->AnimationData()->ConnectUserEventCallback(
        CAnimDataMP1::TUserEventCallback(this, &CPlayerGunMP1::DoUserAnimEvent), mgr);
  }

  UpdatePenetration(mgr);
  UpdateTransform(advDt, mgr);

  const CModelDataMP1& beamModel = *mCurrentBeam->GetSolidModelData();
  GetLctrWithShake(mGunLocalXf, mGunMotion->GetModelData(), rstl::string_l("GBSE_SDK"), true, true);
  GetLctrWithShake(mBeamLocalXf, beamModel, rstl::string_l(CGunWeaponMP1::skMuzzleLocator), false, true);
  mBeamLocalXf.Orthonormalize();

  // Where the effects are; made when it is needed first.
  rstl::optional_object< CTransform4f > fxXf;
  const auto getFxXf = [&]() -> const rstl::optional_object< CTransform4f >& {
    if (!fxXf.valid()) {
      CTransform4f xf =
          CTransform4f::Translate(GameLogicMP1(mgr).GetCameraManager()->GetGlobalCameraTranslation(mgr)) *
          GetGunWorldTransform();
      if (mChargePhase != kCP_NotCharging && (mStateFlags & 0x10) == 0) {
        xf.AddTranslation(CVector3f(mShakeX, mShakeZ, 0.f));
      }
      fxXf = xf;
      mCurrentBeam->SetTransform(xf);
    }
    return fxXf;
  };

  if (player.GetGrappleState() != CPlayerMP1::kGS_None || state.GetCurrentVisor() == CPlayerStateMP1::kPV_Scan) {
    x789_ = true;
  }
  if (player.GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed) {
    x789_ = false;
  }
  GetLctrWithShake(mElbowLocalXf, beamModel, rstl::string_l("elbow"), false, false);

  const CFinalInput& input = mgr.GetFinalInput();
  const bool stick = GetDigitalHeldInputUnfiltered(mgr, input, NControlCommands::kC_AimWithStick);
  const bool stick2 = GetDigitalHeldInputUnfiltered(mgr, input, NControlCommands::kC_AimWithStick2);
  const bool aiming = player.GetOrbitState() != CPlayerMP1::kOS_NoOrbit ? stick : stick2;
  if ((NSharedPlayerControls::GetGunFollowsPointer(mgr) || aiming) &&
      player.GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed) {
    mNoGunBob = player.GetGunHolsterState() == CPlayerMP1::EGunHolsterState(1) ? x789_ : true;
  } else {
    mNoGunBob = false;
  }

  if (mNoGunBob) {
    if (!mGrappleArm->IsGrappling()) {
      UpdateLeftArmTransform(beamModel, mgr);
    }
    mMotionState.Update(false, advDt, mGunWorldXf, mgr, entity, mNoGunBob);
  } else {
    mGunWorldXf = mXf * mGunLocalXf * mCameraBob.GetCameraBobTransformation();
    if (player.GetGunHolsterState() == CPlayerMP1::kGH_Drawn) {
      // Turns from the animation's direction to the cursor and back.
      const CTransform4f aimXf =
          CTransform4f::LookAt(mGunWorldXf.GetTranslation(), player.GetAimingCursor().GetCursorInWorldForGun(),
                               CVector3f::skUpVector, 1.9073486e-06f);
      const float time = mGunMotion->GetX141() && !mAnimPlaying && !mInBigStrike ? x76c_ + advDt : x76c_ - advDt;
      x76c_ = CMath::Clamp(0.f, time, 0.25f);
      if (x76c_ >= 0.25f) {
        mGunWorldXf = aimXf;
      } else {
        const CVector3f from = mGunWorldXf.GetColumn(2);
        const CVector3f to = aimXf.GetColumn(2);
        const float angle = CVector3f::GetAngleDiff(from, to);
        const CVector3f dir =
            CVector3f::Slerp(from, to, CRelAngle::FromRadians(CMath::Clamp(0.f, x76c_ * 4.f, 1.f) * angle));
        const CVector3f pos = mGunWorldXf.GetTranslation();
        mGunWorldXf = CTransform4f::LookAt(pos, dir + pos, CVector3f::skUpVector, 1.9073486e-06f);
      }
    } else {
      x76c_ = 0.f;
    }
    if (!mGrappleArm->IsGrappling()) {
      UpdateLeftArmTransform(beamModel, mgr);
    }
    mMotionState.Update((mPressedFireButtonStates & 1) != 0 && mReadyForShot && mChargePhase < kCP_AnimAndSfx &&
                            !player.IsInFreeLook(),
                        advDt, mGunWorldXf, mgr, entity, mNoGunBob);
  }
  CTransform4f beamWorldXf = GetGunWorldTransform() * mBeamLocalXf;
  if (mNoGunBob) {
    x76c_ = 0.f;
  }
  const bool shotSmoke = mShotSmokeTimer > 2.f && mShotSmokeStartTimer > 0.15f;

  const rstl::ncrc_ptr< CSceneProxy >& scene = player.GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy();
  getFxXf();
  mCurrentBeam->UpdateGunFx(shotSmoke, dt, mgr, mElbowLocalXf, scene);

  if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed &&
      !logic.GetCameraManager()->IsInCinematicCamera()) {
    rstl::reserved_vector< TUniqueId, 1024 > nearList;
    logic.BuildNearList(nearList, mCurrentBeam->GetBounds().GetTransformedAABox(GetGunWorldTransform()), skAimFilter,
                        &player);
    TUniqueId id = kInvalidUniqueId;
    const CVector3f dir = mGunWorldXf.GetColumn(2).AsNormalized();
    const CVector3f offset = dir * -0.5f;
    const CRayCastResultMP1 result = logic.RayWorldIntersection(id, offset + mGunWorldXf.GetTranslation(), dir, 3.5f,
                                                                skAimCollisionFilter, nearList);
    mPointBlankWorldSurface = result.IsValid();
    if (result.IsValid()) {
      mElbowWorldXf = GetGunWorldTransform() * mElbowLocalXf;
      mElbowWorldXf.AddTranslation(offset);
      beamWorldXf.SetTranslation(result.GetPoint());
    }
  } else {
    mPointBlankWorldSurface = false;
  }
  beamWorldXf.AddTranslation(logic.GetCameraManager()->GetGlobalCameraTranslation(mgr));

  UpdateGunLight(beamWorldXf, mgr);
  UpdateGunHeatVisual(mgr, dt);
  ProcessGunMorph(advDt, mgr);
  if (mPhazonBeamMorphing) {
    ProcessPhazonMorph(owner, advDt, mgr);
  }

  if (mComboFiring && mComboXferGen.get() != nullptr) {
    const CTransform4f& xf = *getFxXf();
    NParticleUtilsMP1::elementgen_set_global_translation(static_cast< CElementGen& >(*mComboXferGen),
                                                         xf * mBeamLocalXf.GetTranslation());
    NParticleUtilsMP1::elementgen_set_global_orientation(static_cast< CElementGen& >(*mComboXferGen),
                                                         xf * mBeamLocalXf.GetRotation());
    mComboXferGen->Update(advDt, NParticle::TUpdateFlags(1));
    mComboXferTimer += advDt * 4.f;
  }
  if (mComboXferGen.get() != nullptr) {
    mComboXferGen->EnableSystem(mComboFiring);
  }

  if (mBombTime > 0.f) {
    mBombTime -= advDt;
    if (mBombTime <= 0.f) {
      mBombCount = 3;
    }
  }

  bool charging = false;
  if ((IsRapidFireEnabled() || state.ItemEnabled(CPlayerStateMP1::kIT_ChargeBeam)) &&
      mChargePhase != kCP_NotCharging) {
    UpdateChargeState(advDt, mgr, entity);
    charging = mChargeBeamFactor >= GetChargeTriggeredTime() && mChargePhase < kCP_ChargeCooldown;
  } else {
    mChargeBeamFactor -= advDt;
    if (mChargeBeamFactor < 0.f) {
      mChargeBeamFactor = 0.f;
    }
  }
  if (charging) {
    x74_ = CMath::FastMin(GetChargeFullTime(), x74_ + advDt * GetChargeFullTime() / 1.45f);
  } else {
    x74_ = CMath::FastMax(0.f, x74_ + advDt * -GetChargeFullTime());
  }
  UpdateGunChargeEffects(mgr, CMath::Clamp(0.f, x74_ / GetChargeFullTime(), 1.f));

  getFxXf();
  UpdateAuxWeapons(advDt, GetGunWorldTransform() * mBeamLocalXf, mgr, entity);

  if (player.GetOrbitState() == CPlayerMP1::kOS_OrbitObject && GetHomingTargetId(mgr) != kInvalidUniqueId) {
    if (!mLockedOn && !mComboFiring && (mStateFlags & 0x10) == 0) {
      mLockedOn = true;
      mMotionState.SetState(CMotionState::kMS_LockOn);
      ReturnArmAndGunToDefault(mgr, entity, true);
    }
  } else {
    CancelLockOn();
  }

  UpdateWeaponFire(advDt, state, mgr, entity);
  UpdateGunIdle(mGunStrikeCoolTimer > 0.f, cameraBobT, advDt, mgr, entity);
  UpdateUnderWaterBubbles(mgr, advDt);

  rstl::optional_object< CTransform4f > muzzleXf;
  rstl::optional_object< CVector3f > muzzleScale;
  if (mChargeEffectVisible || !mCurrentBeam->IsMuzzleFlashFinished() ||
      !mCurrentBeam->IsChargeShotMuzzleFlashFinished() || !mAuxWeapon->IsMissileMuzzleFlashFinished() ||
      (mAuxWeapon->IsLoaded() && !mAuxWeapon->IsComboMuzzleFlashFinished())) {
    const bool emitting = mCanShowAuxMuzzleEffect ? mComboXferTimer < 1.f : false;
    const float scale = emitting && mComboFiring ? (1.f - mComboXferTimer) * 2.f : 2.f;
    muzzleScale = CVector3f(scale, scale, scale);
    muzzleXf = getFxXf();
    if (mChargeEffectVisible) {
      mCurrentBeam->UpdateMuzzleFx(advDt, *muzzleScale, mBeamLocalXf, emitting);
      if (CElementGen* const gen = static_cast< CElementGen* >(mAuxMuzzleGenerators[mCurrentAuxBeam].get())) {
        NParticleUtilsMP1::elementgen_set_global_orientation(*gen, *fxXf * mBeamLocalXf);
        NParticleUtilsMP1::elementgen_set_global_translation(
            static_cast< CElementGen& >(*mAuxMuzzleGenerators[mCurrentAuxBeam]),
            *fxXf * mBeamLocalXf.GetTranslation());
        NParticleUtilsMP1::elementgen_set_global_scale(
            static_cast< CElementGen& >(*mAuxMuzzleGenerators[mCurrentAuxBeam]), *muzzleScale);
        mAuxMuzzleGenerators[mCurrentAuxBeam]->SetParticleEmission(emitting, CParticleGen::kR_Yes);
        mAuxMuzzleGenerators[mCurrentAuxBeam]->Update(advDt, NParticle::TUpdateFlags(1));
      }
    }
  }
  mCurrentBeam->EnableMuzzleFxRender(mChargeEffectVisible &&
                                     (mMuzzleEffectVisTimer > 0.f || mChargePhase > kCP_AnimAndSfx));
  if (mAuxMuzzleGenerators[mCurrentAuxBeam].get() != nullptr) {
    mAuxMuzzleGenerators[mCurrentAuxBeam]->EnableSystem(mChargePhase == kCP_FxGrown);
  }
  if (mRainSplashGenerator.get() != nullptr) {
    mRainSplashGenerator->Update(advDt, mgr);
  }

  if (muzzleXf.valid()) {
    if (!mCurrentBeam->IsMuzzleFlashFinished()) {
      mCurrentBeam->UpdateMuzzleFlash(mgr, dt, *muzzleScale, mBeamLocalXf);
    }
    if (!mCurrentBeam->IsChargeShotMuzzleFlashFinished()) {
      mCurrentBeam->UpdateChargeShotMuzzleFlash(mgr, dt, *muzzleScale, mBeamLocalXf);
    }
    if (!mAuxWeapon->IsMissileMuzzleFlashFinished()) {
      mAuxWeapon->UpdateMissileMuzzleFlash(mgr, dt, *muzzleScale, *muzzleXf * mBeamLocalXf);
    }
    if (mAuxWeapon->IsLoaded() && !mAuxWeapon->IsComboMuzzleFlashFinished()) {
      mAuxWeapon->UpdateComboMuzzleFlash(mgr, dt, *muzzleScale, *muzzleXf * mBeamLocalXf);
    }
  }
  mGrappleArm->UpdateRenderData(advDt, mgr);

  if ((mLastFireButtonStates & 1) != 0) {
    mShotSmokeStartTimer = 0.f;
  } else if (mShotSmokeStartTimer < 2.f) {
    mShotSmokeStartTimer += advDt;
    if (mShotSmokeStartTimer > 1.f) {
      mRapidFireShots = 0;
      mShotSmokeTimer = 0.f;
    }
  }
  if (mMuzzleEffectVisTimer > 0.f) {
    mMuzzleEffectVisTimer -= advDt;
  }
  if (mRapidFireShots > 5 && mShotSmokeTimer < 2.f) {
    mShotSmokeTimer += advDt;
  }
  if (mGunStrikeDelayTimer > 0.f) {
    mGunStrikeDelayTimer -= advDt;
  }
  if (mGunStrikeCoolTimer > 0.f) {
    mFireButtonStates = 0;
    mGunStrikeCoolTimer -= advDt;
  }
  if (unmorphed && (mStateFlags & 4) != 0) {
    mMissileExitTimer -= advDt;
    if (mMissileExitTimer < 0.f) {
      mMissileExitTimer = 0.f;
      InGunMode();
    }
  }
  mCurrentBeam->UpdateRain(*logic.GetEnvFxManager(), advDt);
}
