#include "MetroidPrime/ScriptObjects/CEnergyBallMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CSustainedPlayerDamageMP1RuntimeGOC.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "MetroidPrime/ScriptObjects/CHUDBillboardEffectMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/optional_object.hpp"

static EMaterialTypesMP1 sSolidMaterial = kMT_Solid;
static EMaterialTypesMP1 sPlayerMaterial = kMT_Player;

static const CColor4f skUndamagedColor(1.f, 1.f, 1.f, 1.f);
static const CColor4f skDamagedColor(1.f, 0.f, 0.f, 1.f);

CEnergyBallMP1::CEnergyBallMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                               const CModelDataMP1& mData, const CActorParametersMP1& actParms,
                               const CPatternedInfoMP1& pInfo, EBallType type, float lifeTime,
                               const CDamageInfoMP1& damage, float shockDuration,
                               const SPlayerFrozenStateDataShip1& frozen, CObjectId electric,
                               CObjectId visorSfx, float interferenceMagnitude,
                               float interferenceDuration, CObjectId visorParticle,
                               const CDamageInfoMP1& sustainedDamage, float sustainedDuration)
: CPatternedMP1(kPA_EnergyBall, kFT_Zero, info, xf, mData, pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::EBodyType(7), actParms, CKnockBackMgrMP1::kCS_Medium)
, mAge(0.f)
, mType(type)
, mLifeTime(lifeTime)
, mDamage(damage)
, mInitialTurnSpeed(pInfo.GetTurnSpeed())
, mShockDuration(shockDuration)
, mFrozen(frozen)
, mVisorSfx(visorSfx)
, mInterferenceMagnitude(interferenceMagnitude)
, mInterferenceDuration(interferenceDuration)
, mVisorParticle(
      static_cast< const TToken< CGenDescription >& >(NParticleUtilsMP1::build_gen_description(
          visorParticle, GetOwnerGOC()->EntityGOC()->GetAreaAssetId())))
, mSustainedDamage(sustainedDamage)
, mSustainedDuration(sustainedDuration) {
  if (gpResourceFactory->GetTypeById(electric) == CElectricDescription::ResType()) {
    mElectric = static_cast< const TToken< CElectricDescription >& >(
        NParticleUtilsMP1::electric_build_description(
            electric, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()));
  } else {
    mElectric2 = static_cast< const TToken< CParticleElectric2Description >& >(
        TLockedToken< CParticleElectric2Description >(gpResourceStore->GetObj(
            CObjectTag(CParticleElectric2::StaticResType(), electric,
                       GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), nullptr))));
  }
  SetDrawShadow(false);
  KnockBackCtrl().SetEnableExplodeDeath(false);
  KnockBackCtrl().EnableKnockBackPhysics(false);
  KnockBackCtrl().SetEnableBurnDeath(false);
  KnockBackCtrl().Set_x82_0(false);
  KnockBackCtrl().SetEnableBurn(false);
  KnockBackCtrl().SetEnableLaggedBurnDeath(false);
  KnockBackCtrl().SetEnableShock(false);
  KnockBackCtrl().SetEnableFreeze(false);
  KnockBackCtrl().Set_x81_7(false);
}

CEnergyBallMP1::~CEnergyBallMP1() {}

void* CEnergyBallMP1::TypesMatch(int type) const {
  if (type == kTI_CEnergyBallMP1) {
    return const_cast< CEnergyBallMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CEnergyBallMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  if (msg == kSM_Registered) {
    SetMaterialFilter(mgr, CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Player)));
    RemoveMaterial(kMT_Solid, mgr);
    AddMaterial(kMT_NonSolidDamageable, mgr);
    CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
    exclude.Add(CMaterialListMP1(kMT_NoPlatformCollision, kMT_Character, kMT_CollisionActor));
    SetMaterialFilter(
        mgr, CMaterialFilterMP1::MakeIncludeExclude(GetMaterialFilter().GetIncludeList(), exclude));
  }
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
}

void CEnergyBallMP1::Generate(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
  case kStateMsg_Update:
    if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Generate) {
      TryGenerate(mgr, 0);
    }
    if (!GetBodyCtrl()->GetIsActive()) {
      BodyCtrl()->Activate(mgr);
    }
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CEnergyBallMP1::Attack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    break;
  case kStateMsg_Update: {
    const CVector3f eyePos = GameLogicMP1(mgr).GetPlayer()->GetEyePosition();
    CVector3f seek = mSteeringBehaviors.Seek(*this, eyePos);
    seek.SetY(seek.GetY() * 8.f);
    CBodyControllerMP1* const body = BodyCtrl();
    body->FaceDirection3D(mgr, seek.AsNormalized(), GetTransform().GetColumn(2), arg);
    break;
  }
  case kStateMsg_Deactivate:
    break;
  }
}

void CEnergyBallMP1::Think(float dt, CStateManager& mgr) {
  const float turnSpeed =
      mInitialTurnSpeed * CMath::Clamp< float >(0.f, (mAge - 2.5f) * 0.125f, 1.f);
  mTurnSpeed = turnSpeed;
  BodyCtrl()->SetTurnSpeed(turnSpeed);
  CPatternedMP1::Think(dt, mgr);
  const float damage = CMath::Clamp< float >(0.f, mDamageCooldownTimer / skDamageHitTime, 1.f);
  AnimationData()->SetModulationColorAllActiveEffects(
      CColor4f::Lerp(skUndamagedColor, skDamagedColor, damage));
  if (GetActive() && IsAlive()) {
    mAge += dt;
    const bool old = mAge > mLifeTime;
    if (InMaxRange(mgr, dt) || old) {
      Detonate(mgr);
    }
  }
}

void CEnergyBallMP1::Detonate(CStateManager& mgr) {
  const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  if (delta.MagSquared() <= mDamage.GetRadius() * mDamage.GetRadius()) {
    bool breakFrozen = true;
    switch (mType) {
    case kBT_Shock:
      mDamageDur = mShockDuration;
      mMakingBigStrike = mShockDuration > 0.f;
      break;
    case kBT_Freeze:
      GameLogicMP1(mgr).GetPlayer()->SetFrozenState(mgr, mFrozen,
                                                    GetOwnerGOC()->EntityGOC()->GetAreaAssetId());
      breakFrozen = false;
      break;
    case kBT_Interference:
      CreateVisorEffect(rstl::optional_object< TToken< CGenDescription > >(), mElectric, mElectric2,
                        mgr);
      NMP1AudioUtils::CSfxManager::SfxStart(mVisorSfx, *GetOwnerGOC(), 0x7f, 0x40, false, 0x7f,
                                            false, 0);
      GameLogicMP1(mgr).PlayerState()->StaticInterference().AddSource(
          GetUniqueId(), mInterferenceMagnitude, mInterferenceDuration);
      break;
    case kBT_SustainedDamage:
      CreateVisorEffect(mVisorParticle, rstl::optional_object< TToken< CElectricDescription > >(),
                        rstl::optional_object< TToken< CParticleElectric2Description > >(), mgr);
      CSustainedPlayerDamageMP1RuntimeGOC::CreateSustainedPlayerDamageGameObject(
          true, mgr, mSustainedDamage, mSustainedDuration);
      break;
    }
    if (breakFrozen && GameLogicMP1(mgr).GetPlayer()->GetFrozenState()) {
      GameLogicMP1(mgr).GetPlayer()->BreakFrozenState(mgr);
    }
  }
  GameLogicMP1(mgr).ApplyDamageToWorld(mgr, GetUniqueId(), *this, GetTranslation(), mDamage,
                                       NStateManagerLogicDefaults::default_damage_filter());
  MassiveDeath(mgr, kPS_Yes);
}

void CEnergyBallMP1::CreateVisorEffect(
    const rstl::optional_object< TToken< CGenDescription > >& particle,
    const rstl::optional_object< TToken< CElectricDescription > >& electric,
    const rstl::optional_object< TToken< CParticleElectric2Description > >& electric2,
    CStateManager& mgr) {
  CHUDBillboardEffectMP1::CreateHUDBillboardEffect(
      mgr, particle, electric, electric2, skUndamagedColor, CHUDBillboardEffectMP1::EScaleType(1));
}

void CEnergyBallMP1::Death(CStateManager& mgr, const CVector3f& direction,
                           EScriptObjectState state) {
  CHealthInfoMP1* health = HealthInfo(mgr);
  if (health && health->GetHP() > 0.f) {
    CPatternedMP1::Death(mgr, direction, kSS_Any);
  } else {
    CPatternedMP1::Death(mgr, direction, kSS_DeathRattle);
  }
}
