#include "MetroidPrime/Weapons/CShockWaveMP1.hpp"

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAABoxOptional.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NRenderGOC.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CHUDBillboardEffectMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CShockWaveInfoMP1.hpp"
#include "rstl/optional_object.hpp"

static constexpr CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

CShockWaveMP1::CShockWaveMP1(const CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                             TUniqueId parentId, const CShockWaveInfoMP1& data, float minActiveTime, float knockBack,
                             CObjectId sound, CObjectId loopedSound)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_Projectile))
, mParentId(parentId)
, mDamageInfo(data.GetDamageInfo())
, mElementGenDesc(
      NParticleUtilsMP1::build_gen_description(data.GetParticleDescId(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mParticleData(mgr)
, mShockWaveInfo(data)
, mRadius(data.GetInitialRadius())
, mExpansionSpeed(data.GetInitialExpansionSpeed())
, mActiveTime(0.f)
, mMinActiveTime(minActiveTime)
, mKnockBack(knockBack)
, mTimeSinceHitPlayerInAir(0.f)
, mTimeSinceHitPlayer(0.f)
, mHitPlayerInAir(false)
, mHitPlayer(false)
, mLightId(kInvalidUniqueId)
, mSoundId(sound)
, mLoopedSoundId(loopedSound) {
  const CObjectId electricId = data.GetElectricDescId();
  if (electricId != CObjectId::Invalid()) {
    const uint type = gpResourceFactory->GetTypeById(electricId);
    if (type == CElectricDescription::ResType()) {
      const TLockedToken< CElectricDescription > desc =
          NParticleUtilsMP1::electric_build_description(electricId, GetOwnerGOC()->EntityGOC()->GetAreaAssetId());
      mElectricDesc = desc;
    } else if (type == CParticleElectric2Description::ResType()) {
      const CToken token = gpResourceStore->GetObj(CObjectTag(CParticleElectric2::StaticResType(), electricId,
                                                              GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), nullptr));
      const TLockedToken< CParticleElectric2Description > desc = token;
      mElectric2Desc = desc;
    }
  }
}

CShockWaveMP1::~CShockWaveMP1() {}

void CShockWaveMP1::Think(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (GetActive()) {
    mElementGen->Update(dt, NParticle::TUpdateFlags(1));
    mActiveTime += dt;
    mRadius += mExpansionSpeed * dt;
    SetNotInSortedLists(true);
    mExpansionSpeed += mShockWaveInfo.GetSpeedIncrease() * dt;
    mParticleData.mData->mVars[0] = mRadius;
    if (mHitPlayerInAir) {
      mTimeSinceHitPlayerInAir += dt;
      mHitPlayerInAir = false;
    }
    if (mHitPlayer) {
      mTimeSinceHitPlayer += dt;
      mHitPlayer = false;
    }
  }
  if (mElementGen->IsSystemDeletable() && mMinActiveTime > 0.f && mActiveTime >= mMinActiveTime) {
    logic.DeleteObjectRequest(GetUniqueId());
    return;
  }
  if (mSound.IsPlaying() || mLoopedSound.IsPlaying()) {
    // The sounds come from the ring's middle, on the side of the camera.
    const CVector3f cameraPos = logic.GetCameraManager()->GetCurrentCamera(mgr).GetTranslation();
    const CVector3f pos = GetTranslation();
    const CVector3f direction =
        CVector3f(cameraPos.GetX() - pos.GetX(), 0.f, cameraPos.GetZ() - pos.GetZ()).AsNormalizedOrZero();
    const float distance = (mRadius + mRadius * mShockWaveInfo.GetWidthPercent()) * 0.5f;
    CTransform4f xf = GetTransform();
    xf.SetTranslation(xf.GetTranslation() + direction * distance);
    const CVector3f velocity = direction * mExpansionSpeed;
    if (mSound.IsPlaying()) {
      mSound.SetTransformAndVelocity(xf, velocity);
    }
    if (mLoopedSound.IsPlaying()) {
      mLoopedSound.SetTransformAndVelocity(xf, velocity);
    }
  }
}

void CShockWaveMP1::Render(const CStateManager& mgr) const {
  CActorMP1::Render(mgr);
  NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mElementGen, 1.f);
}

void CShockWaveMP1::AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const {
  CActorMP1::AddToRenderer(frustum, mgr);
  GameLogicMP1(mgr).AddParticleGen(*mElementGen, 0.f);
}

void CShockWaveMP1::CalculateRenderBounds() {
  CActorMP1::CalculateRenderBounds();
  CAABox bounds = GetRenderBoundsCached();
  if (mElementGen.get() != nullptr) {
    const CAABoxOptional& particleBounds = mElementGen->GetRenderBounds();
    if (particleBounds.valid()) {
      const CAABox box = *particleBounds;
      bounds.AccumulateBounds(box.GetMinPoint());
      bounds.AccumulateBounds(box.GetMaxPoint());
    }
  }
  SetRenderBounds(bounds);
}

void CShockWaveMP1::Touch(CActorMP1& actor, CStateManager& mgr) {
  if (mActiveTime >= mMinActiveTime) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  bool isParent = actor.GetUniqueId() == mParentId;
  if (const CCollisionActorMP1* const collisionActor =
          TCastToConstPtr< CCollisionActorMP1 >(logic.GetObjectById(actor.GetUniqueId()))) {
    isParent = collisionActor->GetOwnerId() == mParentId;
  }
  if (isParent) {
    return;
  }
  CVector3f distance = actor.GetTranslation() - GetTranslation();
  const float maxDistance = mRadius * mRadius;
  const float minDistance = maxDistance * mShockWaveInfo.GetWidthPercent() * mShockWaveInfo.GetWidthPercent();
  CDamageInfoMP1 damage = mDamageInfo;
  float knockBackScale = __builtin_fmaxf(1.f - mKnockBack * mActiveTime, 0.f);
  const bool isPlayer = actor.GetUniqueId() == logic.GetPlayerActor()->GetUniqueId();
  const bool isPlayerInAir = isPlayer && logic.GetPlayer()->GetPlayerMovementState() != NPlayer::kMS_OnGround;
  distance.SetY(0.f);
  const float distanceSquared = distance.MagSquared();
  if (!(distanceSquared >= minDistance && distanceSquared <= maxDistance)) {
    return;
  }
  if (isPlayer) {
    if (logic.GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed) {
      const CTransform4f playerXf = logic.GetPlayer()->GetTransform();
      CVector3f direction = GetTranslation() - playerXf.GetTranslation();
      if (direction.IsNormalizable()) {
        direction.Normalize();
        const float dot = CVector3f::Dot(playerXf.GetColumn(2), direction);
        knockBackScale *= rstl::max_val(dot * dot * 0.88f, 1.f - 0.88f);
      }
    }
    const CVector3f velocity = logic.GetPlayer()->GetVelocityWR(mgr);
    if (velocity.Magnitude() > 40.f) {
      mTimeSinceHitPlayer = 0.2666f;
    }
  }
  damage.SetKnockBackPower(knockBackScale * mDamageInfo.GetKnockBackPower());
  if (isPlayer && (mTimeSinceHitPlayerInAir >= 0.1333f || mTimeSinceHitPlayer >= 0.2666f)) {
    return;
  }
  if (WasAlreadyDamaged(actor.GetUniqueId())) {
    damage.SetDamage(0.f);
    logic.ApplyDamage(mgr, GetUniqueId(), actor.GetUniqueId(), GetUniqueId(), damage,
                      NStateManagerLogicDefaults::default_damage_filter(),
                      NStateManagerLogicDefaults::default_knockback_dir(), rstl::optional_object< CVector3f >(), true);
  } else {
    logic.ApplyDamage(mgr, GetUniqueId(), actor.GetUniqueId(), GetUniqueId(), damage,
                      NStateManagerLogicDefaults::default_damage_filter(),
                      NStateManagerLogicDefaults::default_knockback_dir(), rstl::optional_object< CVector3f >(), true);
    if (isPlayer && (mElectricDesc.valid() || mElectric2Desc.valid())) {
      CHUDBillboardEffectMP1::CreateHUDBillboardEffect(mgr, rstl::optional_object< TToken< CGenDescription > >(),
                                                       mElectricDesc, mElectric2Desc, skWhite,
                                                       CHUDBillboardEffectMP1::EScaleType(1));
      // The GameCube game's sound of being electrocuted.
      NMP1AudioUtils::CSfxManager::SfxStart(mShockWaveInfo.GetElectric2DescId(), *GetOwnerGOC(), 0x7f, 0x40, false,
                                            0x7f, false, 0);
    }
    mHitIds.push_back(actor.GetUniqueId());
  }
  if (isPlayerInAir) {
    mHitPlayerInAir = true;
  }
  if (isPlayer) {
    mHitPlayer = true;
  }
}

bool CShockWaveMP1::WasAlreadyDamaged(TUniqueId id) const {
  for (const TUniqueId hit : mHitIds) {
    if (hit == id) {
      return true;
    }
  }
  return false;
}

rstl::optional_object< CAABox > CShockWaveMP1::GetTouchBounds() const {
  if (mRadius > 0.f) {
    return CAABox(CVector3f(-mRadius, 0.f, -mRadius), CVector3f(mRadius, 1.f, mRadius))
        .GetTransformedAABox(GetTransform());
  }
  return rstl::optional_object< CAABox >();
}

void CShockWaveMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Registered:
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
    mElementGen.reset(NEffectUtils::construct_effect(mElementGenDesc, mgr, *GetOwnerGOC(), mParticleData.mData, nullptr,
                                                     NRenderGOC::ERenderTargetScene(0)));
    mElementGen->SetParticleEmission(true, CParticleGen::kR_Yes);
    NParticleUtilsMP1::elementgen_set_orientation(*mElementGen, GetTransform().GetRotation());
    NParticleUtilsMP1::elementgen_set_global_translation(*mElementGen, GetTranslation());
    SetThermalFlags(kTF_Hot);
    mSound = NMP1AudioUtils::CSfxManager::AddEmitter(mSoundId, *GetOwnerGOC(), GetTransform(), CVector3f::skZeroVector,
                                                     true, false, 0x7f, 0);
    mLoopedSound = NMP1AudioUtils::CSfxManager::AddEmitter(mLoopedSoundId, *GetOwnerGOC(), GetTransform(),
                                                           CVector3f::skZeroVector, true, true, 0x7f, 0);
    break;
  case kSM_Deleted:
    if (mLightId != kInvalidUniqueId) {
      logic.DeleteObjectRequest(mLightId);
      mLightId = kInvalidUniqueId;
    }
    if (mSound.IsValid()) {
      mSound.Stop();
      mSound.SetNull();
    }
    if (mLoopedSound.IsValid()) {
      mLoopedSound.Stop();
      mLoopedSound.SetNull();
    }
    break;
  default:
    break;
  }
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  logic.DeliverScriptMsg(mLightId, sender, msg);
}
