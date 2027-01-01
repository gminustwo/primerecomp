#include "MetroidPrime/Enemies/CAtomicBetaMP1.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CElectricBeamProjectileMP1RuntimeGOC.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CElectricBeamInfoMP1.hpp"
#include "MetroidPrime/Weapons/CElectricBeamProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/string.hpp"

static const char* const skBombLocators[] = {
    "bomb2_LCTR",
    "bomb3_LCTR",
    "bomb4_LCTR",
};
static const rstl::string skCoreEffect = rstl::string_l("center");

CAtomicBetaMP1::CAtomicBetaMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                               const CModelDataMP1& mData, const CActorParametersMP1& actParms,
                               const CPatternedInfoMP1& pInfo, CObjectId electricId,
                               CObjectId weaponId, const CDamageInfoMP1& dInfo,
                               CObjectId particleId, float beamFadeSpeed, float beamRadius,
                               float beamDamageInterval, float moveSpeed,
                               const CDamageVulnerabilityMP1& frozenDVuln, float minSpeed,
                               float maxSpeed, float speedStep, CObjectId sfxId1, CObjectId sfxId2,
                               CObjectId sfxId3)
: CPatternedMP1(kPA_AtomicBeta, kFT_Zero, info, xf, mData, pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_Floater, actParms, CKnockBackMgrMP1::kCS_Small)
, mBeamFired(false)
, mMinSpeed(minSpeed)
, mMaxSpeed(maxSpeed)
, mSpeedStep(speedStep)
, mCurrentSpeed(mMinSpeed)
, mFrozenDamage(frozenDVuln)
, mMoveSpeed(moveSpeed)
, mDirection(xf.GetColumn(2))
, mElectricWeapon(static_cast< CElectricDescription* >(nullptr))
, mElectric2Weapon(static_cast< CParticleElectric2Description* >(nullptr))
, mWeaponDesc(NParticleUtilsMP1::build_weapon_description(
      weaponId, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mProjectileDamage(dInfo)
, mBeamParticle(particleId)
, mBeamFadeSpeed(beamFadeSpeed)
, mBeamRadius(beamRadius)
, mBeamDamageInterval(beamDamageInterval)
, x63c_(1.f)
, x640_(10.f)
, mSfxId1(sfxId1)
, mSfxId2(sfxId2)
, mSfxId3(sfxId3) {
  if (electricId != gkInvalidAssetId) {
    const CObjectId& areaId = GetOwnerGOC()->EntityGOC()->GetAreaAssetId();
    if (gpResourceFactory->GetTypeById(electricId) == CElectricDescription::ResType()) {
      mElectricWeapon = static_cast< const TToken< CElectricDescription >& >(
          NParticleUtilsMP1::electric_build_description(electricId, areaId));
    } else {
      mElectric2Weapon = static_cast< const TToken< CParticleElectric2Description >& >(
          TLockedToken< CParticleElectric2Description >(gpResourceStore->GetObj(
              CObjectTag(CParticleElectric2::StaticResType(), electricId, areaId, nullptr))));
    }
  }
  KnockBackCtrl().EnableKnockBackPhysics(false);
  KnockBackCtrl().SetEnableFreeze(false);
  KnockBackCtrl().Set_x82_0(false);
  if (Shadow() != nullptr) {
    Shadow()->SetDecalMode(NSimpleShadow::EDecalMode(0));
    Shadow()->SetUserScale(0.55f);
  }
}

CAtomicBetaMP1::~CAtomicBetaMP1() {}

void* CAtomicBetaMP1::TypesMatch(int type) const {
  if (type == kTI_CAtomicBetaMP1) {
    return const_cast< CAtomicBetaMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CAtomicBetaMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  switch (msg) {
  case kSM_Registered:
    BodyCtrl()->Activate(mgr);
    CreateBeams(mgr);
    mNoXrayModel = false;
    break;
  case kSM_Deactivate:
    SetBeamState(mgr, false);
    StopLoopedSound(mSfxHandle2);
    StopLoopedSound(mSfxHandle3);
    StopLoopedSound(mSfxHandle1);
    break;
  case kSM_Deleted:
    DestroyBeams(mgr);
    StopLoopedSound(mSfxHandle2);
    StopLoopedSound(mSfxHandle3);
    StopLoopedSound(mSfxHandle1);
    break;
  }

  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
}

void CAtomicBetaMP1::CreateBeams(CStateManager& mgr) {
  const CElectricBeamInfoMP1 beamInfo(mElectricWeapon, mElectric2Weapon, 50.f, mBeamRadius, 10.f,
                                      mBeamParticle, mBeamFadeSpeed, mBeamDamageInterval);
  for (int i = 0; i < int(sizeof(skBombLocators) / sizeof(skBombLocators[0])); ++i) {
    mProjectileIds.push_back(
        CElectricBeamProjectileMP1RuntimeGOC::CreateElectricBeamProjectileGameObject(
            mgr, mWeaponDesc, kWT_AI, beamInfo, CTransform4f::skIdentity, kMT_Character,
            mProjectileDamage, GetUniqueId(), GetAreaId(), CWeaponMP1::kPA_None));
  }
}

void CAtomicBetaMP1::SetBeamState(CStateManager& mgr, bool fire) {
  if (mBeamFired == fire) {
    return;
  }
  for (int i = 0; i < mProjectileIds.size(); ++i) {
    if (CElectricBeamProjectileMP1* beam = static_cast< CElectricBeamProjectileMP1* >(
            GameLogicMP1(mgr).ObjectById(mProjectileIds[i]))) {
      if (fire) {
        beam->Fire(GetTransform() * GetScaledLocatorTransform(rstl::string_l(skBombLocators[i])),
                   mgr, false);
      } else {
        beam->ResetBeam(mgr, false);
      }
    }
  }
  mBeamFired = fire;
}

void CAtomicBetaMP1::DestroyBeams(CStateManager& mgr) {
  for (int i = 0; i < mProjectileIds.size(); ++i) {
    GameLogicMP1(mgr).DeleteObjectRequest(mProjectileIds[i]);
  }

  mProjectileIds.clear();
}

void CAtomicBetaMP1::Think(float dt, CStateManager& mgr) {
  CPatternedMP1::Think(dt, mgr);
  const CVector3f moveVec = BodyCtrl()->CommandMgr().GetMoveVector();
  BodyCtrl()->CommandMgr().ClearLocomotionCmds();
  if (moveVec.IsNonZero()) {
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(moveVec, mDirection, 1.f));
  }

  const CVector3f diffVec = (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation());
  const float diffMag = diffVec.MagSquared();
  float staticMag = x63c_ * rstl::max_val(0.f, 1.f - diffMag / (x640_ * x640_));
  if (!close_enough(staticMag, 0.f)) {
    GameLogicMP1(mgr).PlayerState()->StaticInterference().AddSource(GetUniqueId(), staticMag, 0.5f);
  }

  if (InMaxRange(mgr, dt)) {
    SetBeamState(mgr, true);
    PlayLoopedSound(mSfxHandle2, mSfxId2, GetAudioEmitterTransform(), 96);
    PlayLoopedSound(mSfxHandle3, mSfxId3, GetAudioEmitterTransform(), 96);
    StopLoopedSound(mSfxHandle1);
  } else {
    SetBeamState(mgr, false);
    StopLoopedSound(mSfxHandle2);
    StopLoopedSound(mSfxHandle3);
    PlayLoopedSound(mSfxHandle1, mSfxId1, GetAudioEmitterTransform(), 96);
  }

  bool active = false;
  float intensity = 0.f;
  for (int i = 0; i < mProjectileIds.size(); ++i) {
    CElectricBeamProjectileMP1* beam =
        static_cast< CElectricBeamProjectileMP1* >(GameLogicMP1(mgr).ObjectById(mProjectileIds[i]));
    if (beam && beam->GetActive()) {
      const CTransform4f locatorXf =
          GetTransform() * GetScaledLocatorTransform(rstl::string_l(skBombLocators[i]));
      const CVector3f from = locatorXf.GetTranslation();
      const CTransform4f lookXf = CTransform4f::LookAt(from, from + locatorXf.GetColumn(2),
                                                       CVector3f::skUpVector, 1.9073486e-06f);
      beam->UpdateFx(lookXf, dt, mgr);
      intensity = beam->GetIntensity();
      active = true;
    }
  }
  if (active) {
    SetCoreEffectScaleFactor(intensity);
  }

  mCurrentSpeed = CMath::Clamp(
      mMinSpeed, mSpeedStep * (dt * (IsCharging(mgr) ? 1.f : -1.f)) + mCurrentSpeed, mMaxSpeed);
  mSpeed = mCurrentSpeed;
  BodyCtrl()->SetRestrictedFlyerMoveSpeed(mMoveSpeed * mCurrentSpeed);
}

void CAtomicBetaMP1::PlayLoopedSound(CAudioHandle& handle, CObjectId sfxId, const CTransform4f& xf,
                                     uchar vol) const {
  if (handle.IsValid()) {
    handle.SetTransform(xf);
    handle.SetVolume(NMP1AudioUtils::ConvertVolume(vol));
  } else {
    handle =
        NMP1AudioUtils::CSfxManager::AddEmitter(sfxId, *GetOwnerGOC(), xf, CVector3f::skZeroVector,
                                                vol, true, true, 0x7f, ushort(GetAreaId().Value()));
  }
}

void CAtomicBetaMP1::StopLoopedSound(CAudioHandle& handle) const {
  if (handle.IsValid()) {
    handle.Stop();
    handle.SetNull();
  }
}

void CAtomicBetaMP1::SetCoreEffectScaleFactor(float scale) {
  if (HasModelData()) {
    ModelData()->AnimationData()->SetEffectComponentExternalParam(skCoreEffect, 0, scale);
  }
}

bool CAtomicBetaMP1::IsCharging(CStateManager& mgr) {
  if (GameLogicMP1(mgr).GetPlayer()->GetPlayerGun()->GetChargePercentage() > 0.1f) {
    return true;
  }

  return false;
}

const CDamageVulnerabilityMP1* CAtomicBetaMP1::GetDamageVulnerability() const {
  if (close_enough(GetBodyCtrl()->GetPercentageFrozen(), 0.f)) {
    return CPatternedMP1::GetDamageVulnerability();
  }
  return &mFrozenDamage;
}

void CAtomicBetaMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  if (!IsAlive()) {
    return;
  }

  const CGameProjectileMP1* proj = TCastToConstPtr< CGameProjectileMP1 >(other);
  if (proj && proj->GetOwnerId() == GameLogicMP1(mgr).GetPlayer()->GetUniqueId() &&
      (proj->GetAttribField() & CWeaponMP1::kPA_Ice) == CWeaponMP1::kPA_Ice &&
      GetBodyCtrl()->GetPercentageFrozen() == 0.f) {
    KnockBack(CVector3f::skForwardVector, mgr, proj->GetCurrentDamageInfo(), 0.f, true, false);
  }
  CPatternedMP1::Touch(other, mgr);
}

EWeaponCollisionResponseTypes CAtomicBetaMP1::GetCollisionResponseType(CStateManager& mgr,
                                                                       const CVector3f& p2,
                                                                       const CVector3f& p3,
                                                                       const CWeaponModeMP1& wMode,
                                                                       int p5) const {

  return GetDamageVulnerability()->WeaponHits(wMode, CDamageVulnerabilityMP1::kRD_No)
             ? kWCR_AtomicBeta
             : kWCR_AtomicBetaReflect;
}

void CAtomicBetaMP1::Death(CStateManager& mgr, const CVector3f& direction,
                           EScriptObjectState state) {
  SetBeamState(mgr, false);
  StopLoopedSound(mSfxHandle2);
  StopLoopedSound(mSfxHandle3);
  StopLoopedSound(mSfxHandle1);
  CPatternedMP1::Death(mgr, direction, state);
}
