#include "MetroidPrime/Weapons/CIceBeamMP1.hpp"

#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Weapons/CGunWeaponMP1.hpp"
#include "MetroidPrime/Weapons/NGunUtilsMP1.hpp"
#include "rstl/ncrc_ptr.hpp"

static const CObjectId* const skFireSounds[] = {&NMP1AudioSounds::SFXsam_a_icefire_00_oneshot,
                                                &NMP1AudioSounds::SFXsam_a_icechfir_00_oneshot};

CIceBeamMP1::CIceBeamMP1(const CStateManager& mgr, const CObjectId& ancsId, EWeaponType type, IMP1EntityBaseGOC& owner,
                         EMaterialTypesMP1 playerMaterial, const CVector3f& scale)
: CGunWeaponMP1(mgr, ancsId, type, owner, playerMaterial, scale)
, mIceSmoke(NParticleUtilsMP1::build_gen_description_by_name("IceSmoke"))
, mIce2nd1(NParticleUtilsMP1::build_gen_description_by_name("Ice2nd_1"))
, mIce2nd2(NParticleUtilsMP1::build_gen_description_by_name("Ice2nd_2"))
, mShellPulse(0.f)
, mShellPulseRises(true)
, mBeamLoaded(false)
, mInEndFx(false) {
  if (const CObjectTag* const tag = gpResourceFactory->GetResourceIdByName("Ice2nd_2_SFX")) {
    mEndFxSound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, tag->GetId(),
                                                                    owner.GetEntityMP1()->GetArea()->GetAssetId());
  }
}

CIceBeamMP1::~CIceBeamMP1() {}

void CIceBeamMP1::ReInitVariables(CStateManager&, const rstl::ncrc_ptr< CSceneProxy >&) {
  mSmokeGen.reset();
  mChargeFx.reset();
  mBeamLoaded = false;
  mInEndFx = false;
  mEnabledSecondaryEffect = kSFT_None;
}

void CIceBeamMP1::PreRenderGunFx(const CStateManager& mgr, const CTransform4f&) {
  if (mSolidModelData.valid()) {
    CSkinnedModelSceneNodeProxyMP1* const model =
        mSolidModelData->PickAnimatedModelProxy(CModelDataMP1::GetRenderingModel(mgr));
    if (model != nullptr) {
      static const uint skIceShellSet = NMaterialInstance::generate_material_set_hash(rstl::string_l("gun_ice_shell"));
      static const NMaterialInstance::CVariableBindingKey skKey =
          NMaterialInstance::CVariableBindingKey::Generate(skIceShellSet, CFourCC('TNII'));
      const NMaterialInstance::CVariableBindingKey key = skKey;
      model->AddMaterialVariableData(NMaterialInstance::CVariableData(key, (mShellPulse + mShellPulse) * 7.f + 3.f));
    }
  }
}

void CIceBeamMP1::PostRenderGunFx(const CStateManager& mgr, const CTransform4f& xf) {
  if (mSmokeGen.get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mSmokeGen, 1.f);
  }
  if (mEnabledSecondaryEffect != kSFT_None && mChargeFx.get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mChargeFx, 1.f);
  }
  CGunWeaponMP1::PostRenderGunFx(mgr, xf);
}

void CIceBeamMP1::UpdateGunFx(bool shotSmoke, float dt, CStateManager& mgr, const CTransform4f& xf,
                              const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (mSmokeGen.get() != nullptr) {
    const CTransform4f locator = mSolidModelData->GetScaledLocatorTransform(rstl::string_l(skMuzzleLocator));
    NParticleUtilsMP1::elementgen_set_translation(*mSmokeGen, mXf * locator.GetTranslation());
    NParticleUtilsMP1::elementgen_set_orientation(*mSmokeGen, mXf * locator.GetRotation().AsOrthonormalized());
    mSmokeGen->Update(dt, NParticle::TUpdateFlags(1));
  }
  if (mChargeFx.get() != nullptr) {
    if (mInEndFx && mChargeFx->IsSystemDeletable()) {
      mEnabledSecondaryEffect = kSFT_None;
      mChargeFx.reset();
      mEndFxHandle.Stop();
      mEndFxHandle.SetNull();
    }
    if (mEnabledSecondaryEffect != kSFT_None) {
      if (mInEndFx) {
        NParticleUtilsMP1::elementgen_set_translation(*mChargeFx, mXf * xf.GetTranslation());
        NParticleUtilsMP1::elementgen_set_orientation(*mChargeFx, mXf * xf.GetRotation());
      } else {
        NParticleUtilsMP1::elementgen_set_global_orientation_and_translation(*mChargeFx, mXf * xf);
      }
      mChargeFx->Update(dt, NParticle::TUpdateFlags(1));
    }
  }
  mShellPulse = CMath::Clamp(0.f, mShellPulse + (mShellPulseRises ? dt : -dt), 0.5f);
  if (__builtin_fabsf(mShellPulseRises ? mShellPulse - 0.5f : mShellPulse) < 1e-05f) {
    mShellPulseRises = !mShellPulseRises;
  }
  CGunWeaponMP1::UpdateGunFx(shotSmoke, dt, mgr, xf, scene);
}

void CIceBeamMP1::Update(IMP1EntityBaseGOC& owner, float dt, CStateManager& mgr) {
  CGunWeaponMP1::Update(owner, dt, mgr);
  if (!mBeamLoaded) {
    CGameArea& area = *owner.EntityGOC()->GetArea();
    mBeamLoaded = mIceSmoke.TryToCache() && mIce2nd1.TryToCache() && mIce2nd2.TryToCache();
    if (mBeamLoaded) {
      mSmokeGen.reset(NParticleUtilsMP1::elementgen_build(
          TLockedToken< CGenDescription >(mIceSmoke), area.GetSceneProxy(),
          NParticleUtilsMP1::build_params(mgr, *owner.EntityGOC()->GetArea(), &owner, mParticleData.mData)));
      NParticleUtilsMP1::elementgen_set_global_scale(*mSmokeGen, mScale);
      mSmokeGen->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
  }
}

void CIceBeamMP1::Fire(float dt, bool underwater, float chargeFactor1, float chargeFactor2,
                       CPlayerStateMP1::EChargeStage chargeState, const CTransform4f& xf, CStateManager& mgr,
                       CEntityMP1& entity, TUniqueId homingTarget, float) {
  CGunWeaponMP1::Fire(dt, underwater, chargeFactor1, chargeFactor2, chargeState, xf, mgr, entity, homingTarget, 0.f);
  NGunUtilsMP1::PlaySfx(*skFireSounds[chargeState], *entity.GetOwnerGOC(), underwater, false, 0x4a);
}

void CIceBeamMP1::Load(CStateManager& mgr, EDefaultAnim anim) {
  CGunWeaponMP1::Load(mgr, anim);
  mIceSmoke.Lock();
  mIce2nd1.Lock();
  mIce2nd2.Lock();
  mInEndFx = false;
}

void CIceBeamMP1::Unload(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene) {
  CGunWeaponMP1::Unload(mgr, scene);
  mIce2nd2.UnlockAndForget();
  mIce2nd1.UnlockAndForget();
  mIceSmoke.UnlockAndForget();
  ReInitVariables(mgr, scene);
}

bool CIceBeamMP1::IsLoaded() const { return CGunWeaponMP1::IsLoaded() && mBeamLoaded; }

void CIceBeamMP1::EnableSecondaryFx(CStateManager& mgr, ESecondaryFxType type,
                                    const rstl::ncrc_ptr< CSceneProxy >& scene) {
  switch (type) {
  case kSFT_None:
  case kSFT_CancelCharge:
    if (mEnabledSecondaryEffect == kSFT_None) {
      break;
    }
    // fallthrough
  case kSFT_ToCombo:
    if (!mInEndFx) {
      CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
      mChargeFx.reset(NParticleUtilsMP1::elementgen_build(
          TLockedToken< CGenDescription >(mIce2nd2), scene,
          NParticleUtilsMP1::build_params(mgr, *player->GetOwnerGOC()->EntityGOC()->GetArea(), "IceBeamMP1",
                                          mParticleData.mData)));
      NParticleUtilsMP1::elementgen_set_global_scale(*mChargeFx, mScale);
      mInEndFx = true;
      mEnabledSecondaryEffect = kSFT_CancelCharge;
      if (mEndFxSound.valid()) {
        NAudioManager::SSoundParameters parms;
        parms.mAreaAssetId = player->GetOwnerGOC()->EntityGOC()->GetAreaAssetId();
        parms.mTransform = player->GetTransform();
        mEndFxHandle = (*mEndFxSound)->Play(parms);
      }
    }
    break;
  case kSFT_Charge: {
    CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
    mChargeFx.reset(NParticleUtilsMP1::elementgen_build(
        TLockedToken< CGenDescription >(mIce2nd1), scene,
        NParticleUtilsMP1::build_params(mgr, *player->GetOwnerGOC()->EntityGOC()->GetArea(), "IceBeamMP1",
                                        mParticleData.mData)));
    NParticleUtilsMP1::elementgen_set_global_scale(*mChargeFx, mScale);
    mEnabledSecondaryEffect = type;
    mInEndFx = false;
    break;
  }
  default:
    break;
  }
}

void CIceBeamMP1::EnableFx(bool enable) {
  if (mSmokeGen.get() != nullptr) {
    mSmokeGen->SetParticleEmission(enable, CParticleGen::kR_Yes);
  }
}
