#include "MetroidPrime/Weapons/CPowerBeamMP1.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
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

static const CObjectId* const skFireSounds[] = {&NMP1AudioSounds::SFXsam_a_pbmfire_00_oneshot,
                                                &NMP1AudioSounds::SFXsam_a_cbmfire_00_oneshot};

CPowerBeamMP1::CPowerBeamMP1(const CStateManager& mgr, const CObjectId& ancsId, EWeaponType type,
                             IMP1EntityBaseGOC& owner, EMaterialTypesMP1 playerMaterial, const CVector3f& scale)
: CGunWeaponMP1(mgr, ancsId, type, owner, playerMaterial, scale)
, mShotSmoke(NParticleUtilsMP1::build_gen_description_by_name("ShotSmoke"))
, mPower2nd1(NParticleUtilsMP1::build_gen_description_by_name("Power2nd_1"))
, mSmokeTimer(0.f)
, mSmokeState(kSS_Inactive)
, x738_0_(false)
, mBeamLoaded(false) {}

CPowerBeamMP1::~CPowerBeamMP1() {}

void CPowerBeamMP1::ReInitVariables(CStateManager&, const rstl::ncrc_ptr< CSceneProxy >&) {
  mShotSmokeGen.reset();
  mPower2ndGen.reset();
  mSmokeTimer = 0.f;
  mSmokeState = kSS_Inactive;
  x738_0_ = false;
  mBeamLoaded = false;
  mEnabledSecondaryEffect = kSFT_None;
}

void CPowerBeamMP1::PreRenderGunFx(const CStateManager& mgr, const CTransform4f&) {
  if (mShotSmokeGen.get() != nullptr && mSmokeState != kSS_Inactive) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mShotSmokeGen, 1.f);
  }
}

void CPowerBeamMP1::PostRenderGunFx(const CStateManager& mgr, const CTransform4f& xf) {
  if (mEnabledSecondaryEffect != kSFT_None && mPower2ndGen.get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mPower2ndGen, 1.f);
  }
  CGunWeaponMP1::PostRenderGunFx(mgr, xf);
}

void CPowerBeamMP1::UpdateGunFx(bool shotSmoke, float dt, CStateManager& mgr, const CTransform4f& xf,
                                const rstl::ncrc_ptr< CSceneProxy >& scene) {
  switch (mSmokeState) {
  case kSS_Inactive:
    if (shotSmoke) {
      if (mShotSmokeGen.get() != nullptr) {
        mShotSmokeGen->SetParticleEmission(true, CParticleGen::kR_Yes);
        mShotSmokeGen->EnableSystem(true);
      }
      mSmokeTimer = 2.f;
      mSmokeState = kSS_Active;
    }
    break;
  case kSS_Active:
    if (mSmokeTimer > 0.f) {
      mSmokeTimer -= dt;
    } else {
      if (mShotSmokeGen.get() != nullptr) {
        mShotSmokeGen->SetParticleEmission(false, CParticleGen::kR_Yes);
      }
      mSmokeState = kSS_Done;
    }
    // fallthrough
  case kSS_Done:
    if (mShotSmokeGen.get() != nullptr) {
      const CTransform4f locator = mSolidModelData->GetScaledLocatorTransform(rstl::string_l(skMuzzleLocator));
      NParticleUtilsMP1::elementgen_set_global_translation(*mShotSmokeGen, mXf * locator.GetTranslation());
      mShotSmokeGen->Update(dt, NParticle::TUpdateFlags(1));
      if (mSmokeState == kSS_Done && !mShotSmokeGen->HasAnyParticlesRecursive()) {
        mSmokeState = kSS_Inactive;
        mShotSmokeGen->EnableSystem(false);
      }
    } else {
      mSmokeState = kSS_Inactive;
    }
    break;
  }
  if (mEnabledSecondaryEffect != kSFT_None && mPower2ndGen.get() != nullptr) {
    NParticleUtilsMP1::elementgen_set_global_orientation_and_translation(*mPower2ndGen, mXf * xf);
    mPower2ndGen->Update(dt, NParticle::TUpdateFlags(1));
  }
  CGunWeaponMP1::UpdateGunFx(shotSmoke, dt, mgr, xf, scene);
}

void CPowerBeamMP1::Update(IMP1EntityBaseGOC& owner, float dt, CStateManager& mgr) {
  CGunWeaponMP1::Update(owner, dt, mgr);
  if (IsLoaded()) {
    return;
  }
  if (CGunWeaponMP1::IsLoaded() && !mBeamLoaded) {
    mBeamLoaded = mShotSmoke.TryToCache() && mPower2nd1.TryToCache();
    if (mBeamLoaded) {
      CGameArea& area = *owner.EntityGOC()->GetArea();
      mShotSmokeGen.reset(
          NParticleUtilsMP1::elementgen_build(TLockedToken< CGenDescription >(mShotSmoke), area.GetSceneProxy(),
                                              NParticleUtilsMP1::build_params(mgr, area, &owner, mParticleData.mData)));
      mShotSmokeGen->SetParticleEmission(false, CParticleGen::kR_Yes);
      mShotSmokeGen->EnableSystem(false);
    }
  }
}

void CPowerBeamMP1::Fire(float dt, bool underwater, float chargeFactor1, float chargeFactor2,
                         CPlayerStateMP1::EChargeStage chargeState, const CTransform4f& xf, CStateManager& mgr,
                         CEntityMP1& entity, TUniqueId homingTarget, float) {
  CGunWeaponMP1::Fire(dt, underwater, chargeFactor1, chargeFactor2, chargeState, xf, mgr, entity, homingTarget, 0.f);
  NGunUtilsMP1::PlaySfx(*skFireSounds[chargeState], *entity.GetOwnerGOC(), underwater, false, 0x4a);
}

void CPowerBeamMP1::Load(CStateManager& mgr, EDefaultAnim anim) {
  CGunWeaponMP1::Load(mgr, anim);
  mShotSmoke.Lock();
  mPower2nd1.Lock();
}

void CPowerBeamMP1::Unload(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene) {
  CGunWeaponMP1::Unload(mgr, scene);
  mPower2nd1.UnlockAndForget();
  mShotSmoke.UnlockAndForget();
  ReInitVariables(mgr, scene);
}

bool CPowerBeamMP1::IsLoaded() const { return CGunWeaponMP1::IsLoaded() && mBeamLoaded; }

void CPowerBeamMP1::EnableSecondaryFx(CStateManager& mgr, ESecondaryFxType type,
                                      const rstl::ncrc_ptr< CSceneProxy >& scene) {
  switch (type) {
  case kSFT_None:
  case kSFT_ToCombo:
  case kSFT_CancelCharge:
    if (mEnabledSecondaryEffect != kSFT_None && mPower2ndGen.get() != nullptr) {
      mPower2ndGen->SetParticleEmission(false, CParticleGen::kR_Yes);
      mPower2ndGen->EnableSystem(false);
    }
    mEnabledSecondaryEffect = kSFT_None;
    break;
  case kSFT_Charge: {
    CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
    mPower2ndGen.reset(NParticleUtilsMP1::elementgen_build(
        TLockedToken< CGenDescription >(mPower2nd1), scene,
        NParticleUtilsMP1::build_params(mgr, *player->GetOwnerGOC()->EntityGOC()->GetArea(), "PowerBeamMP1",
                                        mParticleData.mData)));
    if (mPower2ndGen.get() != nullptr) {
      NParticleUtilsMP1::elementgen_set_global_scale(*mPower2ndGen, mScale);
    }
    mEnabledSecondaryEffect = kSFT_Charge;
    break;
  }
  }
}
