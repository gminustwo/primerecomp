#include "MetroidPrime/Weapons/CWaveBeamMP1.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CEnergyProjectileMP1GOC.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CGunWeaponMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "MetroidPrime/Weapons/NGunUtilsMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"

static const CObjectId* const skFireSounds[] = {&NMP1AudioSounds::SFXsam_a_wavfire_00_oneshot,
                                                &NMP1AudioSounds::SFXsam_a_wavchfir_00_oneshot};

const float CWaveBeamMP1::kAngleStep = 120.f;

CWaveBeamMP1::CWaveBeamMP1(const CStateManager& mgr, const CObjectId& ancsId, EWeaponType type,
                           IMP1EntityBaseGOC& owner, EMaterialTypesMP1 playerMaterial, const CVector3f& scale)
: CGunWeaponMP1(mgr, ancsId, type, owner, playerMaterial, scale)
, mWaveBeam(NParticleUtilsMP1::build_weapon_description_by_name("WaveBeam"))
, mWave2nd1(NParticleUtilsMP1::electric2_build_description("Wave2ndElec2_1"))
, mWave2nd2(NParticleUtilsMP1::electric2_build_description("Wave2ndElec2_2"))
, mWave2nd3(NParticleUtilsMP1::build_gen_description_by_name("Wave2nd_3"))
, mEffectTimer(0.f)
, mBeamLoaded(false)
, mEffectTimerActive(false) {}

CWaveBeamMP1::~CWaveBeamMP1() {}

void CWaveBeamMP1::ReInitVariables(CStateManager&, const rstl::ncrc_ptr< CSceneProxy >&) {
  mEffectTimer = 0.f;
  mChargeElec.reset();
  mChargeFx.reset();
  mBeamLoaded = false;
  mEffectTimerActive = false;
  mEnabledSecondaryEffect = kSFT_None;
}

void CWaveBeamMP1::PostRenderGunFx(const CStateManager& mgr, const CTransform4f& xf) {
  if (mEnabledSecondaryEffect != kSFT_None) {
    if (mChargeFx.get() != nullptr) {
      NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mChargeFx, 1.f);
    }
    if (mChargeElec.get() != nullptr) {
      NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mChargeElec, 1.f);
    }
  }
  CGunWeaponMP1::PostRenderGunFx(mgr, xf);
}

void CWaveBeamMP1::UpdateGunFx(bool shotSmoke, float dt, CStateManager& mgr, const CTransform4f& xf,
                               const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (mEnabledSecondaryEffect != kSFT_None) {
    if (mEffectTimerActive && mEffectTimer < 0.f) {
      mEnabledSecondaryEffect = kSFT_None;
      mEffectTimer = 0.f;
      mEffectTimerActive = false;
    } else {
      if (mChargeFx.get() != nullptr) {
        NParticleUtilsMP1::elementgen_set_global_translation(*mChargeFx, mXf * xf.GetTranslation());
        NParticleUtilsMP1::elementgen_set_global_orientation(*mChargeFx, mXf * xf.GetRotation());
        mChargeFx->Update(dt, NParticle::TUpdateFlags(1));
      }
      if (mChargeElec.get() != nullptr) {
        mChargeElec->SetExternalTranslation(mXf * xf.GetTranslation());
        mChargeElec->SetExternalRotation(CQuaternion::FromMatrix(mXf * xf.GetRotation()));
        mChargeElec->Update(dt, NParticle::TUpdateFlags(1));
      }
    }
    if (mEffectTimerActive && mEffectTimer > 0.f) {
      mEffectTimer -= dt;
    }
  }
  if (mChargeFx.get() != nullptr) {
    mChargeFx->EnableSystem(mEnabledSecondaryEffect != kSFT_None);
  }
  if (mChargeElec.get() != nullptr) {
    mChargeElec->EnableSystem(mEnabledSecondaryEffect != kSFT_None);
  }
  CGunWeaponMP1::UpdateGunFx(shotSmoke, dt, mgr, xf, scene);
}

void CWaveBeamMP1::Update(IMP1EntityBaseGOC& owner, float dt, CStateManager& mgr) {
  CGunWeaponMP1::Update(owner, dt, mgr);
  if (IsLoaded()) {
    if (mDormantProjectiles.size() != mDormantProjectiles.capacity()) {
      mDormantProjectiles.push_back(CreateDormantEnergyProjectile(mgr));
    }
    return;
  }
  if (CGunWeaponMP1::IsLoaded() && !mBeamLoaded) {
    mBeamLoaded = mWave2nd1.TryToCache() && mWave2nd2.TryToCache() && mWave2nd3.TryToCache() && mWaveBeam.TryToCache();
  }
}

TUniqueId CWaveBeamMP1::CreateDormantEnergyProjectile(CStateManager& mgr) {
  return CEnergyProjectileMP1GOC::CreateEnergyProjectileGameObject(
      false, mgr, mWeapons[0], mWeaponType, CTransform4f::skIdentity, mPlayerMaterial, CDamageInfoMP1(), mPlayerId,
      GameLogicMP1(mgr).GetPlayer()->GetArea()->GetId(), kInvalidUniqueId, CWeaponMP1::kPA_ArmCannon, false,
      CVector3f(1.f, 1.f, 1.f), rstl::optional_object< TLockedToken< CGenDescription > >(),
      rstl::optional_object< TLockedToken< CParticleElectric2Description > >(), CObjectId::Invalid(), false, 4.f);
}

void CWaveBeamMP1::Fire(float dt, bool underwater, float chargeFactor1, float chargeFactor2,
                        CPlayerStateMP1::EChargeStage chargeState, const CTransform4f& xf, CStateManager& mgr,
                        CEntityMP1& entity, TUniqueId homingTarget, float) {
  if (chargeState != CPlayerStateMP1::kCS_Normal) {
    CGunWeaponMP1::Fire(dt, underwater, chargeFactor1, chargeFactor2, chargeState, xf, mgr, entity, homingTarget, 0.f);
    mEnableCharge = true;
  } else {
    while (mDormantProjectiles.size() != mDormantProjectiles.capacity()) {
      mDormantProjectiles.push_back(CreateDormantEnergyProjectile(mgr));
    }
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    const float angle = entity.Area()->Random().Float() * 360.f;
    StartMuzzleFlash(mgr, entity);
    int i = 0;
    for (const TUniqueId id : mDormantProjectiles) {
      const CTransform4f shotXf = xf * CTransform4f::RotateZ(CRelAngle::FromDegrees((angle + float(i)) * kAngleStep));
      if (CEnergyProjectileMP1* const projectile = TCastToPtr< CEnergyProjectileMP1 >(logic.ObjectById(id))) {
        projectile->SetActive(true);
        projectile->ReInitTransform(shotXf);
        const CDamageInfoMP1 damage = GetDamageInfo(mgr, CPlayerStateMP1::kCS_Normal, chargeFactor1);
        projectile->OrigDamageInfo() = damage;
        projectile->CurrentDamageInfo() = damage;
        projectile->SetUnderwater(underwater);
        projectile->SetHomingTargetId(homingTarget);
        projectile->Think(dt, mgr);
      }
      ++i;
    }
    mDormantProjectiles.clear();
  }
  NGunUtilsMP1::PlaySfx(*skFireSounds[chargeState], *entity.GetOwnerGOC(), underwater, false, 0x4a);
  CAnimDataMP1* const animData = mSolidModelData->AnimationData();
  animData->SetAnimation(
      CAnimPlaybackParmsMP1(GetShootAnimId(*animData, chargeState), CAnimPlaybackParmsMP1::kL_No, false));
}

void CWaveBeamMP1::Load(CStateManager& mgr, EDefaultAnim anim) {
  CGunWeaponMP1::Load(mgr, anim);
  mWave2nd1.Lock();
  mWave2nd2.Lock();
  mWave2nd3.Lock();
  mWaveBeam.Lock();
}

void CWaveBeamMP1::Unload(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene) {
  CGunWeaponMP1::Unload(mgr, scene);
  mWaveBeam.UnlockAndForget();
  mWave2nd3.UnlockAndForget();
  mWave2nd2.UnlockAndForget();
  mWave2nd1.UnlockAndForget();
  ReInitVariables(mgr, scene);
}

bool CWaveBeamMP1::IsLoaded() const { return CGunWeaponMP1::IsLoaded() && mBeamLoaded; }

void CWaveBeamMP1::EnableSecondaryFx(CStateManager& mgr, ESecondaryFxType type,
                                     const rstl::ncrc_ptr< CSceneProxy >& scene) {
  switch (type) {
  case kSFT_None:
    mEnabledSecondaryEffect = kSFT_None;
    break;
  case kSFT_CancelCharge:
    if (mEnabledSecondaryEffect == kSFT_None) {
      break;
    }
    // fallthrough
  default:
    if (mEnabledSecondaryEffect != kSFT_ToCombo) {
      CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
      mChargeElec.reset(NParticleUtilsMP1::electric2_build(
          scene, TLockedToken< CParticleElectric2Description >(type == kSFT_Charge ? mWave2nd1 : mWave2nd2),
          NParticleUtilsMP1::build_params(mgr, *player->GetOwnerGOC()->EntityGOC()->GetArea(), "WaveBeamMP1",
                                          mParticleData.mData),
          false));
      mChargeElec->SetExternalScale(mScale);
    }
    switch (type) {
    case kSFT_Charge:
      mChargeFx.reset();
      break;
    case kSFT_CancelCharge:
      if (mEnabledSecondaryEffect != kSFT_CancelCharge) {
        mEffectTimerActive = true;
        mEffectTimer = 3.f;
        if (mChargeFx.get() != nullptr) {
          mChargeFx->SetParticleEmission(false, CParticleGen::kR_Yes);
        }
      }
      break;
    case kSFT_ToCombo: {
      CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
      mChargeFx.reset(NParticleUtilsMP1::elementgen_build(
          TLockedToken< CGenDescription >(mWave2nd3), scene,
          NParticleUtilsMP1::build_params(mgr, *player->GetOwnerGOC()->EntityGOC()->GetArea(), "WaveBeamMP1",
                                          mParticleData.mData)));
      NParticleUtilsMP1::elementgen_set_global_scale(*mChargeFx, mScale);
      mEffectTimer = 0.f;
      mEffectTimerActive = true;
      break;
    }
    default:
      break;
    }
    mEnabledSecondaryEffect = type;
    break;
  }
}
