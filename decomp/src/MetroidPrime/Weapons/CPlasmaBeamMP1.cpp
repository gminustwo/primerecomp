#include "MetroidPrime/Weapons/CPlasmaBeamMP1.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Math/CMath.hpp"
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
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Weapons/CGunWeaponMP1.hpp"
#include "MetroidPrime/Weapons/NGunUtilsMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"

static CCameraShakeDataMP1 sCameraShaker = CCameraShakeDataMP1::HardVertShake(0.125f, 0.25f);
static const CObjectId* const skFireSounds[] = {&NMP1AudioSounds::SFXsam_a_plafire_00_oneshot,
                                                &NMP1AudioSounds::SFXsam_a_plachfire_00_oneshot};

CPlasmaBeamMP1::CPlasmaBeamMP1(const CStateManager& mgr, const CObjectId& ancsId, EWeaponType type,
                               IMP1EntityBaseGOC& owner, EMaterialTypesMP1 playerMaterial, const CVector3f& scale)
: CGunWeaponMP1(mgr, ancsId, type, owner, playerMaterial, scale)
, mPlasma2nd1(NParticleUtilsMP1::build_gen_description_by_name("Plasma2nd_1"))
, mBeamLoaded(false)
, mWorldDarkened(false)
, mFireDelay(0.f)
, x718_(0.f)
, mLightingResetTimer(0.f)
, mDarkenedArea(kInvalidAreaUniqueId) {}

CPlasmaBeamMP1::~CPlasmaBeamMP1() {}

void CPlasmaBeamMP1::ReInitVariables(CStateManager&, const rstl::ncrc_ptr< CSceneProxy >&) {
  mPlasma2ndGen.reset();
  mBeamLoaded = false;
  mEnabledSecondaryEffect = kSFT_None;
}

bool CPlasmaBeamMP1::IsFiring(const CStateManager&) const { return x718_ > 0.f; }

void CPlasmaBeamMP1::PostRenderGunFx(const CStateManager& mgr, const CTransform4f& xf) {
  if (mPlasma2ndGen.get() != nullptr && mEnabledSecondaryEffect != kSFT_None) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mPlasma2ndGen, 1.f);
  }
  CGunWeaponMP1::PostRenderGunFx(mgr, xf);
}

void CPlasmaBeamMP1::UpdateGunFx(bool shotSmoke, float dt, CStateManager& mgr, const CTransform4f& xf,
                                 const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (mPlasma2ndGen.get() != nullptr && mEnabledSecondaryEffect != kSFT_None) {
    if (mPlasma2ndGen->IsSystemDeletable()) {
      mEnabledSecondaryEffect = kSFT_None;
    }
    NParticleUtilsMP1::elementgen_set_translation(*mPlasma2ndGen, mXf * xf.GetTranslation());
    NParticleUtilsMP1::elementgen_set_orientation(*mPlasma2ndGen, mXf * xf.GetRotation());
    mPlasma2ndGen->Update(dt, NParticle::TUpdateFlags(1));
  }
  CGunWeaponMP1::UpdateGunFx(shotSmoke, dt, mgr, xf, scene);
}

void CPlasmaBeamMP1::Update(IMP1EntityBaseGOC& owner, float dt, CStateManager& mgr) {
  CGunWeaponMP1::Update(owner, dt, mgr);
  mFireDelay = CMath::NeonMax(mFireDelay - dt, 0.f);
  mLightingResetTimer -= dt;
  CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
  if (player->GetPlayerGun()->GetChargePercentage() > 0.5f) {
    SetWorldDarkening(mgr, player->GetAreaId(), 0.2f, 0.8f);
  } else if (mLightingResetTimer < 0.f && mWorldDarkened) {
    SetWorldDarkening(mgr, player->GetAreaId(), 2.f, 1.f);
  }
  if (IsLoaded()) {
    return;
  }
  if (CGunWeaponMP1::IsLoaded() && !mBeamLoaded) {
    mBeamLoaded = mPlasma2nd1.TryToCache();
  }
}

void CPlasmaBeamMP1::SetWorldDarkening(CStateManager& mgr, TAreaId area, float speed, float target) {
  if (mWorldDarkened && mDarkenedArea != area && mDarkenedArea != kInvalidAreaUniqueId) {
    const rstl::ncrc_ptr< CGameArea > darkenedArea = mgr.AreaManager()->Area(mDarkenedArea);
    if (darkenedArea.get() != nullptr) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = darkenedArea->GameLogicMP1();
      if (darkenedArea->IsFullyLoaded()) {
        logic->SetSecondaryWorldLightFade(2.f, 1.f);
      }
    }
  }
  mDarkenedArea = area;
  mWorldDarkened = target != 1.f;
  if (mDarkenedArea != kInvalidAreaUniqueId) {
    const rstl::ncrc_ptr< CGameArea > darkenedArea = mgr.AreaManager()->Area(mDarkenedArea);
    if (darkenedArea.get() != nullptr) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = darkenedArea->GameLogicMP1();
      if (darkenedArea->IsFullyLoaded()) {
        logic->SetSecondaryWorldLightFade(speed, target);
      }
    }
  }
}

void CPlasmaBeamMP1::CreateBeam(CStateManager&) {}

void CPlasmaBeamMP1::Fire(float dt, bool underwater, float chargeFactor1, float chargeFactor2,
                          CPlayerStateMP1::EChargeStage chargeState, const CTransform4f& xf, CStateManager& mgr,
                          CEntityMP1& entity, TUniqueId homingTarget, float) {
  if (chargeState == CPlayerStateMP1::kCS_Normal) {
    if (!(mFireDelay < 0.01f)) {
      return;
    }
    ActivateCharge(mgr, false, true);
    CGunWeaponMP1::Fire(dt, underwater, chargeFactor1, chargeFactor2, CPlayerStateMP1::kCS_Normal,
                        xf.AsTranslated(xf.GetColumn(2) * -0.2f), mgr, entity, homingTarget, 0.0167f);
    x718_ = 0.33f;
    mFireDelay += 0.33f;
  } else {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    CGunWeaponMP1::Fire(dt, underwater, chargeFactor1, 1.f, chargeState, xf.AsTranslated(xf.GetColumn(2) * -0.2f), mgr,
                        entity, homingTarget, 0.0167f);
    logic.GetCameraManager()->AddCameraShaker(mgr, sCameraShaker, false, true);
    mLightingResetTimer = 0.65f;
    SetWorldDarkening(mgr, logic.GetPlayer()->GetAreaId(), 8.f, 0.7f);
  }
  NGunUtilsMP1::PlaySfx(*skFireSounds[chargeState], *entity.GetOwnerGOC(), underwater, false, 0x4a);
}

void CPlasmaBeamMP1::UpdateBeam(float, const CTransform4f&, const CTransform4f&, CStateManager&) {}

void CPlasmaBeamMP1::StopBeam(CStateManager&, bool) {}

void CPlasmaBeamMP1::DeleteBeam(CStateManager& mgr) {
  if (mWorldDarkened) {
    SetWorldDarkening(mgr, GameLogicMP1(mgr).GetPlayer()->GetAreaId(), 2.f, 1.f);
  }
}

void CPlasmaBeamMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId, CStateManager& mgr) {
  if (msg == kSM_Deleted) {
    DeleteBeam(mgr);
  }
}

void CPlasmaBeamMP1::Load(CStateManager& mgr, EDefaultAnim anim) {
  CGunWeaponMP1::Load(mgr, anim);
  mPlasma2nd1.Lock();
}

void CPlasmaBeamMP1::Unload(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene) {
  CGunWeaponMP1::Unload(mgr, scene);
  mPlasma2nd1.UnlockAndForget();
  DeleteBeam(mgr);
  ReInitVariables(mgr, scene);
}

bool CPlasmaBeamMP1::IsLoaded() const { return CGunWeaponMP1::IsLoaded() && mBeamLoaded; }

void CPlasmaBeamMP1::EnableSecondaryFx(CStateManager& mgr, ESecondaryFxType type,
                                       const rstl::ncrc_ptr< CSceneProxy >& scene) {
  switch (type) {
  case kSFT_CancelCharge:
    if (mEnabledSecondaryEffect == kSFT_None || mPlasma2ndGen.get() == nullptr) {
      return;
    }
    mPlasma2ndGen->SetParticleEmission(false, CParticleGen::kR_Yes);
    break;
  case kSFT_Charge: {
    CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
    mPlasma2ndGen.reset(NParticleUtilsMP1::elementgen_build(
        TLockedToken< CGenDescription >(mPlasma2nd1), scene,
        NParticleUtilsMP1::build_params(mgr, *player->GetOwnerGOC()->EntityGOC()->GetArea(), "PlasmaBeamMP1",
                                        mParticleData.mData)));
    NParticleUtilsMP1::elementgen_set_global_scale(*mPlasma2ndGen, mScale);
    break;
  }
  default:
    break;
  }
  mEnabledSecondaryEffect = type;
}

rstl::optional_object< int > CPlasmaBeamMP1::GetProjectileRicochetCountOverride() const { return 1; }
