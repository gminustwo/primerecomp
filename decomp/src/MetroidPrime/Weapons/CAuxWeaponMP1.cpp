#include "MetroidPrime/Weapons/CAuxWeaponMP1.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleExternalData.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Components/CEnergyProjectileMP1GOC.hpp"
#include "MetroidPrime/Components/CNewFlameThrowerMP1GOC.hpp"
#include "MetroidPrime/Components/CWaveBusterMP1GOC.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerGunMP1.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CNewFlameThrowerMP1.hpp"
#include "MetroidPrime/Weapons/CWaveBusterMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponAssetInfoMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "MetroidPrime/Weapons/NGunUtilsMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"

static const short kPan = 0x4a;

static const CObjectId* const skComboSounds[] = {&NMP1AudioSounds::SFXsam_a_co1fire_00_oneshot,
                                                 &NMP1AudioSounds::SFXsam_a_icecofir_00_oneshot,
                                                 &NMP1AudioSounds::SFXsam_a_wavcofir_lp_00_looped,
                                                 &NMP1AudioSounds::SFXsam_a_placofir_lp_00_looped,
                                                 &NMP1AudioSounds::SFXsam_a_co1fire_00_oneshot};

// Of the beams only these two launch a missile with their combo, and so have a flash for it.
static inline bool HasComboMuzzle(int beam) { return uint(beam) < 2; }

static inline NScriptEffect::STransformEffectInfo MakeEffectInfo() {
  NScriptEffect::STransformEffectInfo info;
  info.mTransformType = 1;
  info.x4_0_ = false;
  return info;
}

static inline TAreaId GetPlayerAreaId(const CStateManagerGameLogicMP1& logic) {
  return logic.GetPlayer()->GetOwnerGOC()->EntityGOC()->GetAreaId();
}

static inline CManagedEmitterEffectModule* BuildFlash(const CToken& desc) {
  return new (CMemoryPooled::AllocPooled(sizeof(CManagedEmitterEffectModule), true, IAllocator::ECategory(0xf),
                                         nullptr)) CManagedEmitterEffectModule(desc, MakeEffectInfo(), nullptr);
}

CAuxWeaponMP1::CAuxWeaponMP1(TUniqueId playerId)
: mMissile(NParticleUtilsMP1::build_weapon_description_by_name("Missile"))
, mMissileMuzzle(NParticleUtilsMP1::build_gen_description_by_name("MissileMuzzleFlash"))
, mFlameMuzzle(NParticleUtilsMP1::build_gen_description_by_name("FlameMuzzle"))
, mBusterMuzzle(NParticleUtilsMP1::build_gen_description_by_name("BusterMuzzle"))
, mAmmoConsumeTimer(0.f)
, mPlayerId(playerId)
, mFlameThrowerId(kInvalidUniqueId)
, mWaveBusterId(kInvalidUniqueId)
, mFiringBeamId(CPlayerStateMP1::kBI_Invalid)
, mLoadBeamId(CPlayerStateMP1::kBI_Power)
, mLoaded(false) {
  mMissileMuzzleFlash = rstl::single_ptr< CManagedEmitterEffectModule >(
      BuildFlash(mMissileMuzzle));
  InitComboData();
}

void CAuxWeaponMP1::InitComboData() {
  mCombos.emplace_back(TCachedToken< CWeaponDescription >(NParticleUtilsMP1::build_weapon_description_by_name("SuperMissile")));
  mCombos.emplace_back(TCachedToken< CWeaponDescription >(NParticleUtilsMP1::build_weapon_description_by_name("IceCombo")));
  mCombos.emplace_back(TCachedToken< CWeaponDescription >(NParticleUtilsMP1::build_weapon_description_by_name("WaveBuster")));
  mCombos.emplace_back(TCachedToken< CWeaponDescription >(NParticleUtilsMP1::build_weapon_description_by_name("FlameThrower")));
  mCombos.emplace_back(TCachedToken< CWeaponDescription >(NParticleUtilsMP1::build_weapon_description_by_name("SuperMissile")));

  mComboMuzzles.emplace_back(TCachedToken< CGenDescription >(NParticleUtilsMP1::build_unlocked_gen_description_by_name("SuperMissileMuzzleFlash")));
  mComboMuzzles.emplace_back(TCachedToken< CGenDescription >(NParticleUtilsMP1::build_unlocked_gen_description_by_name("IceComboMuzzleFlash")));
  mComboMuzzles.emplace_back(TCachedToken< CGenDescription >(TToken< CGenDescription >(nullptr)));
  mComboMuzzles.emplace_back(TCachedToken< CGenDescription >(TToken< CGenDescription >(nullptr)));
  mComboMuzzles.emplace_back(TCachedToken< CGenDescription >(TToken< CGenDescription >(nullptr)));
}

CAuxWeaponMP1::~CAuxWeaponMP1() {}

void CAuxWeaponMP1::Fire(float dt, bool underwater, int currentBeam,
                         CPlayerStateMP1::EChargeStage chargeState, const CTransform4f& xf,
                         CStateManager& mgr, const CEntityMP1& owner, EWeaponType type,
                         const rstl::ncrc_ptr< CSceneProxy >& scene,
                         const rstl::intrusive_ptr< CParticleExternalData >& data,
                         TUniqueId homingId) {
  if (!mLoaded) {
    return;
  }

  if (chargeState == CPlayerStateMP1::kCS_Normal) {
    LaunchMissile(dt, underwater, false, currentBeam, 0, xf, homingId, mgr, owner, data);
    return;
  }

  const uint attribs = CGameProjectileMP1::GetBeamAttribType(type) | CWeaponMP1::kPA_ComboShot;
  const CDataEnumValue superMissile(
      NCOMPILE_TIME_CRC32::crc32guid("c60a1ff6-7d2e-470b-befb-f91a711d7e43"));
  const CDataEnumValue iceCombo(
      NCOMPILE_TIME_CRC32::crc32guid("046b7c1b-8e9a-4906-8c0c-f9a312bbe6d0"));
  switch (currentBeam) {
  case CPlayerStateMP1::kBI_Power:
  case CPlayerStateMP1::kBI_Ice:
    mgr.RumbleManagers()->QueueRumbleEvent(
        mgr, CRumbleManager::kRET_Default,
        currentBeam == CPlayerStateMP1::kBI_Power ? superMissile : iceCombo, 1.f);
    LaunchMissile(dt, underwater, true, currentBeam, attribs, xf, homingId, mgr, owner, data);
    break;
  case CPlayerStateMP1::kBI_Wave:
    CreateWaveBusterBeam(attribs, homingId, xf, mgr, scene, data);
    break;
  case CPlayerStateMP1::kBI_Plasma:
    CreateFlameThrower(dt, xf, mgr, scene, data);
    break;
  }
}

void CAuxWeaponMP1::LaunchMissile(float dt, bool underwater, bool charged, int currentBeam,
                                  uint attribs, const CTransform4f& xf, TUniqueId target,
                                  CStateManager& mgr, const CEntityMP1& owner,
                                  const rstl::intrusive_ptr< CParticleExternalData >& data) {
  CManagedEmitterEffectModule& flash = charged ? *mComboMuzzleFlash : *mMissileMuzzleFlash;
  flash.Start(*owner.GetOwnerGOC()->EntityGOC(), mgr, NScriptEffect::kSB_Restart, data, 2);
  const CDamageInfoMP1& damage =
      charged ? gpTweakPlayerGun->GetComboDamage(currentBeam) : gpTweakPlayerGun->GetMissleDamage();
  const CObjectId& sfx =
      charged ? *skComboSounds[currentBeam] : NMP1AudioSounds::SFXsam_a_mislfire_00_oneshot;
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const TUniqueId id = CEnergyProjectileMP1GOC::CreateEnergyProjectileGameObject(
      true, mgr,
      charged ? static_cast< const TToken< CWeaponDescription >& >(mCombos[currentBeam])
              : static_cast< const TToken< CWeaponDescription >& >(mMissile),
      charged ? kWT_Power : kWT_Missile, xf, kMT_Player,
      NGunUtilsMP1::ModifyDamageInfo(damage, mgr), mPlayerId, GetPlayerAreaId(logic), target,
      attribs | CWeaponMP1::kPA_ArmCannon, underwater, CVector3f(1.f, 1.f, 1.f),
      rstl::optional_object< TLockedToken< CGenDescription > >(),
      rstl::optional_object< TLockedToken< CParticleElectric2Description > >(),
      CObjectId::Invalid(), false, 1.f);
  CEnergyProjectileMP1* const projectile = TCastToPtr< CEnergyProjectileMP1 >(logic.ObjectById(id));
  if (projectile == nullptr) {
    return;
  }

  projectile->Think(dt, mgr);
  if (charged) {
    projectile->SetCameraShakeData(CCameraShakeDataMP1::HardVertShakeDistance(
        0.25f, 0.75f, 50.f, projectile->GetTranslation()));
    logic.GetCameraManager()->AddCameraShaker(
        mgr, CCameraShakeDataMP1::VerticalOverrideShake(0.25f), false, false);
  } else {
    static const CDataEnumValue skMissileRumble(
        NCOMPILE_TIME_CRC32::crc32guid("1703b41a-3d5f-42cc-80c4-a482716cfc24"));
    mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, skMissileRumble,
                                           0.5f);
  }
  mComboSfx = NGunUtilsMP1::PlaySfx(sfx, *projectile->GetOwnerGOC(), underwater, false, kPan);
}

void CAuxWeaponMP1::CreateWaveBusterBeam(uint attribs, TUniqueId target, const CTransform4f& xf,
                                         CStateManager& mgr,
                                         const rstl::ncrc_ptr< CSceneProxy >& scene,
                                         const rstl::intrusive_ptr< CParticleExternalData >& data) {
  DeleteWaveBusterBeam(mgr);
  if (mWaveBusterId != kInvalidUniqueId) {
    return;
  }

  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mWaveBusterId = CWaveBusterMP1GOC::CreateWaveBusterGameObject(
      true, mgr, mCombos[2], kWT_Wave, xf, kMT_Player,
      NGunUtilsMP1::ModifyDamageInfo(gpTweakPlayerGun->GetComboDamage(2), mgr), mPlayerId,
      GetPlayerAreaId(logic), target, attribs);
  mMuzzleFxGen = rstl::single_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(
      mBusterMuzzle, scene,
      NParticleUtilsMP1::build_params(mgr, *logic.GetPlayer()->GetOwnerGOC()->EntityGOC()->GetArea(), "WaveBusterBeam", data)));
  if (CEntityMP1* const beam = logic.ObjectById(mWaveBusterId)) {
    mComboSfx = NGunUtilsMP1::PlaySfx(NMP1AudioSounds::SFXsam_a_wavcofir_lp_00_looped,
                                      *beam->GetOwnerGOC(), false, true, kPan);
    logic.GetCameraManager()->AddCameraShaker(mgr, CCameraShakeDataMP1::skSoftRecoil, false, false);
    logic.PlayerState()->SetIsFiringComboBeam(true);
    mFiringBeamId = CPlayerStateMP1::kBI_Wave;
  }
}

void CAuxWeaponMP1::CreateFlameThrower(float dt, const CTransform4f& xf, CStateManager& mgr,
                                       const rstl::ncrc_ptr< CSceneProxy >& scene,
                                       const rstl::intrusive_ptr< CParticleExternalData >& data) {
  DeleteFlameThrower(mgr);
  if (mFlameThrowerId != kInvalidUniqueId) {
    return;
  }

  const CWeaponAssetInfoMP1 resources(NGunUtilsMP1::get_asset_id_from_name("NFTMainFire"),
                                      NGunUtilsMP1::get_asset_id_from_name("NFTMainSmoke"),
                                      NGunUtilsMP1::get_asset_id_from_name("NFTSwooshCenter"),
                                      NGunUtilsMP1::get_asset_id_from_name("NFTSwooshFire"),
                                      NGunUtilsMP1::get_asset_id_from_name("NFTSecondarySmoke"),
                                      NGunUtilsMP1::get_asset_id_from_name("NFTSecondaryFire"),
                                      NGunUtilsMP1::get_asset_id_from_name("NFTSecondarySparks"),
                                      CObjectId::Invalid());
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mFlameThrowerId = CNewFlameThrowerMP1GOC::CreateNewFlameThrowerGameObject(
      mgr, mCombos[3], rstl::string_l("Player_FlameThrower"), kWT_Plasma, resources, xf, kMT_Player,
      NGunUtilsMP1::ModifyDamageInfo(gpTweakPlayerGun->GetComboDamage(3), mgr), mPlayerId,
      GetPlayerAreaId(logic), CWeaponMP1::kPA_None);
  CNewFlameThrowerMP1* const flame =
      static_cast< CNewFlameThrowerMP1* >(logic.ObjectById(mFlameThrowerId));
  CGameArea& area = *logic.GetPlayer()->GetOwnerGOC()->EntityGOC()->GetArea();
  if (flame != nullptr) {
    flame->Think(dt, mgr);
    flame->Fire(xf, mgr, false);
    mMuzzleFxGen = rstl::single_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(
        mFlameMuzzle, scene, NParticleUtilsMP1::build_params(mgr, area, flame, data)));
    mComboSfx = NGunUtilsMP1::PlaySfx(NMP1AudioSounds::SFXsam_a_placofir_lp_00_looped, *flame->GetOwnerGOC(), false,
                                      true, kPan);
  } else {
    mMuzzleFxGen = rstl::single_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(
        mFlameMuzzle, scene, NParticleUtilsMP1::build_params(mgr, area, "FlameThrower", data)));
  }
  logic.GetCameraManager()->AddCameraShaker(mgr, CCameraShakeDataMP1::skHardRecoil, false, false);
  logic.PlayerState()->SetIsFiringComboBeam(true);
  mFiringBeamId = CPlayerStateMP1::kBI_Plasma;
}

void CAuxWeaponMP1::SetNewTarget(TUniqueId target, CStateManager& mgr) {
  if (mFiringBeamId == CPlayerStateMP1::kBI_Wave) {
    if (CWaveBusterMP1* const beam =
            static_cast< CWaveBusterMP1* >(GameLogicMP1(mgr).ObjectById(mWaveBusterId))) {
      beam->SetNewTarget(target, mgr);
    }
  }
}

TUniqueId CAuxWeaponMP1::HasTarget(const CStateManager& mgr) const {
  if (mFiringBeamId == CPlayerStateMP1::kBI_Wave) {
    if (const CWaveBusterMP1* const beam =
            static_cast< const CWaveBusterMP1* >(GameLogicMP1(mgr).GetObjectById(mWaveBusterId))) {
      return beam->GetHomingTargetId();
    }
  }
  return kInvalidUniqueId;
}

void CAuxWeaponMP1::RenderMuzzleFx(const CStateManager& mgr) const {
  switch (mFiringBeamId) {
  case CPlayerStateMP1::kBI_Wave:
  case CPlayerStateMP1::kBI_Plasma:
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mMuzzleFxGen,
                                       1.f);
    break;
  default:
    break;
  }
}

void CAuxWeaponMP1::RenderEffectModules(const CStateManager& mgr) const {
  CGameRenderCommandState& state = *GameLogicMP1(mgr).RenderCommandState();
  if (!mMissileMuzzleFlash->IsFinished()) {
    NParticleUtilsMP1::render_particle_effect_module(mgr, state, *mMissileMuzzleFlash);
  }
  if (!IsComboMuzzleFlashFinished()) {
    NParticleUtilsMP1::render_particle_effect_module(mgr, state, *mComboMuzzleFlash);
  }
}

bool CAuxWeaponMP1::IsMissileMuzzleFlashFinished() const {
  return mMissileMuzzleFlash->IsFinished();
}

bool CAuxWeaponMP1::IsComboMuzzleFlashFinished() const {
  return mComboMuzzleFlash.get() == nullptr || mComboMuzzleFlash->IsFinished();
}

bool CAuxWeaponMP1::UpdateComboFx(float dt, const CVector3f& scale, const CVector3f& firePos,
                                  const CTransform4f& targetXf, CStateManager& mgr) {
  if (!mLoaded || mFiringBeamId == CPlayerStateMP1::kBI_Invalid) {
    return false;
  }

  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPlayerStateMP1& playerState = *logic.PlayerState();
  if (!mComboSfx.IsPlaying() && mComboSfx.IsValid()) {
    FreeComboVoiceId();
  }

  bool firing = false;
  switch (mFiringBeamId) {
  case CPlayerStateMP1::kBI_Wave:
  case CPlayerStateMP1::kBI_Plasma: {
    bool firingFx = false;
    if (mFiringBeamId == CPlayerStateMP1::kBI_Wave) {
      CWaveBusterMP1* const beam = static_cast< CWaveBusterMP1* >(logic.ObjectById(mWaveBusterId));
      if (beam != nullptr && beam->IsFiring()) {
        beam->UpdateFx(targetXf, dt, mgr);
        firing = true;
        firingFx = true;
      } else {
        DeleteWaveBusterBeam(mgr);
        playerState.SetIsFiringComboBeam(false);
      }
    } else {
      CNewFlameThrowerMP1* const flame =
          static_cast< CNewFlameThrowerMP1* >(logic.ObjectById(mFlameThrowerId));
      bool needsDelete = true;
      if (flame != nullptr) {
        firingFx = flame->CanRenderAuxEffects();
        if (flame->GetActive()) {
          flame->UpdateFx(targetXf, dt, mgr);
          firing = flame->IsFiring();
        }
        if (mFlameThrowerId != kInvalidUniqueId) {
          needsDelete = flame->AreEffectsFinished();
        }
      }
      if (needsDelete) {
        DeleteFlameThrower(mgr);
        playerState.SetIsFiringComboBeam(false);
      }
    }

    if (firingFx) {
      mAmmoConsumeTimer += dt;
      if (playerState.GetItemAmount(CPlayerStateMP1::kIT_Missiles) > 0 &&
          mAmmoConsumeTimer >= playerState.GetComboMissileUsagePerSecond()) {
        playerState.DecrPickUp(CPlayerStateMP1::kIT_Missiles, 1);
        mAmmoConsumeTimer = 0.f;
      }
    }
    if (playerState.GetItemAmount(CPlayerStateMP1::kIT_Missiles) == 0) {
      StopComboFx(mgr, false);
    }

    NParticleUtilsMP1::elementgen_set_global_orientation_and_translation(*mMuzzleFxGen, targetXf);
    NParticleUtilsMP1::elementgen_set_global_scale(*mMuzzleFxGen, scale);
    mMuzzleFxGen->SetParticleEmission(firingFx, CParticleGen::kR_Yes);
    mMuzzleFxGen->Update(dt, NParticle::TUpdateFlags(1));
    break;
  }
  default:
    break;
  }
  return firing;
}

void CAuxWeaponMP1::FreeComboVoiceId() {
  mComboSfx.Stop();
  mComboSfx.SetNull();
}

void CAuxWeaponMP1::DeleteWaveBusterBeam(CStateManager& mgr) {
  FreeComboVoiceId();
  if (mWaveBusterId != kInvalidUniqueId) {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    const CEntityMP1* const beam = logic.ObjectById(mWaveBusterId);
    const CObjectId areaId =
        beam != nullptr ? beam->GetOwnerGOC()->EntityGOC()->GetAreaAssetId() : CObjectId::Invalid();
    const TUniqueId soundId = beam != nullptr ? beam->GetOwnerGOC()->GetEntityUniqueId() : kInvalidUniqueId;
    logic.DeleteObjectRequest(mWaveBusterId);
    mWaveBusterId = kInvalidUniqueId;
    mFiringBeamId = CPlayerStateMP1::kBI_Invalid;
    CPlayerStateMP1& playerState = *logic.PlayerState();
    if (playerState.GetIsFiringComboBeam()) {
      if (beam != nullptr) {
        NGunUtilsMP1::PlaySfx(NMP1AudioSounds::SFXsam_a_wavcofir_lp_00_looped_end, areaId, soundId,
                              false, false, kPan);
      } else {
        NGunUtilsMP1::PlaySfx(NMP1AudioSounds::SFXsam_a_wavcofir_lp_00_looped_end, false, false,
                              kPan);
      }
      playerState.SetIsFiringComboBeam(false);
    }
  }
}

void CAuxWeaponMP1::DeleteFlameThrower(CStateManager& mgr) {
  FreeComboVoiceId();
  if (mFlameThrowerId != kInvalidUniqueId) {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    logic.DeleteObjectRequest(mFlameThrowerId);
    mFlameThrowerId = kInvalidUniqueId;
    mFiringBeamId = CPlayerStateMP1::kBI_Invalid;
    CPlayerStateMP1& playerState = *logic.PlayerState();
    if (playerState.GetIsFiringComboBeam()) {
      playerState.SetIsFiringComboBeam(false);
    }
  }
}

void CAuxWeaponMP1::StopComboFx(CStateManager& mgr, bool deactivate) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (mFiringBeamId) {
  case CPlayerStateMP1::kBI_Wave:
    if (CWaveBusterMP1* const beam =
            static_cast< CWaveBusterMP1* >(logic.ObjectById(mWaveBusterId))) {
      beam->ResetBeam(mgr, deactivate);
      DeleteWaveBusterBeam(mgr);
    }
    break;
  case CPlayerStateMP1::kBI_Plasma:
    if (CNewFlameThrowerMP1* const flame =
            static_cast< CNewFlameThrowerMP1* >(logic.ObjectById(mFlameThrowerId))) {
      logic.PlayerState()->SetIsFiringComboBeam(false);
      if (flame->IsFiring()) {
        flame->Reset(mgr, deactivate);
        FreeComboVoiceId();
      } else if (flame->GetActive() && deactivate) {
        flame->Reset(mgr, deactivate);
      }
    }
    break;
  default:
    break;
  }

  if (deactivate) {
    mFiringBeamId = CPlayerStateMP1::kBI_Invalid;
    mAmmoConsumeTimer = 0.f;
  }
}

void CAuxWeaponMP1::UpdateMissileMuzzleFlash(const CStateManager& mgr, float dt,
                                             const CVector3f& scale, const CTransform4f& xf) {
  mMissileMuzzleFlash->SetScale(scale);
  mMissileMuzzleFlash->SetupTransforms(xf);
  mMissileMuzzleFlash->UpdateEffects(mgr, dt);
}

void CAuxWeaponMP1::UpdateComboMuzzleFlash(const CStateManager& mgr, float dt,
                                           const CVector3f& scale, const CTransform4f& xf) {
  mComboMuzzleFlash->SetScale(scale);
  mComboMuzzleFlash->SetupTransforms(xf);
  mComboMuzzleFlash->UpdateEffects(mgr, dt);
}

bool CAuxWeaponMP1::IsComboFxFiring(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (mFiringBeamId) {
  case CPlayerStateMP1::kBI_Wave: {
    const CWaveBusterMP1* const beam =
        static_cast< const CWaveBusterMP1* >(logic.GetObjectById(mWaveBusterId));
    return beam != nullptr && beam->IsFiring();
  }
  case CPlayerStateMP1::kBI_Plasma: {
    const CNewFlameThrowerMP1* const flame =
        static_cast< const CNewFlameThrowerMP1* >(logic.GetObjectById(mFlameThrowerId));
    return flame != nullptr && flame->IsFiring();
  }
  default:
    return false;
  }
}

void CAuxWeaponMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                    CStateManager& mgr) {
  if (msg == kSM_Deleted) {
    DeleteFlameThrower(mgr);
    DeleteWaveBusterBeam(mgr);
  }
}

void CAuxWeaponMP1::Load(int beam, CStateManager& mgr) {
  mLoaded = false;
  switch (mLoadBeamId) {
  case CPlayerStateMP1::kBI_Wave:
    DeleteWaveBusterBeam(mgr);
    break;
  case CPlayerStateMP1::kBI_Plasma:
    DeleteFlameThrower(mgr);
    break;
  }
  mComboMuzzleFlash.reset();
  mCombos[mLoadBeamId].UnlockAndForget();
  mCombos[beam].Lock();
  if (HasComboMuzzle(mLoadBeamId)) {
    mComboMuzzles[mLoadBeamId].UnlockAndForget();
  }
  if (HasComboMuzzle(beam)) {
    mComboMuzzles[beam].Lock();
  }
  mLoadBeamId = beam;
  LoadIdle();
}

void CAuxWeaponMP1::LoadIdle() {
  const bool wasLoaded = mLoaded;
  mLoaded = mCombos[mLoadBeamId].TryToCache();
  if (HasComboMuzzle(mLoadBeamId)) {
    mLoaded = mComboMuzzles[mLoadBeamId].TryToCache() && mLoaded;
    if (!wasLoaded && mLoaded) {
      mComboMuzzleFlash = rstl::single_ptr< CManagedEmitterEffectModule >(
          BuildFlash(mComboMuzzles[mLoadBeamId]));
    }
  }
}
