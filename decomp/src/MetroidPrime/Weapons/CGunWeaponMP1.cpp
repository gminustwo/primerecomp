#include "MetroidPrime/Weapons/CGunWeaponMP1.hpp"
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CCharRender.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/SModelThermalParams.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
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
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Components/CEnergyProjectileMP1GOC.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SGunRenderParams.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakGunResMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerGunMP1.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "MetroidPrime/Weapons/GunController/CGunControllerMP1.hpp"
#include "MetroidPrime/Weapons/NGunUtilsMP1.hpp"
#include "libm.h"
#include "rstl/string.hpp"

const char* const CGunWeaponMP1::skMuzzleLocator = "LBEAM";

// One for each beam.
static const char* const skXferNames[] = {"PowerXfer", "IceXfer", "WaveXfer", "PlasmaXfer", "PhazonXfer"};
static const char* const skChargeMuzzleFlashNames[] = {"PowerChargeMuzzleFlash", "IceChargeMuzzleFlash",
                                                       "WaveChargeMuzzleFlash", "PlasmaChargeMuzzleFlash",
                                                       "PhazonChargeMuzzleFlash"};
static const char* const skBasePositionNames[] = {"powerBasePosition", "iceBasePosition", "waveBasePosition",
                                                  "plasmaBasePosition", "phazonBasePosition"};
static const char* const skCharacterNames[] = {"Power", "Ice", "Wave", "Plasma", "Phazon"};
static const char* const skMuzzleNames[][2] = {{"PowerMuzzle", "PowerCharge"},
                                               {"IceMuzzle", "IceCharge"},
                                               {"WaveMuzzle", "WaveCharge"},
                                               {"PlasmaMuzzle", "PlasmaCharge"},
                                               {"PhazonMuzzle", "EmptyMuzzle"}};
static const char* const skFrozenNames[][2] = {{"powerFrozen", "Ice2nd_2"},
                                               {"iceFrozen", "Ice2nd_2"},
                                               {"waveFrozen", "Ice2nd_2"},
                                               {"plasmaFrozen", "Ice2nd_2"},
                                               {"iceFrozen", "Ice2nd_2"}};
// One for each suit.
static const char* const skSuitArmNames[] = {"PowerArm",  "GravityArm", "VariaArm",   "PhazonArm",
                                             "FusionArm", "FusionArmG", "FusionArmV", "FusionArmP"};
static const char* const skSuitArmXRayNames[] = {"PowerArm_XRay", "GravityArm_XRay", "VariaArm_XRay", "PhazonArm_XRay",
                                                 "FusionArm",     "FusionArmG",      "FusionArmV",    "FusionArmP"};
static const char* const skSuitArmThermalNames[] = {
    "PowerArm_Thermal", "GravityArm_Thermal", "VariaArm_Thermal", "PhazonArm_Thermal",
    "FusionArm",        "FusionArmG",         "FusionArmV",       "FusionArmP"};

static const CModelFlagsMPT skXRayFlags = CModelFlagsMPT::Normal().SetWriteZBufferBeforeRender(true, true);
static const uint skHeatSet = NMaterialInstance::generate_material_set_hash(rstl::string_l("Heat_Transition_Set"));
static const NMaterialInstance::CVariableBindingKey skHeatKey =
    NMaterialInstance::CVariableBindingKey::Generate(skHeatSet, CFourCC('NRTH'));

static inline CPlayerStateMP1::EBeamId get_beam_id(EWeaponType type) {
  switch (type) {
  case kWT_Ice:
    return CPlayerStateMP1::kBI_Ice;
  case kWT_Wave:
    return CPlayerStateMP1::kBI_Wave;
  case kWT_Plasma:
    return CPlayerStateMP1::kBI_Plasma;
  case kWT_Phazon:
    return CPlayerStateMP1::kBI_Phazon;
  default:
    return CPlayerStateMP1::kBI_Power;
  }
}

static inline bool is_combat_or_scan(CPlayerStateMP1::EPlayerVisorMP1 visor) {
  return visor == CPlayerStateMP1::kPV_Combat || visor == CPlayerStateMP1::kPV_Scan;
}

void CGunWeaponMP1::CGunChargeEffect::Update(CChar& chr, float t) const {
  switch (mType) {
  case 0:
    chr.SetReal32Value(mName, CMath::Clamp(mStart, mStart + (mEnd - mStart) * t, mEnd));
  case 1: // goes on here
    chr.Pose()->SetStateBit(mName, t > 0.f);
    break;
  }
}

CGunWeaponMP1::CGunWeaponMP1(const CStateManager& mgr, const CObjectId& ancsId, EWeaponType type,
                             IMP1EntityBaseGOC& owner, EMaterialTypesMP1 playerMaterial, const CVector3f& scale)
: mXf(CTransform4f::skIdentity)
, mScale(scale)
, x450_(CObjectId::Invalid())
, x460_(CObjectId::Invalid())
, mAreaAssetId(owner.EntityGOC()->GetAreaAssetId())
, x4c0_(NParticleUtilsMP1::build_gen_description_by_name(skXferNames[get_beam_id(type)]))
, mXferEffect(NParticleUtilsMP1::build_unlocked_gen_description_by_name(skChargeMuzzleFlashNames[get_beam_id(type)]))
, mRainSplashGenerator(nullptr)
, mWeaponType(type)
, mPlayerId(owner.GetUniqueId())
, mPlayerMaterial(playerMaterial)
, mEnabledSecondaryEffect(kSFT_None)
, mVelInfo()
, mBeamId(get_beam_id(type))
, mFrozenEffect(kFP_None)
, mMuzzleEffectIdx(0)
, mLoadFlags(0)
, mAncsId(ancsId)
, mAreaId(kInvalidAreaUniqueId)
, mDefaultAnim(kDA_One)
, x610_0_(false)
, mEnableCharge(false)
, mLoaded(false)
, x610_3_(false)
, x610_4_(false)
, mParticleData(mgr) {
  AllocResPools(mBeamId);
}

void CGunWeaponMP1::AllocResPools(CPlayerStateMP1::EBeamId beam) {
  const CTweakGunResMP1::ResIdVec& weapons = gpTweakGunRes->GetBeamResIdVec(beam);
  for (int i = 0; i < 2; ++i) {
    mMuzzleEffects.emplace_back(TCachedToken< CGenDescription >(
        NParticleUtilsMP1::build_unlocked_gen_description_by_name(skMuzzleNames[beam][i])));
    mWeapons.emplace_back(TCachedToken< CWeaponDescription >(
        NParticleUtilsMP1::build_unlocked_weapon_description(weapons[i], mAreaAssetId)));
  }
  for (int i = 0; i < 2; ++i) {
    mFrozenEffects.emplace_back(TCachedToken< CGenDescription >(
        NParticleUtilsMP1::build_unlocked_gen_description_by_name(skFrozenNames[beam][i])));
  }
}

CGunWeaponMP1::~CGunWeaponMP1() {}

const SWeaponInfoMP1& CGunWeaponMP1::GetWeaponInfo() const { return gpTweakPlayerGun->GetBeamInfo(mBeamId); }

void CGunWeaponMP1::LoadMuzzleFx(float dt, CStateManager& mgr, IMP1EntityBaseGOC& owner) {
  NScriptEffect::STransformEffectInfo info;
  info.mTransformType = 1;
  info.x4_0_ = false;
  mMuzzleFlash.reset(::new (CMemoryPooled::AllocPooled(sizeof(CManagedEmitterEffectModule), true,
                                                       IAllocator::ECategory(15), nullptr))
                         CManagedEmitterEffectModule(mMuzzleEffects[0], info, nullptr));
  mChargeShotMuzzleFlash.reset(::new (CMemoryPooled::AllocPooled(sizeof(CManagedEmitterEffectModule), true,
                                                                 IAllocator::ECategory(15), nullptr))
                                   CManagedEmitterEffectModule(mXferEffect, info, nullptr));
  mMuzzleGenerators.push_back(rstl::auto_ptr< CParticleGen >());
  CElementGen* const gen = NParticleUtilsMP1::elementgen_build(
      TLockedToken< CGenDescription >(mMuzzleEffects[1]), mSceneProxy,
      NParticleUtilsMP1::build_params(mgr, *owner.EntityGOC()->GetArea(), "GrappleArm_MuzzleN", mParticleData.mData));
  gen->SetParticleEmission(false, CParticleGen::kR_Yes);
  gen->EnableSystem(false);
  gen->Update(dt, NParticle::TUpdateFlags(1));
  mMuzzleGenerators.push_back(rstl::auto_ptr< CParticleGen >(gen));
}

void CGunWeaponMP1::LoadGunModels(IMP1EntityBaseGOC& owner, CStateManager& mgr) {
  int anim = 0;
  if (mDefaultAnim == kDA_Two) {
    anim = 4;
  } else if (mDefaultAnim == kDA_Zero) {
    anim = mBeamId;
  }
  const rstl::string basePosition = rstl::string_l(skBasePositionNames[anim]);
  const rstl::string holoPosition = rstl::string_l("powerBasePosition");
  mSolidModelData.assign(CModelDataMP1(mgr, owner,
                                       CAnimResMPT(mAncsId, CScale3f(mScale),
                                                   rstl::string_l(skCharacterNames[get_beam_id(mWeaponType)]),
                                                   basePosition, false),
                                       CAnimDataMP1::kTM_Unknown2, CModelLightingDataMP1::Default()));
  x110_.assign(CModelDataMP1(
      mgr, owner, CAnimResMPT(mAncsId, CScale3f(mScale), rstl::string_l("Holo"), holoPosition, false),
      CAnimDataMP1::kTM_Unknown2, CModelLightingDataMP1::Default()));
  LoadSuitArm(mgr, owner);
  mSolidModelData->SetSortThermal(true);
  x110_->SetSortThermal(true);
  mGunController.reset(NEW CGunControllerMP1(*mSolidModelData));
  SetCurrentAreaId(mgr, mAreaId);
  mChargeEffects.clear();
  if (mWeaponType == kWT_Ice) {
    AddChargeMaterialEffect(rstl::string_l("DisintegrationAmount"), 0.f, 1.f);
    AddChargeVisibilityEffect(rstl::string_l("iceShell_vis"));
  }
  CAnimDataMP1* const animData = mSolidModelData->AnimationData();
  const rstl::optional_object< CObjectId > xRayModel =
      animData->GetSubCharacterModelIdByName(CStringHashedCase(rstl::string_l("Xray")), true);
  if (xRayModel.valid()) {
    x450_ = *xRayModel;
    animData->EnableSkinnedModel(x450_);
    animData->SetXRayModel(x450_);
  }
  const rstl::optional_object< CObjectId > thermalModel =
      animData->GetSubCharacterModelIdByName(CStringHashedCase(rstl::string_l("Thermal")), true);
  if (thermalModel.valid()) {
    x460_ = *thermalModel;
    animData->EnableSkinnedModel(x460_);
    animData->SetInfraModel(x460_);
  }
}

void CGunWeaponMP1::LoadSuitArm(CStateManager& mgr, IMP1EntityBaseGOC& owner) {
  const int suit = NGunUtilsMP1::GetRenderSuit(mgr);
  x1dc_.assign(CModelDataMP1(
      owner, CStaticResMPT(NGunUtilsMP1::get_asset_id_from_name(skSuitArmNames[suit]), CScale3f(mScale)),
      CModelLightingDataMP1::Default()));
  x1dc_->SetSortThermal(true);
  x2a8_.assign(CModelDataMP1(
      owner, CStaticResMPT(NGunUtilsMP1::get_asset_id_from_name(skSuitArmXRayNames[suit]), CScale3f(mScale)),
      CModelLightingDataMP1::Default()));
  x374_.assign(CModelDataMP1(
      owner, CStaticResMPT(NGunUtilsMP1::get_asset_id_from_name(skSuitArmThermalNames[suit]), CScale3f(mScale)),
      CModelLightingDataMP1::Default()));
  x374_->SetSortThermal(true);
  SetCurrentAreaId(mgr, mAreaId);
  x610_3_ = false;
}

void CGunWeaponMP1::SetCurrentAreaId(CStateManager& mgr, TAreaId area) {
  mAreaId = area;
  if (mSolidModelData.valid()) {
    mSolidModelData->SetCurrentAreaId(mgr, area);
  }
  if (x110_.valid()) {
    x110_->SetCurrentAreaId(mgr, area);
  }
  if (x1dc_.valid()) {
    x1dc_->SetCurrentAreaId(mgr, area);
  }
  if (x2a8_.valid()) {
    x2a8_->SetCurrentAreaId(mgr, area);
  }
  if (x374_.valid()) {
    x374_->SetCurrentAreaId(mgr, area);
  }
}

void CGunWeaponMP1::AddChargeMaterialEffect(const rstl::string& name, float start, float end) {
  if (mChargeEffects.size() < mChargeEffects.capacity() && mSolidModelData->HasAnimation()) {
    if (CChar* const chr = mSolidModelData->AnimationData()->GetChar()) {
      const int node = chr->GetNodeId(name, NAnim::kAS_Any);
      if (node != -1) {
        mChargeEffects.push_back(CGunChargeEffect{node, start, end, 0});
      }
    }
  }
}

void CGunWeaponMP1::AddChargeVisibilityEffect(const rstl::string& name) {
  if (mChargeEffects.size() < mChargeEffects.capacity() && mSolidModelData->HasAnimation()) {
    if (CChar* const chr = mSolidModelData->AnimationData()->GetChar()) {
      const int state = chr->GetStateId(name);
      if (state != -1) {
        mChargeEffects.push_back(CGunChargeEffect{state, 0.f, 1.f, 1});
      }
    }
  }
}

void CGunWeaponMP1::LoadProjectileData(CStateManager&) {
  for (int i = 0; i < 2; ++i) {
    CVector3f velocity = CVector3f::skZeroVector;
    const CWeaponDescription* const desc = mWeapons[i].GetLast();
    if (IElement* const element = desc->GetIVEC().get()) {
      element->GetConstValue(velocity);
    }
    mVelInfo.mVelocity.push_back(velocity);
    float turnRate = 0.f;
    if (IElement* const element = desc->GetTRAT().get()) {
      element->GetConstValue(turnRate);
    }
    mVelInfo.mTrat.push_back(turnRate);
    mVelInfo.mTargetHoming.push_back(desc->GetHOMG());
    if (velocity.GetZ() > 0.f) {
      mVelInfo.mVelocity[i] *= 60.f; // per second instead of per frame
    } else {
      mVelInfo.mVelocity[i] = CVector3f::skForwardVector;
    }
  }
}

bool CGunWeaponMP1::PlayPasAnim(SamusGun::EAnimationState state, CStateManager& mgr, CEntityMP1& entity, float) {
  switch (state) {
  case SamusGun::kAS_ComboFire:
    mGunController->EnterComboFire(mgr, mBeamId, entity);
    break;
  default:
    return false;
  case SamusGun::kAS_Wander:
    break;
  }
  return true;
}

bool CGunWeaponMP1::IsChargeAnimOver() const {
  return !(mEnableCharge && mSolidModelData->GetAnimationData()->IsAnimTimeRemaining(0.001f));
}

void CGunWeaponMP1::PlayAnim(SamusGun::ELegacyAnimType type, bool loop) {
  if (uint(type) < 12 && mLoaded) {
    CAnimDataMP1* const animData = mSolidModelData->AnimationData();
    const int anim =
        animData->FindFirstPASAnimation(CPASAnimParmData(SamusGun::kAS_LegacyAnim, CPASAnimParm::FromEnum(type)), 100.f)
            .second;
    animData->SetAnimation(CAnimPlaybackParmsMP1(
        anim, loop ? CAnimPlaybackParmsMP1::kL_Yes : CAnimPlaybackParmsMP1::kL_No, false));
  }
}

void CGunWeaponMP1::Reset(CStateManager&) {
  if (mLoaded) {
    mSolidModelData->AnimationData()->DisableLooping();
    if (mEnableCharge) {
      mEnableCharge = false;
    } else {
      mGunController->Reset();
    }
    if (mMuzzleEffectIdx != 0) {
      mMuzzleGenerators[int(mMuzzleEffectIdx)]->SetParticleEmission(false, CParticleGen::kR_Yes);
      mMuzzleGenerators[int(mMuzzleEffectIdx)]->EnableSystem(false);
    } else {
      mMuzzleFlash->Stop(NScriptEffect::kSB_Reset);
    }
    mMuzzleEffectIdx = 0;
  }
}

void CGunWeaponMP1::ActivateCharge(CStateManager& mgr, bool enable, bool) {
  if (mMuzzleEffectIdx != 0) {
    mMuzzleGenerators[int(mMuzzleEffectIdx)]->SetParticleEmission(false, CParticleGen::kR_Yes);
    mMuzzleGenerators[int(mMuzzleEffectIdx)]->EnableSystem(false);
  } else {
    mMuzzleFlash->Stop(NScriptEffect::kSB_Reset);
  }
  mMuzzleEffectIdx = enable;
  if (enable) {
    CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
    mMuzzleGenerators[int(mMuzzleEffectIdx)] = rstl::auto_ptr< CParticleGen >(NParticleUtilsMP1::elementgen_build(
        TLockedToken< CGenDescription >(mMuzzleEffects[1]), mSceneProxy,
        NParticleUtilsMP1::build_params(mgr, *player->GetOwnerGOC()->EntityGOC()->GetArea(), "GrappleArm_Muzzle",
                                        mParticleData.mData)));
  }
}

void CGunWeaponMP1::Update(IMP1EntityBaseGOC& owner, float dt, CStateManager& mgr) {
  if (!mLoaded) {
    if (mSceneProxy.get() == nullptr) {
      mSceneProxy = owner.EntityGOC()->GetArea()->GetSceneProxy();
      mParticleData.SetupProxy(mgr, owner);
    }
    if ((mLoadFlags & 0x1) == 0) {
      LoadGunModels(owner, mgr);
      mLoadFlags |= 0x1;
    }
    if ((mLoadFlags & 0x8) == 0) {
      mLoadFlags |= 0x8;
    }
    LoadFxIdle(dt, mgr, owner);
    if ((mLoadFlags & 0x1f) == 0x1f) {
      mLoaded = true;
    }
    return;
  }
  mSolidModelData->AdvanceAnimation(dt, mgr, *owner.EntityGOC()->GetArea());
  if (mSolidModelData->HasAnimation()) {
    if (CChar* const chr = mSolidModelData->AnimationData()->GetChar()) {
      chr->AdvanceEffects(dt, NParticle::DefaultUpdateFlags());
    }
  }
  const bool raining = GameLogicMP1(mgr).GetEnvFxManager()->IsEffectActive(NGameAreaMP1::kEFX_Rain);
  mSolidModelData->RequestSkinnedModelSurfaceData(CModelDataMP1::GetRenderingModel(mgr),
                                                  NModelSurfaceDataMPT::EGenerationState(raining));
  mGunController->Update(dt, mgr, *owner.EntityMP1());
  if (x610_3_) {
    LoadSuitArm(mgr, owner);
  }
  if (mSolidModelData->HasSkinnedModelSurfaceData(CModelDataMP1::GetRenderingModel(mgr))) {
    x618_ = mSolidModelData->SkinnedModelSurfaceData(CModelDataMP1::GetRenderingModel(mgr));
  }
}

void CGunWeaponMP1::LoadAnimations() {}

bool CGunWeaponMP1::IsAnimsLoaded() const { return true; }

void CGunWeaponMP1::LoadFxIdle(float dt, CStateManager& mgr, IMP1EntityBaseGOC& owner) {
  if ((mLoadFlags & 0x16) == 0x16) {
    return;
  }
  bool loaded = true;
  for (int i = 0; i < 2; ++i) {
    if (!mMuzzleEffects[i].TryToCache() || !mWeapons[i].TryToCache()) {
      loaded = false;
      break;
    }
  }
  for (int i = 0; i < 2; ++i) {
    if (!mFrozenEffects[i].TryToCache()) {
      loaded = false;
      break;
    }
  }
  if (!mXferEffect.TryToCache()) {
    loaded = false;
  }
  if (!x4c0_.TryToCache()) {
    loaded = false;
  }
  if (loaded) {
    if ((mLoadFlags & 0x2) == 0) {
      LoadMuzzleFx(dt, mgr, owner);
      mLoadFlags |= 0x2;
    }
    mLoadFlags |= 0x10;
    if ((mLoadFlags & 0x4) == 0) {
      LoadProjectileData(mgr);
      mLoadFlags |= 0x4;
    }
  }
}

void CGunWeaponMP1::PostRenderGunFx(const CStateManager& mgr, const CTransform4f&) {
  if (mLoaded) {
    if (mFrozenGenerator.get() != nullptr && mFrozenEffect != kFP_None) {
      NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mFrozenGenerator, 1.f);
    }
    if (!mChargeShotMuzzleFlash->IsFinished()) {
      NParticleUtilsMP1::render_particle_effect_module(mgr, *GameLogicMP1(mgr).RenderCommandState(),
                                                       *mChargeShotMuzzleFlash);
    }
  }
}

bool CGunWeaponMP1::IsChargeShotMuzzleFlashFinished() const { return mChargeShotMuzzleFlash->IsFinished(); }

void CGunWeaponMP1::UpdateGunFx(bool, float dt, CStateManager&, const CTransform4f& xf,
                                const rstl::ncrc_ptr< CSceneProxy >&) {
  if (mLoaded && mFrozenEffect != kFP_None) {
    if (mFrozenEffect == kFP_Thawed) {
      if (mFrozenGenerator->IsSystemDeletable()) {
        mFrozenEffect = kFP_None;
        mFrozenGenerator.reset();
      } else {
        NParticleUtilsMP1::elementgen_set_translation(*mFrozenGenerator, xf.GetTranslation());
        NParticleUtilsMP1::elementgen_set_orientation(*mFrozenGenerator, xf.GetRotation());
      }
    } else {
      NParticleUtilsMP1::elementgen_set_global_orientation_and_translation(*mFrozenGenerator, xf);
    }
    if (mFrozenGenerator.get() != nullptr) {
      mFrozenGenerator->Update(dt, NParticle::TUpdateFlags(1));
    }
  }
}

void CGunWeaponMP1::UpdateMuzzleFx(float dt, const CVector3f& scale, const CTransform4f& xf, bool emitting) {
  if (mMuzzleEffectIdx != 0) {
    const int idx = mMuzzleEffectIdx;
    NParticleUtilsMP1::elementgen_set_global_translation(static_cast< CElementGen& >(*mMuzzleGenerators[idx]),
                                                         mXf * xf.GetTranslation());
    NParticleUtilsMP1::elementgen_set_global_orientation(static_cast< CElementGen& >(*mMuzzleGenerators[idx]),
                                                         mXf * xf);
    NParticleUtilsMP1::elementgen_set_global_scale(static_cast< CElementGen& >(*mMuzzleGenerators[idx]), scale);
    mMuzzleGenerators[idx]->SetParticleEmission(emitting, CParticleGen::kR_Yes);
    mMuzzleGenerators[idx]->Update(dt, NParticle::TUpdateFlags(1));
  }
}

bool CGunWeaponMP1::IsMuzzleFlashFinished() const { return mMuzzleFlash->IsFinished(); }

void CGunWeaponMP1::UpdateMuzzleFlash(const CStateManager& mgr, float dt, const CVector3f& scale,
                                      const CTransform4f& xf) {
  mMuzzleFlash->SetScale(scale);
  mMuzzleFlash->SetupTransforms(mXf * xf);
  mMuzzleFlash->UpdateEffects(mgr, dt);
}

void CGunWeaponMP1::UpdateChargeShotMuzzleFlash(const CStateManager& mgr, float dt, const CVector3f& scale,
                                                const CTransform4f& xf) {
  mChargeShotMuzzleFlash->SetScale(scale);
  mChargeShotMuzzleFlash->SetupTransforms(mXf * xf);
  mChargeShotMuzzleFlash->UpdateEffects(mgr, dt);
}

void CGunWeaponMP1::EnableMuzzleFxRender(bool enable) {
  if (mMuzzleEffectIdx != 0) {
    mMuzzleGenerators[int(mMuzzleEffectIdx)]->EnableSystem(enable);
  }
}

CElementGen* CGunWeaponMP1::GetChargeMuzzleFx() const {
  return static_cast< CElementGen* >(mMuzzleGenerators[1].get());
}

float CGunWeaponMP1::GetMuzzleFxHeat() const { return mBeamId == CPlayerStateMP1::kBI_Ice ? 0.1f : 1.f; }

void CGunWeaponMP1::DrawMuzzleFx(const CStateManager& mgr) const {
  if (mLoaded && (mMuzzleEffectIdx == 0 || mMuzzleGenerators[int(mMuzzleEffectIdx)].get() != nullptr)) {
    if (mBeamId != CPlayerStateMP1::kBI_Ice &&
        GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay) {
      CGameRenderCommandState& state = *GameLogicMP1(mgr).RenderCommandState();
      if (mMuzzleEffectIdx != 0) {
        NParticleUtilsMP1::render_particle(mgr, state, *mMuzzleGenerators[int(mMuzzleEffectIdx)], 1.f);
      } else {
        NParticleUtilsMP1::render_particle_effect_module(mgr, state, *mMuzzleFlash);
      }
    } else {
      CGameRenderCommandState& state = *GameLogicMP1(mgr).RenderCommandState();
      if (mMuzzleEffectIdx != 0) {
        NParticleUtilsMP1::render_particle(mgr, state, *mMuzzleGenerators[int(mMuzzleEffectIdx)], GetMuzzleFxHeat());
      } else {
        NParticleUtilsMP1::render_particle_effect_module(mgr, state, *mMuzzleFlash);
      }
    }
  }
}

void CGunWeaponMP1::SetHeatVisualLevel(float level) {
  CSkinnedModelSceneNodeProxyMP1* const normal = mSolidModelData->PickAnimatedModelProxy(NModelDataMP1::kWM_Normal);
  CSkinnedModelSceneNodeProxyMP1* const hot = mSolidModelData->PickAnimatedModelProxy(NModelDataMP1::kWM_ThermalHot);
  if (hot != nullptr && normal != hot) {
    hot->AddMaterialVariableData(NMaterialInstance::CVariableData(skHeatKey, level));
  }
}

void CGunWeaponMP1::UpdateChargeEffects(float t) {
  if (mSolidModelData->HasAnimation()) {
    if (CChar* const chr = mSolidModelData->AnimationData()->GetChar()) {
      for (const CGunChargeEffect& effect : mChargeEffects) {
        effect.Update(*chr, t);
      }
    }
  }
}

void CGunWeaponMP1::PreRenderGunFx(const CStateManager&, const CTransform4f&) {}

void CGunWeaponMP1::PreRender(const CStateManager&, const CTransform4f& xf) {
  if (x618_.get() != nullptr && mRainSplashGenerator != nullptr && mRainSplashGenerator->IsRaining() &&
      x618_->IsReady()) {
    if (const CChar* const chr = mSolidModelData->GetAnimationData()->GetChar()) {
      const CAnimRenderDataRef& renderData = chr->GetRender()->GetRenderData();
      if (renderData.Get() != nullptr) {
        mRainSplashGenerator->GeneratePoints(x618_, xf * CTransform4f::Scale(mScale), renderData);
      }
    }
  }
}

static inline SGunRainParams rain_system_params(const NMaterialRainMPT::SRainMaterialParams& rain) {
  const float(&r)[3][3] = rain.mRotation;
  return SGunRainParams{CVector3f(r[0][0], r[0][1], r[0][2]), CVector3f(r[1][0], r[1][1], r[1][2]),
                           CVector3f(r[2][0], r[2][1], r[2][2]), rain.mIntensity * rain.x4_, float(rain.x8_)};
}

void CGunWeaponMP1::Draw(const CStateManager& mgr, const CTransform4f& xf, const CModelFlagsMPT& flags,
                         TDrawFlags drawFlags) const {
  if (!mLoaded) {
    return;
  }
  CTransform4f elbowXf = xf * mSolidModelData->GetScaledLocatorTransform(rstl::string_l("elbow"));
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerStateMP1::EPlayerVisorMP1 visor = logic.GetPlayerState()->GetCurrentVisor();
  if (drawFlags.GetBits() & kDF_SuitArm) {
    const CVector3f elbow = elbowXf.GetTranslation();
    const CVector3f back = elbow - elbowXf.GetColumn(2) * 0.4f;
    const CVector3f edge = back + elbowXf.GetColumn(1) * 0.26f;
    const CVector3f bottom = mgr.DisplayManager()->ConvertToWorldSpace(mgr, CVector3f(0.f, -1.f, 0.f));
    const float above = CVector3f::Dot(elbowXf.GetColumn(1), bottom - edge);
    if (above < 0.f) { // the arm's end would show
      const CVector3f end = back + elbowXf.GetColumn(1) * above;
      elbowXf = CTransform4f::LookAt(elbow, elbow + (elbow - end), CVector3f::skUpVector, 1.9073486e-06f);
    }
  }
  if (logic.GetThermalFlag() != 0 || mBeamId == CPlayerStateMP1::kBI_Ice) {
    if (x610_4_) {
      DrawHologram(mgr, xf, flags);
    } else if (is_combat_or_scan(visor) && x660_.mIntensity > 1.1920929e-07f) {
      DrawGunWithRain(mgr, xf, flags);
    } else {
      const CModelFlagsMPT gunFlags = visor == CPlayerStateMP1::kPV_XRay ? skXRayFlags : flags;
      mSolidModelData->Render(*logic.RenderCommandState(), mgr, xf, gunFlags, nullptr);
      if ((drawFlags.GetBits() & 2) && is_combat_or_scan(visor)) {
        const CModelFlagsMPT silhouetteFlags =
            CModelFlagsMPT::Normal().WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_DepthRangeMiddle));
        CGameRenderCommandState& state = *logic.RenderCommandState();
        mSolidModelData->RenderSilhouette(state, CModelDataMP1::GetRenderingModel(mgr), xf,
                                          NRenderSilhouette::ESilhouetteType(0), silhouetteFlags);
      }
    }
    if (drawFlags.GetBits() & kDF_SuitArm) {
      const rstl::optional_object< CModelDataMP1 >& arm = visor == CPlayerStateMP1::kPV_XRay ? x2a8_ : x1dc_;
      if (arm.valid()) {
        arm->Render(*logic.RenderCommandState(), mgr, elbowXf, flags, nullptr);
      }
    }
  } else {
    const float alpha = flags.GetColor().GetAlpha();
    const CColor4f heat(alpha, alpha, alpha, 1.f);
    const CColor4f bias(0.2509804f, 0.2509804f, 0.2509804f, 1.f);
    if (x610_4_) {
      DrawHologram(mgr, xf, flags);
    } else {
      SModelThermalParams params = SModelThermalParams::DefaultOverride();
      const CSkinnedModelSceneNodeProxyMP1* const normal =
          mSolidModelData->PickAnimatedModelProxy(NModelDataMP1::kWM_Normal);
      const CSkinnedModelSceneNodeProxyMP1* const hot =
          mSolidModelData->PickAnimatedModelProxy(NModelDataMP1::kWM_ThermalHot);
      if (hot != nullptr && hot != normal) {
        params = SModelThermalParams::DefaultOriginal();
      }
      params.mHeat = heat.GetRed();
      params.mBias = bias.GetRed();
      CGameRenderCommandState& state = *logic.RenderCommandState();
      mSolidModelData->RenderThermal(state, xf, params, CModelFlagsMPT::Normal());
    }
    if ((drawFlags.GetBits() & kDF_SuitArm) && x374_.valid()) {
      CGameRenderCommandState& state = *logic.RenderCommandState();
      x374_->RenderThermal(state, elbowXf, heat, bias, CModelFlagsMPT::Normal());
    }
  }
  if (mRainSplashGenerator != nullptr && mRainSplashGenerator->IsRaining()) {
    mRainSplashGenerator->Render(mgr, xf);
  }
}

void CGunWeaponMP1::DrawHologram(const CStateManager& mgr, const CTransform4f& xf, const CModelFlagsMPT& flags) const {
  if (mLoaded) {
    const CModelFlagsMPT holoFlags =
        GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_XRay ? skXRayFlags : flags;
    x110_->RenderSolid(*GameLogicMP1(mgr).RenderCommandState(), NModelDataMP1::kWM_Normal, xf, false, holoFlags);
  }
}

void CGunWeaponMP1::DrawGunWithRain(const CStateManager& mgr, const CTransform4f& xf,
                                    const CModelFlagsMPT& flags) const {
  if (mLoaded && mSolidModelData.valid()) {
    CGameRenderCommandState& state = *GameLogicMP1(mgr).RenderCommandState();
    SGunRenderParams params;
    params.mHologram = false;
    params.mRain = rain_system_params(x660_);
    mSolidModelData->RenderGun(state, CModelDataMP1::GetRenderingModel(mgr), xf, params, flags);
  }
}

void CGunWeaponMP1::DrawUpperArmForTransition(const CStateManager& mgr, const CTransform4f& xf,
                                              const CModelFlagsMPT& flags) const {
  if (mLoaded) {
    const CTransform4f elbowXf = xf * mSolidModelData->GetScaledLocatorTransform(rstl::string_l("elbow"));
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    const rstl::optional_object< CModelDataMP1 >& arm =
        logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_XRay ? x2a8_ : x1dc_;
    if (arm.valid()) {
      arm->Render(*logic.RenderCommandState(), mgr, elbowXf, flags, nullptr);
    }
  }
}

void CGunWeaponMP1::DrawHologramTransition(const CStateManager& mgr, const CTransform4f& xf, const CVector3f& normal,
                                           const CVector3f& point) const {
  if (mLoaded && mSolidModelData.valid() && x110_.valid()) {
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    CGameRenderCommandState& state = *logic.RenderCommandState();
    const CPlayerStateMP1::EPlayerVisorMP1 visor = logic.GetPlayerState()->GetCurrentVisor();
    const NModelDataMP1::EWhichModel which = CModelDataMP1::GetRenderingModel(mgr);
    const float distance = CVector3f::Dot(point, normal);
    SGunRenderParams params;
    params.mHologram = false;
    params.mClipPlane = CVector4f(-normal.GetX(), -normal.GetY(), -normal.GetZ(), -distance);
    if (is_combat_or_scan(visor) && x660_.mIntensity > 1.1920929e-07f) {
      params.mRain = rain_system_params(x660_);
    }
    mSolidModelData->RenderGun(state, which, xf, params,
                               visor == CPlayerStateMP1::kPV_XRay ? skXRayFlags : CModelFlagsMPT::Normal());
    params.mHologram = true;
    params.mRain.clear();
    params.mClipPlane = CVector4f(normal.GetX(), normal.GetY(), normal.GetZ(), distance);
    x110_->RenderGun(state, which, xf, params, CModelFlagsMPT::Normal());
  }
}

void CGunWeaponMP1::Fire(float dt, bool underwater, float chargeFactor1, float chargeFactor2,
                         CPlayerStateMP1::EChargeStage chargeState, const CTransform4f& xf, CStateManager& mgr,
                         CEntityMP1& entity, TUniqueId homingTarget, float scale) {
  const CDamageInfoMP1 damage = GetDamageInfo(mgr, chargeState, chargeFactor1);
  const bool charged = chargeState != CPlayerStateMP1::kCS_Normal;
  const CVector3f shotScale = charged ? CVector3f(chargeFactor2, chargeFactor2, chargeFactor2) : CVector3f(1.f, 1.f, 1.f);
  const uint particleOpts =
      charged && !(__builtin_fabsf(chargeFactor1 - 1.f) < 1e-05f) ? uint(CWeaponMP1::kPA_ParticleOPTS) : 0;
  const uint attribs = particleOpts | CWeaponMP1::kPA_ArmCannon | (charged ? uint(CWeaponMP1::kPA_Charged) : 0);
  const TUniqueId id = CEnergyProjectileMP1GOC::CreateEnergyProjectileGameObject(
      true, mgr, mWeapons[chargeState], mWeaponType, xf, mPlayerMaterial, damage, mPlayerId, entity.GetArea()->GetId(),
      homingTarget, attribs, underwater, shotScale, rstl::optional_object< TLockedToken< CGenDescription > >(),
      rstl::optional_object< TLockedToken< CParticleElectric2Description > >(), CObjectId::Invalid(), false, 1.f);
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (CEnergyProjectileMP1* const projectile = TCastToPtr< CEnergyProjectileMP1 >(logic.ObjectById(id))) {
    projectile->SetMinTimeForWater(scale);
    const rstl::optional_object< int > ricochets = GetProjectileRicochetCountOverride();
    if (ricochets.valid()) {
      projectile->SetRemainingRicochetCount(*ricochets);
    }
    projectile->Think(dt, mgr);
  }
  if (charged) {
    mEnableCharge = true;
    logic.GetCameraManager()->AddCameraShaker(mgr, CCameraShakeDataMP1::skSoftRecoil, false, false);
    mChargeShotMuzzleFlash->Start(*entity.GetOwnerGOC()->EntityGOC(), mgr, NScriptEffect::kSB_Restart,
                                  mParticleData.mData, 2);
    if (uint(mBeamId) < 5) {
      static const CDataEnumValue skRumbles[] = {
          CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("861bad46-52f2-412b-bf0c-baf1c572f9da")),
          CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("64f79da1-958a-4d98-a8ff-4d55327791ed")),
          CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("7944421c-b9f4-4526-ab65-5bb9f34a5582")),
          CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("8d5b9444-2c3c-42de-b62a-2deffae31e5e")),
          CDataEnumValue::Invalid()};
      mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, skRumbles[mBeamId], 1.f);
    }
  } else {
    StartMuzzleFlash(mgr, entity);
  }
  CAnimDataMP1* const animData = mSolidModelData->AnimationData();
  animData->SetAnimation(
      CAnimPlaybackParmsMP1(GetShootAnimId(*animData, chargeState), CAnimPlaybackParmsMP1::kL_No, false));
}

CDamageInfoMP1 CGunWeaponMP1::GetDamageInfo(CStateManager& mgr, CPlayerStateMP1::EChargeStage chargeState,
                                            float chargeFactor) {
  const SWeaponInfoMP1& info = GetWeaponInfo();
  if (chargeState == CPlayerStateMP1::kCS_Normal) {
    return NGunUtilsMP1::ModifyDamageInfo(info.mNormal, mgr);
  }
  CDamageInfoMP1 charged(info.mCharged.GetWeaponMode(), info.mCharged.GetDamage() * chargeFactor,
                         info.mCharged.GetRadius() * chargeFactor, info.mCharged.GetKnockBackPower() * chargeFactor,
                         CObjectId::Invalid(), 1.f, CDataEnumValue::Invalid(), false);
  charged.SetRadiusDamage(info.mCharged.GetRadiusDamage() * chargeFactor);
  return NGunUtilsMP1::ModifyDamageInfo(charged, mgr);
}

void CGunWeaponMP1::StartMuzzleFlash(CStateManager& mgr, CEntityMP1& entity) {
  mMuzzleFlash->Start(*entity.GetOwnerGOC()->EntityGOC(), mgr, NScriptEffect::kSB_Restart, mParticleData.mData,
                      mBeamId == CPlayerStateMP1::kBI_Phazon ? 1 : 3);
}

int CGunWeaponMP1::GetShootAnimId(const CAnimDataMP1& animData, CPlayerStateMP1::EChargeStage chargeState) const {
  return animData
      .FindFirstPASAnimation(
          CPASAnimParmData(SamusGun::kAS_Shoot, CPASAnimParm::FromEnum(chargeState == CPlayerStateMP1::kCS_Charged)),
          100.f)
      .second;
}

void CGunWeaponMP1::ReturnToDefault(CStateManager& mgr, CEntityMP1& entity) {
  mGunController->ReturnToDefault(mgr, entity, 0.f, false);
}

int CGunWeaponMP1::GetFreeLookSetId() const {
  return mGunController.get() != nullptr ? mGunController->GetFreeLookSetId() : -1;
}

bool CGunWeaponMP1::ComboFireOver() const { return mGunController->IsComboOver(); }

void CGunWeaponMP1::EnterFidget(CStateManager& mgr, CEntityMP1& entity, SamusGun::EFidgetType type, int animSet) {
  mGunController->EnterFidget(mgr, type, mBeamId, animSet, entity);
}

CAABox CGunWeaponMP1::GetBounds() const {
  if (mSolidModelData.valid()) {
    return mSolidModelData->GetBounds();
  }
  return CAABox(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f));
}

CAABox CGunWeaponMP1::GetBounds(const CTransform4f& xf) const {
  if (mSolidModelData.valid()) {
    return mSolidModelData->GetBounds(xf);
  }
  return CAABox(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f));
}

void CGunWeaponMP1::Load(CStateManager&, EDefaultAnim anim) {
  mDefaultAnim = anim;
  mFrozenEffect = kFP_None;
  mFrozenGenerator.reset();
  x4c0_.Lock();
  for (int i = 0; i < mMuzzleEffects.size(); ++i) {
    mMuzzleEffects[i].Lock();
  }
  for (int i = 0; i < mWeapons.size(); ++i) {
    mWeapons[i].Lock();
  }
  for (int i = 0; i < mFrozenEffects.size(); ++i) {
    mFrozenEffects[i].Lock();
  }
  mXferEffect.Lock();
}

void CGunWeaponMP1::Unload(CStateManager&, const rstl::ncrc_ptr< CSceneProxy >&) {
  mLoadFlags = 0;
  mFrozenEffect = kFP_None;
  mSolidModelData.clear();
  x110_.clear();
  x1dc_.clear();
  x2a8_.clear();
  x374_.clear();
  mGunController.reset();
  mRainSplashGenerator = nullptr;
  mFrozenGenerator.reset();
  FreeResPools();
  mLoaded = false;
}

void CGunWeaponMP1::FreeResPools() {
  x4c0_.UnlockAndForget();
  for (int i = 0; i < 2; ++i) {
    mMuzzleEffects[i].UnlockAndForget();
  }
  for (int i = 0; i < 2; ++i) {
    mFrozenEffects[i].UnlockAndForget();
  }
  mXferEffect.UnlockAndForget();
  mMuzzleGenerators = rstl::reserved_vector< rstl::auto_ptr< CParticleGen >, 2 >();
  mMuzzleFlash.reset();
  mChargeShotMuzzleFlash.reset();
  mVelInfo.mVelocity.clear();
  mVelInfo.mTargetHoming.clear();
  mVelInfo.mTrat.clear();
}

bool CGunWeaponMP1::IsLoaded() const { return mLoaded; }

void CGunWeaponMP1::AsyncLoadFidget(CStateManager& mgr, SamusGun::EFidgetType type, int animSet) {
  mGunController->LoadFidgetAnimAsync(mgr, type, mBeamId, animSet);
}

void CGunWeaponMP1::UnLoadFidget() { mGunController->Fidget().UnLoadAnim(); }

bool CGunWeaponMP1::IsFidgetLoaded() { return mGunController->Fidget().IsAnimLoaded(); }

void CGunWeaponMP1::Freeze(CStateManager& mgr, IMP1EntityBaseGOC& owner, EFreezePhase phase) {
  if ((phase == kFP_Frozen && mFrozenEffect != kFP_Frozen) || (phase == kFP_Thawed && mFrozenEffect != kFP_Thawed)) {
    mFrozenGenerator.reset(NParticleUtilsMP1::elementgen_build(
        TLockedToken< CGenDescription >(mFrozenEffects[phase == kFP_Frozen ? 0 : 1]), mSceneProxy,
        NParticleUtilsMP1::build_params(mgr, *owner.EntityGOC()->GetArea(), "GunWeaponMP1_Freeze",
                                        mParticleData.mData)));
    NParticleUtilsMP1::elementgen_set_global_scale(*mFrozenGenerator, mScale);
  }
  mFrozenEffect = phase;
}

void CGunWeaponMP1::UpdateRain(const CEnvFxManagerMP1& envFx, float dt) {
  const bool raining = envFx.IsEffectActiveAtPosition(NGameAreaMP1::kEFX_Rain, mXf.GetTranslation());
  NMaterialRainMPT::update_rain_params(raining, true, dt, mXf, x660_);
}

rstl::optional_object< int > CGunWeaponMP1::GetProjectileRicochetCountOverride() const {
  return rstl::optional_object< int >();
}

void CGunWeaponMP1::EnableFx(bool) {}

void CGunWeaponMP1::EnableSecondaryFx(CStateManager&, ESecondaryFxType type, const rstl::ncrc_ptr< CSceneProxy >&) {
  mEnabledSecondaryEffect = type;
}
