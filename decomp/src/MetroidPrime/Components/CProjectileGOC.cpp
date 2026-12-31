#include "MetroidPrime/Components/CProjectileGOC.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CExcludeCollisionFilter.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsSweptMoverCollider.hpp"
#include "Kyoto/Physics/CPhysicsUserCallbackCollisionResultFilter.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CProjectileInteractionAdapter.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CActorInteractionGOC.hpp"
#include "MetroidPrime/Components/CApplyDamageGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CExplosionGOC.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/Components/CTouchGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/SGenerateOptions.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/NPlayerUtils.hpp"
#include "MetroidPrime/NProjectile.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionCommonData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "rstl/algorithm.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_FlightEnded = {0x909ae4c2};
static const NScriptMsg::EScriptEvent skSE_TimeIsUp = {0x5d03a852};
static const NScriptMsg::EScriptEvent skSE_CollideDeath = {0xe82fcc27};
static const NScriptMsg::EScriptEvent skSE_Activated = {0x9b862201};
static const NScriptMsg::EScriptEvent skSE_CollidedWithMaterial = {0x7874c97c};
static const NScriptMsg::EScriptEvent skSE_CollidedWithFilter = {0xca311602};
static const NScriptMsg::EScriptEvent skSE_Bounced = {0xe3820509};
const NScriptMsg::EScriptEvent CProjectileGOC::skSE_BounceOriginatorIsOther = {0x854afa53};
static const NScriptMsg::EScriptEvent skSE_HitFloor = {0x60a2cfe4};
static const NScriptMsg::EScriptEvent skSE_HitWall = {0x9cb2c97c};
static const NScriptMsg::EScriptEvent skSE_HitCeiling = {0x90d122ac};
static const NScriptMsg::EScriptEvent skSE_HitPlayer = {0x65ebdb18};
static const NScriptMsg::EScriptEvent skSE_HitAi = {0x4c797767};
static const NScriptMsg::EScriptAction skSA_DeactivateComponent = {'ICMP'};
static const NScriptMsg::EScriptAction skSA_DeactivateGameObject = {'ICTV'};
static const NScriptMsg::EScriptLink skSL_Target = {0xdf204306};
static const NScriptMsg::EScriptLink skSL_MultiShotProjectiles = {0x85f0ad71};
static const NScriptMsg::EScriptLink skSL_IgnoredObjects = {0x9607064b};
static const NScriptMsg::EScriptLink skSL_Physics = {0xadf2ce6f};
static const NScriptMsg::EScriptLink skSL_Touch = {0x23610bfb};
static const NScriptMsg::EScriptLink skSL_StopWhenCrashed = {0xfb14b307};
static const NScriptMsg::EScriptLink skSL_Damage = {0xca5e81e3};
static const NScriptMsg::EScriptLink skSL_TouchDamage = {0x2e27e320};
static const NScriptMsg::EScriptLink skSL_VelocitySource = {0xd59d78b8};
static const EComponentInterfaceType skPhysics = EComponentInterfaceType(0xfbbdacd);
static const EComponentInterfaceType skTouchable = EComponentInterfaceType(0x3f069be4);
static const EComponentInterfaceType skActorInteraction = EComponentInterfaceType(-0x384bc25a);
static const EComponentInterfaceType skApplyDamage = EComponentInterfaceType(0x3175df36);
static const EGOComponentType skTakeDamage = EGOComponentType(-0x421b54fb);
static const EGOComponentType skProjectile = EGOComponentType(-0x496d2d75);

typedef rstl::optional_object< CTransform4f > TContactTransform;
typedef rstl::optional_object< CVector3f > TContactPoint;
typedef rstl::optional_object< CUnitVector3f > TContactNormal;

static inline rstl::rc_ptr< IProjectileMotion > OwnMotion(const rstl::auto_ptr< IProjectileMotion >& motion) {
  return motion.owns() ? rstl::rc_ptr< IProjectileMotion >(motion.release()) : rstl::rc_ptr< IProjectileMotion >();
}
static inline rstl::rc_ptr< IProjectileMotion > BuildMotion(const rstl::rc_ptr< STypedefInterfaceProperties >& data) {
  return OwnMotion(IProjectileMotion::BuildFromScriptData(InterfaceOf< SLdrIProjectileMotion >(data)));
}

// Grows the way growable_reserved_vector does.
static inline void ReserveByDouble(rstl::vector< TUniqueId >& ids, ulong count) {
  ulong capacity = ids.capacity();
  if (capacity < count) {
    capacity = capacity == 0 ? 1 : capacity * 2;
    while (capacity < count) {
      capacity *= 2;
    }
    ids.reserve(capacity);
  }
}

// The side of an impact that isn't the projectile's.
static inline const CCollisionContact& OtherContact(const CCollisionImpact& impact,
                                                    const CDynamicActorCollisionGOC& collision) {
  return impact.GetFirst().GetScriptObjectId() != collision.GetUniqueId() ? impact.GetFirst() : impact.GetSecond();
}

static inline rstl::rc_ptr< ICollisionFilter > BuildEmptyFilter() {
  return rstl::make_ncrc_ptr< CIncludeCollisionFilter >(CCollisionFilterList(0));
}

COMPONENT_CASTS_SOURCE(CProjectileGOC, 0xb692d28b)

COMPONENT_TYPE_SOURCE(CProjectileGOC, 0xb692d28b)

CProjectileGOC::CProjectileGOC(SGOComponentInfo& info)
: IProjectileGOC(info)
, mThinkSlot(*this, &CProjectileGOC::Think)
, mUpdateEffectSlot(*this, &CProjectileGOC::UpdateEffect)
, mAfterUpdatePhysicsSlot(*this, &CProjectileGOC::AfterUpdatePhysics)
, mCinematicStartSlot(*this, &CProjectileGOC::OnCinematicStart)
, x1c0_(kInvalidUniqueId)
, mPhysics(nullptr)
, mTouch(nullptr)
, mDamage(nullptr)
, mDamageResult(CDamageResult::skNone)
, mWasActive(false)
, mBouncer(Properties< SLdrProjectile >().mProjectileCollisionDataNew.x114_
               ? NEW CProjectileBouncer(Properties< SLdrProjectile >().mProjectileCollisionDataNew.x0_)
               : nullptr)
, mNoDamageBouncer(Properties< SLdrProjectile >().mProjectileCollisionDataNew.x115_
                       ? NEW CProjectileBouncer(Properties< SLdrProjectile >().mProjectileCollisionDataNew.x60_)
                       : nullptr)
, mMover(BuildMotion(Properties< SLdrProjectile >().mProjectileLaunchData.x38_))
, mMoverStarted(false)
, mWaitingForEndOfFlightEffect(false)
, mEnded(false)
, mIgnoresOriginator(Properties< SLdrProjectile >().x2b6_)
, mVelocity(0.f, 0.f, 0.f)
, mFlightEffectDelay(AsReal(Properties< SLdrProjectile >().mProjectileLifetimeData.xb8_))
, mWaitsForLaunchEffect(Properties< SLdrProjectile >().mProjectileLifetimeData.xce_)
, mLaunchEffectId(kInvalidUniqueId)
, mCollisionDelay(CMath::FastMax(AsReal(Properties< SLdrProjectile >().mProjectileCollisionDataNew.x110_), 0.f))
, mCurrentTime(0.f)
, mLifetime(0.f)
, mLifetimeScale(0.f)
, mLimitsLifetimeChange(Properties< SLdrProjectile >().mProjectileLifetimeData.xc8_)
, mMaxLifetimeExtension(mLimitsLifetimeChange ? Properties< SLdrProjectile >().mProjectileLifetimeData.xac_ : 1e+08f)
, mFrameCount(0)
, mRotationTime(0.f)
, mRotates(false)
, mAutoRotation(true)
, mLimitsTravelDistance(Properties< SLdrProjectile >().mProjectileLifetimeData.xc9_)
, mTravelDistance(0.f)
, mMaxTravelDistance(mLimitsTravelDistance ? Properties< SLdrProjectile >().mProjectileLifetimeData.xb0_ : 1e+08f)
, mLimitsTravelDistanceChange(Properties< SLdrProjectile >().mProjectileLifetimeData.xca_)
, mMaxTravelDistanceExtension(mLimitsTravelDistanceChange ? Properties< SLdrProjectile >().mProjectileLifetimeData.xb4_
                                                          : 1e+08f)
, mLifetimeProtectionCount(0)
, mRotation(1.f, 0.f, 0.f, 0.f)
, mRotationSpeed(0.f, 0.f, 0.f)
, mOriginatorId(kInvalidUniqueId)
, mOriginatorVelocity(0.f, 0.f, 0.f)
, mOriginatorPosition(0.f, 0.f, 0.f)
, mOriginatorRotation(CTransform4f::skIdentity)
, mLinkedObjectVelocity(0.f, 0.f, 0.f)
, mScaleStart(Properties< SLdrProjectile >().mProjectileLifetimeData.xc4_ * 0.01f)
, mStartScale(1.f, 1.f, 1.f)
, mEndScale(1.f, 1.f, 1.f)
, mColorFadeInEnd(Properties< SLdrProjectile >().mProjectileLifetimeData.mProjectileColorFadeData.x30_ * 0.01f)
, mColorFadeInScale(mColorFadeInEnd > 1.1920929e-07f ? ReciprocalEstimateF(mColorFadeInEnd) : 0.f)
, mColorFadeOutStart(Properties< SLdrProjectile >().mProjectileLifetimeData.mProjectileColorFadeData.x34_ * 0.01f) {
  const SLdrProjectile& props = Properties< SLdrProjectile >();
  mMotions.reserve(props.x288_.size());
  for (const rstl::rc_ptr< SLdrIProjectileMotion >& motion : props.x288_) {
    mMotions.push_back(OwnMotion(IProjectileMotion::BuildFromScriptData(motion)));
  }
}

CProjectileGOC::~CProjectileGOC() {}

void CProjectileGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_Projectiles)->RemoveObject(*this);
  EntityGOC()->ClearIsProjectile();
  if (mFlightSoundHandle.IsValid() && mFlightSoundHandle.IsPlaying()) {
    mFlightSoundHandle.Stop();
  }
  mThinkSlot.Disconnect();
  mUpdateEffectSlot.Disconnect();
  mCollidedWithSlot.reset();
  mTouchSlot.reset();
  mAfterUpdatePhysicsSlot.Disconnect();
  mCinematicStartSlot.Disconnect();
  mFlightEffects.clear();
}

void CProjectileGOC::OnAction_Explode(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Explode(mgr);
  }
}

void CProjectileGOC::OnAction_QuietDeath(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skSE_FlightEnded, mgr);
    EndFlight(mgr);
  }
}

void CProjectileGOC::OnAction_ClearMover(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    ClearMover();
  }
}

void CProjectileGOC::OnAction_TeleportToOriginator(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  if (msg.GetOriginator().mTransform.valid()) {
    const CTransform4f& xf = *msg.GetOriginator().mTransform;
    if (CPhysicsObject* const object = mPhysics->PhysicsObject(mgr)) {
      object->TeleportObject(xf, CPhysicsObject::ERetainPrevious(0));
    }
    EntityGOC()->SetTransform(xf);
  }
  SetupOriginator(mgr, msg.GetOriginator().mId);
  ClearMover();
  mMover = BuildMotion(Properties< SLdrProjectile >().mProjectileLaunchData.x38_);
  if (mMover) {
    mMover->Init(*this, mgr);
    mMoverStarted = true;
  }
}

void CProjectileGOC::OnAction_RequestSecondaryMotion(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mMover) {
    mMover->RequestSecondaryMotion();
  }
}

void CProjectileGOC::OnAction_SwitchToMotionType(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    SwitchToMotionType(mgr, payload.mValue);
  }
}

void CProjectileGOC::OnAction_ModifyLifetimeByAmount(CStateManager& mgr, const CScriptMsg& msg,
                                                     const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    ModifyLifetimeByAmount(payload.mValue);
  }
}

void CProjectileGOC::Think(CStateManager& mgr, float dt) {
  const SLdrProjectile& props = Properties< SLdrProjectile >();
  if (!props.x2b8_) {
    dt = mgr.TimeDilation()->GetTimeStep();
  }
  if (!mWaitingForEndOfFlightEffect) {
    CEntityGOC& entity = *EntityGOC();
    bool done = false;
    if (mMoverStarted && mMover) {
      mMover->Think(*this, dt, mgr);
      done = mMover->IsDone(mgr, *this);
      if (const CPhysicsObject* const object = mPhysics->GetPhysicsObject(mgr)) {
        mVelocity = object->GetState().GetVelocity();
      }
    }
    if (props.mProjectileCollisionDataNew.x116_) {
      UpdateRidingPlatform(mgr);
    }
    const float delay = mCollisionDelay;
    mCollisionDelay = CMath::FastMax(delay - dt, 0.f);
    if (delay != 0.f && mCollisionDelay == 0.f) {
      mPhysics->SetCollisionFilter(mgr, mCollisionFilter);
    }
    mCurrentTime += dt;
    mFrameCount = mgr.GetFrameCount();
    if (mRotates) {
      mRotationTime = mCurrentTime;
    }
    if (mScaleStart != 1.f) {
      const float part = mCurrentTime >= mLifetime ? 1.f : mCurrentTime * mLifetimeScale;
      if (part > mScaleStart) {
        const float t = (part - mScaleStart) * FastReciprocalF(1.f - mScaleStart);
        entity.SetScale(mStartScale * (1.f - t) + mEndScale * t);
      } else {
        entity.SetScale(mStartScale);
      }
    }
    if (mIgnoresOriginator && props.x2b0_ <= mCurrentTime) {
      mIgnoresOriginator = false;
      const CCollisionMaterial added = NCollisionFilterUtils::build_collision_material(props.mCollisionFilters);
      CCollisionMaterial material = mPhysics->GetCollisionMaterial(mgr);
      material.UnionWith(added);
      mPhysics->SetCollisionMaterial(mgr, material);
    }
    bool timeIsUp = mLifetime <= mCurrentTime;
    if (mLimitsTravelDistance) {
      mTravelDistance += dt * mVelocity.Magnitude();
      timeIsUp = timeIsUp || mMaxTravelDistance < mTravelDistance;
    }
    if (done || (timeIsUp && mLifetimeProtectionCount < 1)) {
      QueueScriptMsgs(skSE_FlightEnded, mgr);
      QueueScriptMsgs(skSE_TimeIsUp, mgr);
      if ((timeIsUp && props.mProjectileLifetimeData.xcb_) || (done && props.mProjectileLifetimeData.xcc_)) {
        Crash(mgr, kInvalidUniqueId, nullptr, TContactTransform(), NProjectile::EProjectileCollisionEntityTypeFilter(0),
              TContactPoint(), TContactNormal());
      } else {
        EndFlight(mgr);
      }
    }
  }
  if (mFlightEffects.size() == 0 && props.mProjectileLifetimeData.x0_.size() > 0) {
    bool waits = false;
    if (mWaitsForLaunchEffect) {
      const CGameObjectComponent* const effect = mgr.GetObjectManager().GetComponentById(mLaunchEffectId);
      waits = effect != nullptr && effect->IsReallyActive();
      mWaitsForLaunchEffect = waits;
    }
    mFlightEffectDelay = CMath::FastMax(0.f, mFlightEffectDelay - dt);
    if (mFlightEffectDelay == 0.f && !waits) {
      CreateFlightEffects(mgr);
    }
  }
  if (props.mProjectileLifetimeData.xd1_) {
    UpdateColorFade(mgr);
  }
  if (mFlightEffects.size() > 0) {
    bool allEnded = true;
    for (int i = 0; i < mFlightEffects.size(); ++i) {
      if (mFlightEffects[i].get() != nullptr) {
        if (mFlightEffects[i]->IsSystemDeletable()) {
          mFlightEffects[i].reset();
        } else {
          allEnded = allEnded && !props.mProjectileLifetimeData.x0_[i].x10_;
        }
      }
    }
    if (mWaitingForEndOfFlightEffect && allEnded) {
      mgr.ObjectManager().DeleteEntityRequest(*this);
    }
  }
}

void CProjectileGOC::UpdateEffect(const CStateManager& mgr, float dt) {
  if (!Properties< SLdrProjectile >().x2b8_) {
    dt = mgr.TimeDilation()->GetTimeStep();
  }
  if (mMover) {
    mMover->UpdateEffect(mgr, *this, dt);
  }
  if (mFlightEffects.size() > 0) {
    const NParticle::TUpdateFlags flags = NEffectUtils::get_update_flags(mgr);
    const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
    for (int i = 0; i < mFlightEffects.size(); ++i) {
      if (CParticleGen* const effect = mFlightEffects[i].get()) {
        NEffectUtils::update_effect_transform(*effect, placement.mTransform, placement.mScale);
        effect->Update(dt, flags);
      }
    }
  }
}

void CProjectileGOC::AfterUpdatePhysics(CStateManager& mgr, float dt) {
  if (!Properties< SLdrProjectile >().x2b8_) {
    dt = mgr.TimeDilation()->GetTimeStep();
  }
  if (!mWaitingForEndOfFlightEffect && !mEnded) {
    if (mMoverStarted && mMover && mMover->IsDone(mgr, *this)) {
      QueueScriptMsgs(skSE_FlightEnded, mgr);
      if (Properties< SLdrProjectile >().mProjectileLifetimeData.xcc_) {
        Crash(mgr, kInvalidUniqueId, nullptr, TContactTransform(), NProjectile::EProjectileCollisionEntityTypeFilter(0),
              TContactPoint(), TContactNormal());
      } else {
        EndFlight(mgr);
      }
    }
    const CPhysicsObject* const object = mPhysics->GetPhysicsObject(mgr);
    if (object != nullptr && mFlightSoundHandle.IsValid()) {
      const CTransform4f xf = object->GetTransform();
      const CVector3f delta = object->GetState().GetTranslation() - object->GetState().GetPreviousTranslation();
      mFlightSoundHandle.SetTransformAndFrameDelta(xf, delta, dt);
    }
  }
  UpdateEntityRotation(mgr);
}

void CProjectileGOC::OnCinematicStart(CStateManager& mgr) {
  if (Properties< SLdrProjectile >().x2b4_) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

NScriptMsg::EScriptLink CProjectileGOC::GetTargetLink() const {
  return skSL_Target;
}

NScriptMsg::EScriptLink CProjectileGOC::GetMultiShotProjectilesLink() const {
  return skSL_MultiShotProjectiles;
}

void CProjectileGOC::SwitchToMotionType(CStateManager& mgr, const CDataEnumValue& type) {
  for (const rstl::rc_ptr< IProjectileMotion >& motion : mMotions) {
    if (motion && motion->GetCommonMotionData().x0_ == type && mMover != motion) {
      mMover = motion;
      mMover->Init(*this, mgr);
      mMoverStarted = true;
      return;
    }
  }
}

void CProjectileGOC::ClearMover() {
  mMover.reset();
}

void CProjectileGOC::AddIgnoreId(TUniqueId id) {
  if (!IsIgnoringEntity(id)) {
    ReserveByDouble(mIgnoredIds, ulong(mIgnoredIds.size()) + 1);
    mIgnoredIds.push_back(id);

    rstl::sort(mIgnoredIds.begin(), mIgnoredIds.end());
  }
}

bool CProjectileGOC::IsIgnoringEntity(TUniqueId id) const {
  const rstl::vector< TUniqueId >::const_iterator end = mIgnoredIds.end();
  const rstl::vector< TUniqueId >::const_iterator it = rstl::lower_bound(mIgnoredIds.begin(), end, id, rstl::less< TUniqueId >());
  return it != end && !(id < *it);
}

void CProjectileGOC::ApplyDamage(CStateManager& mgr, TUniqueId id) {
  if (mDamage != nullptr) {
    mDamage->ApplyDamage(mgr, id, kInvalidUniqueId, TContactTransform());
  }
}

void CProjectileGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(ShouldThink());
  EntityGOC()->GetArea()->UpdateEffects().Connect(mUpdateEffectSlot);
  mUpdateEffectSlot.SetActive(active);
  EntityGOC()->GetArea()->AfterPhysics().Connect(mAfterUpdatePhysicsSlot);
  mAfterUpdatePhysicsSlot.SetActive(active);
  EntityGOC()->GetArea()->CinematicStarted().Connect(mCinematicStartSlot);
  mCinematicStartSlot.SetActive(active);
  if (active) {
    if (mCollidedWithSlot.get() == nullptr) {
      mCollidedWithSlot = mPhysics->AddCollidedWithCallback(
          TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC&, const CCollisionInfoList& >(
              this, &CProjectileGOC::CollidedWith));
    }
    if (mTouch != nullptr && mTouchSlot.get() == nullptr) {
      mTouchSlot = mTouch->ConnectTouchCallback(
          TFunctorR< void, CStateManager&, ITouchableGOC&, ITouchableGOC& >(this, &CProjectileGOC::Touch));
    }
  } else {
    mCollidedWithSlot.reset();
    mTouchSlot.reset();
  }
}

bool CProjectileGOC::ShouldThink() const {
  return IsReallyActive() && !mEnded;
}

void CProjectileGOC::CollidedWith(CStateManager& mgr, CDynamicActorCollisionGOC& collision,
                                  const CCollisionInfoList& list) {
  if (mWaitingForEndOfFlightEffect || mEnded || list.GetInfos().size() == 0) {
    return;
  }
  if (Properties< SLdrProjectile >().mProjectileCollisionDataNew.x11e_) {
    CheckForCollidedWithMaterialType(mgr, collision, list);
  }
  if (Properties< SLdrProjectile >().mProjectileCollisionDataNew.x11f_ && mCollidedWithFilter) {
    CheckForCollidedWithFilterPass(mgr, collision, list);
  }
  bool bounced = false;
  if (mDamage != nullptr && Properties< SLdrProjectile >().mProjectileCollisionDataNew.x115_) {
    mDamagedEntities.clear();
    CDamageInfo damage(mDamage->GetDamageInfo());
    damage.SetRadius(0.f);
    for (const CCollisionImpact& impact : list.GetImpacts()) {
      const CCollisionContact& contact = OtherContact(impact, collision);
      const CGameObjectComponent* const component =
          mgr.GetObjectManager().GetComponentById(contact.GetScriptObjectId());
      if (component == nullptr || component->EntityGOC() == nullptr) {
        continue;
      }
      const TUniqueId& id = component->EntityGOC()->GetUniqueId();
      if (rstl::find(mDamagedEntities.begin(), mDamagedEntities.end(), id) != mDamagedEntities.end()) {
        continue;
      }
      mDamagedEntities.reserve_by_double_for_push_back_if_overflowed();
      mDamagedEntities.push_back(id);
      mDamageResult = CDamageResult::skNone;
      NDamageUtil::ApplyDamage(mgr, GetUniqueId(), contact.GetScriptObjectId(), damage,
                               TFunctorR< void, CStateManager&, const CDamageResult& >(
                                   this, &CProjectileGOC::DamageResultCallback_Collision),
                               rstl::growable_reserved_vector< TUniqueId, 32 >());
      if (mDamageResult.mResult == CDamageResult::EResult(1) && mNoDamageBouncer->CheckForBounce(*mPhysics, list)) {
        mNoDamageBouncer->DoBounce(mgr, *this, *mPhysics, list);
        bounced = true;
        break;
      }
    }
  }
  if (!bounced) {
    bounced =
        mMover && mMover->IsBounceAllowed(mgr, *this, collision, list) && mMover->DoBounce(mgr, *this, collision, list);
  }
  if (!bounced && mBouncer.get() != nullptr && mBouncer->CheckForBounce(collision, list) &&
      (!mMover || mMover->IsBounceAllowed(mgr, *this, collision, list))) {
    mBouncer->DoBounce(mgr, *this, collision, list);
    bounced = true;
  }
  if (bounced) {
    QueueScriptMsgs(skSE_Bounced, mgr);
    if (mMover) {
      mMover->OnBounce(*this, mgr);
    }
  } else {
    bool collided = false;
    for (const CCollisionImpact& impact : list.GetImpacts()) {
      const bool firstIsOther = impact.GetFirst().GetScriptObjectId() != collision.GetUniqueId();
      const CCollisionContact& other = firstIsOther ? impact.GetFirst() : impact.GetSecond();
      if (!collided) {
        const CCollisionContact& own = firstIsOther ? impact.GetSecond() : impact.GetFirst();
        CollideDeath(mgr, other.GetScriptObjectId(), &other.GetMaterial(),
                     NProjectile::EProjectileCollisionEntityTypeFilter(0), TContactPoint(own.GetCollisionPoint(list)),
                     TContactNormal(other.GetNormal()));
      }
      const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(other.GetScriptObjectId());
      const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
      if (entity != nullptr && entity->IsPlayer()) {
        QueueScriptMsgs(skSE_HitPlayer, mgr,
                        NScriptMsg::SOriginator(entity->GetUniqueId(), entity->Placement().mTransform));
        break;
      } else if (entity != nullptr && entity->HasAnyFlag(0x100)) {
        QueueScriptMsgs(skSE_HitAi, mgr,
                        NScriptMsg::SOriginator(entity->GetUniqueId(), entity->Placement().mTransform));
        break;
      } else if (NCollisionUtils::is_floor(other.GetMaterial(), other.GetNormal())) {
        QueueScriptMsgs(skSE_HitFloor, mgr, OriginatorOf(*this));
        break;
      } else if (NCollisionUtils::is_wall(other.GetMaterial(), other.GetNormal())) {
        QueueScriptMsgs(skSE_HitWall, mgr, OriginatorOf(*this));
        break;
      } else if (NCollisionUtils::is_ceiling(other.GetMaterial(), other.GetNormal())) {
        QueueScriptMsgs(skSE_HitCeiling, mgr, OriginatorOf(*this));
        break;
      }
      collided = true;
    }
  }
  if (Properties< SLdrProjectile >().mProjectileCollisionDataNew.x11a_) {
    mMover.reset();
  }
  if (Properties< SLdrProjectile >().mProjectileLifetimeData.xd0_) {
    mRotates = false;
    mAutoRotation = false;
  }
}

void CProjectileGOC::Touch(CStateManager& mgr, ITouchableGOC& own, ITouchableGOC& other) {
  if (mWaitingForEndOfFlightEffect || mEnded || ShouldIgnoreContact(mgr, other.GetEntityUniqueId()) ||
      mCollisionDelay > 0.f) {
    return;
  }
  if (CApplyDamageGOC* const damage = TouchDamageGOC(mgr)) {
    damage->ApplyDamage(
        mgr, other.GetUniqueId(), mDamagedEntities, TContactTransform(),
        TFunctorR< void, CStateManager&, const CDamageResult& >(this, &CProjectileGOC::DamageResultCallback_Touch));
  }
}

void CProjectileGOC::SetCollisionMaterialsAndFilters(CStateManager& mgr) {
  CPhysicsObject* const object = mPhysics->PhysicsObject(mgr);
  if (object == nullptr) {
    return;
  }
  const SLdrProjectileCollisionDataNew& data = Properties< SLdrProjectile >().mProjectileCollisionDataNew;
  if (data.xf8_) {
    mCollisionFilter =
        ICollisionFilterType::BuildFromScriptData(InterfaceOf< SLdrICollisionFilterType >(data.xf8_))->BuildFilter();
    if (mCollisionDelay > 0.f) {
      mPhysics->SetCollisionFilter(mgr, BuildEmptyFilter());
    } else {
      mPhysics->SetCollisionFilter(mgr, mCollisionFilter);
    }
  }
  object->State().SetCollisionResultFilter(
      rstl::make_ncrc_ptr< CPhysicsUserCallbackCollisionResultFilter >(
          CPhysicsUserCallbackCollisionResultFilter::callback(this, &CProjectileGOC::CollisionResultCallback), &mgr));
}

void CProjectileGOC::CollisionResultCallback(const TPhysicsObjectId& id, const CCollisionInfoList& list,
                                             CCollisionInfoList& out, const CPhysicsMotionState& state,
                                             void* const user) {
  const CStateManager& mgr = *static_cast< const CStateManager* >(user);
  // The end is looked up each time: the motion may change the list.
  for (CCollisionInfoList::infos::const_iterator it = list.GetInfos().begin(); it != list.GetInfos().end(); ++it) {
    const CCollisionInfo& info = *it;
    bool collides = true;
    if (info.GetImpactCount() > 0) {
      const CCollisionImpact& impact = info.GetImpact(list, 0);
      const CCollisionContact& other =
          impact.GetFirst().GetPhysicsObjectId() != id ? impact.GetFirst() : impact.GetSecond();
      const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(other.GetScriptObjectId());
      if (component != nullptr && component->EntityGOC() != nullptr) {
        collides = !ShouldIgnoreContact(mgr, component->EntityGOC()->GetUniqueId());
      }
    }
    if (mMover) {
      collides &= mMover->CollisionResultCallback(mgr, *this, list, info);
    }
    if (collides) {
      NPhysicsUtils::copy_collision_info(list, info, out);
    }
  }
}

bool CProjectileGOC::ShouldIgnoreContact(const CStateManager& mgr, TUniqueId id) const {
  bool ignore = IsIgnoringEntity(id);
  if (mIgnoresOriginator) {
    ignore |= mOriginatorId == id;
  }
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return ignore;
  }
  const CProjectileGOC* const other = static_cast< const CProjectileGOC* >(
      mgr.GetObjectManager().GetComponentById(component->EntityGOC()->GetFirstComponentByComponentType(skProjectile)));
  if (other == nullptr) {
    return ignore;
  }
  if (!(other->mLifetime > 0.f) || other->mEnded) {
    return true;
  }
  const TUniqueId takeDamageId = EntityGOC()->GetFirstComponentByComponentType(skTakeDamage);
  if (takeDamageId != kInvalidUniqueId) {
    if (const CGameObjectComponent* const takeDamage =
            const_cast< CStateManagerObject& >(mgr.GetObjectManager()).ComponentById(takeDamageId)) {
      if (other->mDamage != nullptr) {
        ignore |= static_cast< const CTakeDamageGOC* >(takeDamage)->IsHurtBy(mgr, other->mDamage->GetDamageInfo());
      }
    }
  }
  return ignore;
}

CApplyDamageGOC* CProjectileGOC::TouchDamageGOC(CStateManager& mgr) {
  return CApplyDamageGOC::CastToPtr(
      mgr.ObjectManager().ComponentById(FindLinkedComponent(mgr.GetObjectManager(), skSL_TouchDamage, skApplyDamage)));
}

IProjectileGOC::SDamagedEntities& CProjectileGOC::DamagedEntities() {
  return mDamagedEntities;
}

void CProjectileGOC::DamageResultCallback_Touch(CStateManager& mgr, const CDamageResult& result) {
  if (uint(result.mResult) - 2u < 5u) {
    mDamagedEntities.reserve_by_double_for_push_back_if_overflowed();
    mDamagedEntities.push_back(result.mTargetId);
  }
}

void CProjectileGOC::EnteredLiquid(CStateManager& mgr, TUniqueId liquid) {
  if (Properties< SLdrProjectile >().mProjectileCollisionDataNew.x11b_ && !mWaitingForEndOfFlightEffect && !mEnded) {
    CollideDeath(mgr, liquid, nullptr, NProjectile::EProjectileCollisionEntityTypeFilter(5), TContactPoint(),
                 TContactNormal());
  }
}

void CProjectileGOC::CollideDeath(CStateManager& mgr, TUniqueId id, const CCollisionMaterial* material,
                                  NProjectile::EProjectileCollisionEntityTypeFilter filter, TContactPoint point,
                                  TContactNormal normal) {
  const SLdrProjectileCollisionDataNew& data = Properties< SLdrProjectile >().mProjectileCollisionDataNew;
  if (!data.x117_ && (int(filter) != 5 || !data.x11b_)) {
    return;
  }
  UpdateEntityRotation(mgr);
  QueueScriptMsgs(skSE_FlightEnded, mgr);
  TContactTransform contact;
  if (point.valid() && normal.valid()) {
    contact = NProjectile::GetOriginatorTransformForContact(*point, *normal);
  }
  if (contact.valid() && Properties< SLdrProjectile >().mProjectileCollisionDataNew.x119_) {
    QueueScriptMsgs(skSE_CollideDeath, mgr, NScriptMsg::SOriginator(GetUniqueId(), *contact));
  } else {
    QueueScriptMsgs(skSE_CollideDeath, mgr);
  }
  Crash(mgr, id, material, contact, filter, TContactPoint(), TContactNormal());
}

CVector3f CProjectileGOC::GetOriginatorVelocity(NProjectile::EOriginatorVelocityOptions options,
                                                CVector3f direction) const {
  return GetReferenceVelocity(options, direction, mOriginatorVelocity);
}

CVector3f CProjectileGOC::GetReferenceVelocity(NProjectile::EOriginatorVelocityOptions options, CVector3f direction,
                                               const CVector3f& velocity) const {
  switch (int(options)) {
  case 1:
    return velocity;
  case 2:
    if (direction.IsNormalizable()) {
      const CVector3f normal = direction.AsNormalized();
      return normal *
             (velocity.GetX() * normal.GetX() + velocity.GetY() * normal.GetY() + velocity.GetZ() * normal.GetZ());
    }
    break;
  case 3:
    return CVector3f(velocity.GetX(), 0.f, 0.f);
  case 4:
    return CVector3f(0.f, velocity.GetY(), 0.f);
  case 5:
    return CVector3f(0.f, 0.f, velocity.GetZ());
  }
  return CVector3f(0.f, 0.f, 0.f);
}

CVector3f CProjectileGOC::GetLinkedObjectVelocity(NProjectile::EOriginatorVelocityOptions options,
                                                  CVector3f direction) const {
  return GetReferenceVelocity(options, direction, mLinkedObjectVelocity);
}

const CDynamicActorCollisionGOC* CProjectileGOC::GetPhysicsGOC() const {
  return mPhysics;
}

void CProjectileGOC::UpdateRidingPlatform(CStateManager& mgr) {
  CPhysicsObject* const object = mPhysics->PhysicsObject(mgr);
  if (object == nullptr) {
    return;
  }
  if (!mTerrainAlignment
           ->SearchForTerrainAtPosition(mgr, *mPhysics, object->GetState().GetTranslation(), TContactPoint(),
                                        TContactPoint())
           .valid()) {
    return;
  }
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CGameObjectComponent* const terrain = objects.GetComponentById(mTerrainAlignment->GetTerrainComponentId());
  if (terrain == nullptr || terrain->EntityGOC() == nullptr) {
    return;
  }
  const IPhysicsGOC* const physics = static_cast< const IPhysicsGOC* >(
      objects.GetComponentById(terrain->EntityGOC()->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skPhysics)));
  if (physics == nullptr) {
    return;
  }
  const CPhysicsObject* const platform = physics->GetPhysicsObject(mgr);
  if (platform != nullptr && platform->GetState().CanBeRidden()) {
    object->State().SetRiderController(platform->GetId());
  }
}

void CProjectileGOC::Crash(CStateManager& mgr, TUniqueId id, const CCollisionMaterial* material, TContactTransform xf,
                           NProjectile::EProjectileCollisionEntityTypeFilter filter, TContactPoint point,
                           TContactNormal normal) {
  if (material != nullptr) {
    const uint filters = material->GetFilters();
    if (filters & 4) {
      filter = NProjectile::EProjectileCollisionEntityTypeFilter(1);
    } else if (filters & 1) {
      filter = NProjectile::EProjectileCollisionEntityTypeFilter(2);
    } else if (filters & 2) {
      filter = NProjectile::EProjectileCollisionEntityTypeFilter(3);
    } else if (filters & 0x10) {
      filter = NProjectile::EProjectileCollisionEntityTypeFilter(4);
    }
  }
  if (const SLdrProjectileCollisionResponseData* const response = GetCollisionResponseData(filter)) {
    const rstl::optional_object< CModelLightingData > lighting =
        GetLightingDataForExplosion(mgr, response->mExplosionData);
    const CEntityGOC& entity = *EntityGOC();
    CTransform4f place = entity.Placement().mTransform;
    if (response->x3c_ && xf.valid()) {
      place = *xf;
    } else {
      place = CTransform4f::Translate(entity.Placement().mTranslation);
    }
    CExplosionGOC::CreateExplosion(mgr, GetUniqueId(), entity.GetAreaId(), place, CVector3f::skOneVector,
                                   response->mExplosionData, lighting, kInvalidUniqueId);
  }
  if (mDamage != nullptr) {
    TContactTransform contact;
    if (Properties< SLdrProjectile >().mProjectileCollisionDataNew.x118_ && point.valid() && normal.valid()) {
      contact = NProjectile::GetOriginatorTransformForContact(*point, *normal);
    }
    mDamage->ApplyDamage(mgr, id, mDamagedEntities, contact, TFunctorR< void, CStateManager&, const CDamageResult& >());
  }
  if (ShouldWaitForEndOfFlightEffect() && Properties< SLdrProjectile >().mProjectileCollisionDataNew.x11c_) {
    if (CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(x1c0_)) {
      component->QueueScriptMsgToSelf(skSA_DeactivateComponent, rstl::rc_ptr< const SLdrActionPayload >());
    }
  }
  EndFlight(mgr);
}

void CProjectileGOC::EndFlight(CStateManager& mgr) {
  if (ShouldWaitForEndOfFlightEffect()) {
    SetWaitForEndOfFlightEffect(mgr);
  } else {
    QueueScriptMsgToGameObject(skSA_DeactivateGameObject, rstl::rc_ptr< const SLdrActionPayload >());
    mEnded = true;
    mThinkSlot.SetActive(false);
  }
  StopPhysics(mgr);
}

void CProjectileGOC::CreateFlightEffects(CStateManager& mgr) {
  const SLdrProjectileLifetimeData& data = Properties< SLdrProjectile >().mProjectileLifetimeData;
  if (data.x0_.size() < 1) {
    return;
  }
  const CEntityGOC& entity = *EntityGOC();
  mFlightEffects.resize(data.x0_.size());
  rstl::optional_object< CModelLightingData > lighting = GetLightingDataForFlightEffects(mgr);
  for (int i = 0; i < Properties< SLdrProjectile >().mProjectileLifetimeData.x0_.size(); ++i) {
    const CObjectId& id = Properties< SLdrProjectile >().mProjectileLifetimeData.x0_[i].x0_;
    if (id != gkInvalidAssetId) {
      mFlightEffects[i].reset(NEffectUtils::construct_effect(id, mgr, *this, mExternalData.mData,
                                                             lighting.valid() ? &*lighting : nullptr,
                                                             NRenderGOC::ERenderTargetScene(0)));
    }
  }
  UpdateFlightEffectTransforms(entity.Placement().mTransform, entity.Placement().mScale);
}

void CProjectileGOC::UpdateColorFade(CStateManager& mgr) {
  const SLdrProjectileColorFadeData& data =
      Properties< SLdrProjectile >().mProjectileLifetimeData.mProjectileColorFadeData;
  CColor4f color = data.x10_;
  const float part = mLifetimeScale * rstl::min_val(mLifetime, mCurrentTime);
  if (part <= mColorFadeInEnd) {
    const float t = mColorFadeInEnd > 0.f ? part * mColorFadeInScale : 0.f;
    if (data.x38_) {
      const float strength = 1.f - t;
      SetColorEffect(
          mgr, IRenderMethod::EColorEffect(0),
          CColor4f(strength * data.x0_.GetRed(), strength * data.x0_.GetGreen(), strength * data.x0_.GetBlue(), 1.f));
      return;
    }
    color = CColor4f::Lerp(data.x0_, data.x10_, t);
  } else if (mColorFadeOutStart <= part) {
    if (data.x3a_ && uint(mFrameCount) % 6u >= 3u) {
      color = data.x20_;
      if (data.x39_) {
        SetColorEffect(mgr, IRenderMethod::EColorEffect(0), data.x20_);
        return;
      }
    } else {
      const float t =
          mColorFadeOutStart < 1.f
                          ? CMath::Clamp(0.f, (part - mColorFadeOutStart) * FastReciprocalF(1.f - mColorFadeOutStart),
                                         1.f)
                          : 0.f;
      if (data.x39_) {
        SetColorEffect(mgr, IRenderMethod::EColorEffect(0),
                       CColor4f(t * data.x20_.GetRed(), t * data.x20_.GetGreen(), t * data.x20_.GetBlue(), 1.f));
        return;
      }
      color = CColor4f::Lerp(data.x10_, data.x20_, t);
    }
  }
  SetColorEffect(mgr, IRenderMethod::EColorEffect(3), color);
}

void CProjectileGOC::SetColorEffect(CStateManager& mgr, IRenderMethod::EColorEffect effect, const CColor4f& color) {
  if (IRenderMethod* const method = EntityGOC()->FirstRenderMethod(mgr)) {
    method->SetColorEffect(effect, color);
  }
}

void CProjectileGOC::UpdateFlightEffectTransforms(const CTransform4f& xf, const CVector3f& scale) {
  for (const rstl::single_ptr< CParticleGen >& effect : mFlightEffects) {
    if (effect.get() != nullptr) {
      NEffectUtils::update_effect_transform(*effect, xf, scale);
    }
  }
}

void CProjectileGOC::BuildIgnoreIdList(CStateManager& mgr) {
  rstl::vector< TUniqueId > ids;
  FindLinkedObjects(mgr.GetObjectManager(), skSL_IgnoredObjects, ids);
  mIgnoredIds.assign(ids.begin(), ids.end());
  rstl::sort(mIgnoredIds.begin(), mIgnoredIds.end());
}

void CProjectileGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  Create_SharedWithGenerationReset(mgr, info.x4_);
}

void CProjectileGOC::Create_SharedWithGenerationReset(CStateManager& mgr, TUniqueId originator) {
  SetupOriginator(mgr, originator);
  SetupLinkedObject(mgr);
}

void CProjectileGOC::SetupOriginator(CStateManager& mgr, TUniqueId id) {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CGameObjectComponent* const component = objects.GetComponentById(id);
  mOriginatorId = component != nullptr ? component->GetEntityUniqueId() : kInvalidUniqueId;
  if (id == kInvalidUniqueId) {
    return;
  }
  const CGameObjectComponent* const originator = objects.GetComponentById(id);
  if (originator == nullptr || originator->EntityGOC() == nullptr) {
    return;
  }
  const CEntityGOC& entity = *originator->EntityGOC();
  mOriginatorRotation = entity.Placement().mTransform.GetRotation();
  mOriginatorPosition = entity.Placement().mTranslation;
  mOriginatorVelocity = CalculateReferenceVelocity(mgr, entity.GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skPhysics));
}

void CProjectileGOC::SetupLinkedObject(CStateManager& mgr) {
  if (Properties< SLdrProjectile >().x2b9_) {
    mLinkedObjectVelocity = NPlayerUtils::GetPlayerVelocity(*mgr.GameData()->GetPlayer(), mgr);
    return;
  }
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CGameObjectComponent* const linked = objects.GetComponentById(FindLinkedObject(objects, skSL_VelocitySource));
  TUniqueId physics = kInvalidUniqueId;
  if (linked != nullptr && linked->EntityGOC() != nullptr) {
    physics = linked->EntityGOC()->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skPhysics);
  }
  mLinkedObjectVelocity = CalculateReferenceVelocity(mgr, physics);
}

CVector3f CProjectileGOC::CalculateReferenceVelocity(CStateManager& mgr, TUniqueId id) const {
  CVector3f velocity = CVector3f::skZeroVector;
  IPhysicsGOC* const physics = static_cast< IPhysicsGOC* >(mgr.ObjectManager().ComponentById(id));
  if (physics == nullptr) {
    return velocity;
  }
  const CPhysicsObject* const object = physics->GetPhysicsObject(mgr);
  if (object == nullptr) {
    return velocity;
  }
  velocity = object->GetState().GetVelocity();
  // It may ride something that moves and turns.
  const TPhysicsObjectId riddenId = object->GetState().GetRiderController();
  if (const CPhysicsObject* const ridden = mgr.PhysicsWorld()->GetPhysicsObjectById(riddenId)) {
    const CPhysicsState& state = ridden->GetState();
    const CQuaternion& previous = state.GetPreviousRotation();
    const CQuaternion turn = CQuaternion::Multiply(
        state.GetRotation(), CQuaternion(previous.GetScalar(), -previous.AxisX(), -previous.AxisY(), -previous.AxisZ()));
    const CVector3f offset = physics->EntityGOC()->Placement().mTranslation - state.GetTranslation();
    const CVector3f turned = turn.Transform(offset) - offset;
    const CVector3f moved = state.GetTranslation() - state.GetPreviousTranslation();
    velocity += (turned + moved) * (1.f / mgr.PhysicsWorld()->GetScaledTimeStep());
  }
  return velocity;
}

void CProjectileGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mFlightSound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(
      *gpResourceStore, Properties< SLdrProjectile >().mProjectileLifetimeData.x28_, EntityGOC()->GetAreaAssetId());
  mExternalData.SetupProxy(mgr, *this);
  EntityGOC()->SetIsProjectile();
  const CStateManagerObject& objects = mgr.GetObjectManager();
  mPhysics =
      CDynamicActorCollisionGOC::CastToPtr(mgr.ObjectManager().ComponentById(FindLinkedObject(objects, skSL_Physics)));
  mPhysics->SetMovementType(mgr, CDynamicActorCollisionGOC::EMovementType(2));
  if (Properties< SLdrProjectile >().mProjectileCollisionDataNew.x11d_) {
    if (CPhysicsObject* const object = mPhysics->PhysicsObject(mgr)) {
      mMoverCollider = rstl::rc_ptr< IPhysicsMoverCollider >(NEW CPhysicsSweptMoverCollider());
      object->State().SetMoverCollider(mMoverCollider);
    }
  }
  if (!Properties< SLdrProjectile >().x2b8_) {
    if (CPhysicsObject* const object = mPhysics->PhysicsObject(mgr)) {
      object->State().SetAffectedByTimeDilation(Properties< SLdrProjectile >().x2b8_);
    }
  }
  SetCollisionMaterialsAndFilters(mgr);
  const SLdrProjectileCollisionDataNew& data = Properties< SLdrProjectile >().mProjectileCollisionDataNew;
  if (data.x11f_ && data.xc0_) {
    mCollidedWithFilter =
        ICollisionFilterType::BuildFromScriptData(InterfaceOf< SLdrICollisionFilterType >(data.xc0_))->BuildFilter();
  }
  const TUniqueId touchId = FindLinkedObject(objects, skSL_Touch);
  if (touchId != kInvalidUniqueId) {
    CGameObjectComponent* touch = mgr.ObjectManager().ComponentById(touchId);
    if (touch != nullptr && touch->GetInterfaceType() != skTouchable) {
      touch = nullptr;
    }
    mTouch = static_cast< ITouchableGOC* >(touch);
    if (Properties< SLdrProjectile >().x248_.size() != 0) {
      if (CTouchGOC* const shaped = CTouchGOC::CastToPtr(touch)) {
        TPrimitiveShapeList shapes;
        NTouchableUtils::BuildPrimitiveShapeList(Properties< SLdrProjectile >().x248_, *EntityGOC(),
                                                 shaped->GetTouchableObjectScale(), shapes);
        shaped->SetPrimitiveShapeList(rstl::move(shapes));
      }
    }
  }
  const TUniqueId damageId = FindLinkedObject(objects, skSL_Damage);
  if (damageId != kInvalidUniqueId) {
    mDamage = CApplyDamageGOC::CastToPtr(mgr.ObjectManager().ComponentById(damageId));
  }
  EntityLoaded_SharedWithGenerationReset(mgr);
  if (mBouncer.get() != nullptr) {
    mBouncer->SetupPhysicsObject(mgr, *this);
  } else if (mNoDamageBouncer.get() != nullptr) {
    mNoDamageBouncer->SetupPhysicsObject(mgr, *this);
  }
  if (mTerrainAlignment.get() == nullptr && Properties< SLdrProjectile >().mProjectileCollisionDataNew.x116_) {
    CreateTerrainAlignment(mgr);
  }
}

void CProjectileGOC::EntityLoaded_SharedWithGenerationReset(CStateManager& mgr) {
  BuildIgnoreIdList(mgr);
  x1c0_ = FindLinkedObject(mgr.GetObjectManager(), skSL_StopWhenCrashed);
  const CEntityGOC& entity = *EntityGOC();
  mRotation = CQuaternion::FromMatrix(entity.Placement().mTransform);
  CRandom16& random = EntityGOC()->GetArea()->Random();
  const SLdrProjectileLifetimeData& data = Properties< SLdrProjectile >().mProjectileLifetimeData;
  SetLifetime(random.RangeF(data.xa4_, data.xa8_));
  const float x = random.RangeF(data.x38_.GetX(), data.x44_.GetX());
  const float y = random.RangeF(data.x38_.GetY(), data.x44_.GetY());
  const float z = random.RangeF(data.x38_.GetZ(), data.x44_.GetZ());
  mRotationSpeed = CVector3f(x, y, z);
  mRotates = true;
  mAutoRotation = true;
  mStartScale = entity.Placement().mScale;
  mEndScale = CVector3f(mStartScale.GetX() * data.x98_.GetX(), mStartScale.GetY() * data.x98_.GetY(),
                        mStartScale.GetZ() * data.x98_.GetZ());
  if (__builtin_fabsf(mScaleStart - 1.f) < 1e-05f) {
    mScaleStart = 1.f;
  }
  if (mFlightEffectDelay == 0.f && !mWaitsForLaunchEffect) {
    CreateFlightEffects(mgr);
  }
  if (IsReallyActive()) {
    QueueScriptMsgs(skSE_Activated, mgr);
  }
}

void CProjectileGOC::CreateTerrainAlignment(CStateManager& mgr) {
  mTerrainFilter = rstl::make_ncrc_ptr< CIncludeExcludeCollisionFilter >(
      CIncludeCollisionFilter(CCollisionFilterList(0xa000)), CExcludeCollisionFilter(CCollisionFilterList(5)));
  mTerrainAlignment.reset(NEW CTerrainAlignment(mTerrainFilter));
  mTerrainAlignment->SetAlignmentMode(CTerrainAlignment::kAM_Unknown0);
  mTerrainAlignment->SetF4(0);
  mTerrainAlignment->SetE8(Properties< SLdrProjectile >().mProjectileCollisionDataNew.x108_);
  if (const CPhysicsObject* const object = mPhysics->GetPhysicsObject(mgr)) {
    mTerrainAlignment->SetEC(object->GetTransformedCollisionBounds().GetCenterBottom().GetY() -
                             object->GetState().GetTranslation().GetY());
  }
}

void CProjectileGOC::SetLifetime(float time) {
  if (mLimitsLifetimeChange) {
    const float limit = mLifetime + mMaxLifetimeExtension - GetRemainingLifetime();
    mLifetime = CMath::FastMin(CMath::FastMax(0.f, time), limit);
  } else {
    mLifetime = CMath::FastMax(0.f, time);
  }
  mLifetimeScale = mLifetime > 1.1920929e-07f ? ReciprocalEstimateF(mLifetime) : 0.f;
}

void CProjectileGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  AreaEntitiesLoaded_SharedWithGenerationReset(mgr);
  CActorInteractionGOC* const interaction = static_cast< CActorInteractionGOC* >(
      mgr.ObjectManager().ComponentById(EntityGOC()->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skActorInteraction)));
  if (interaction != nullptr) {
    interaction->Configure(rstl::make_ncrc_ptr< CProjectileInteractionAdapter >(*this));
  }
  if (IsReallyActive()) {
    EntityGOC()
        ->GetArea()
        ->GameObjectSmallList(NGameObjectList::kSL_Projectiles)
        ->AddObject(mgr.GetObjectManager(), *this, false);
  }
}

void CProjectileGOC::AreaEntitiesLoaded_SharedWithGenerationReset(CStateManager& mgr) {
  if (mMover && IsReallyActive()) {
    mMover->Init(*this, mgr);
    mMoverStarted = true;
  }
  mWasActive = IsReallyActive();
  if (mWasActive) {
    CreateInitialEffects(mgr);
  }
}

void CProjectileGOC::CreateInitialEffects(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  if (mFlightSound.valid()) {
    mFlightSoundHandle = NEntityUtils::Play3DSound(entity, ***mFlightSound, 1.f);
  }
  const SLdrExplosionData& data = Properties< SLdrProjectile >().mProjectileLaunchData.mExplosionData;
  const rstl::optional_object< CModelLightingData > lighting = GetLightingDataForExplosion(mgr, data);
  mLaunchEffectId =
      CExplosionGOC::CreateExplosion(mgr, GetUniqueId(), entity.GetAreaId(), entity.Placement().mTransform,
                                     CVector3f::skOneVector, data, lighting, kInvalidUniqueId);
}

rstl::optional_object< CModelLightingData >
CProjectileGOC::GetLightingDataForExplosion(const CStateManager& mgr, const SLdrExplosionData& data) const {
  if (data.x33_) {
    if (const SLdrModelLightingData* const lighting = NLightLoaders::GetLightingDataForEntity(mgr, *EntityGOC())) {
      return NLightLoaders::build_model_lighting_data(*lighting);
    }
  }
  return rstl::optional_object< CModelLightingData >();
}

rstl::optional_object< CModelLightingData >
CProjectileGOC::GetLightingDataForFlightEffects(const CStateManager& mgr) const {
  if (Properties< SLdrProjectile >().mProjectileLifetimeData.xcd_) {
    if (const SLdrModelLightingData* const lighting = NLightLoaders::GetLightingDataForEntity(mgr, *EntityGOC())) {
      return NLightLoaders::build_model_lighting_data(*lighting);
    }
  }
  return rstl::optional_object< CModelLightingData >();
}

void CProjectileGOC::Explode(CStateManager& mgr) {
  QueueScriptMsgs(skSE_FlightEnded, mgr);
  Crash(mgr, kInvalidUniqueId, nullptr, TContactTransform(), NProjectile::EProjectileCollisionEntityTypeFilter(0),
        TContactPoint(), TContactNormal());
}

const CApplyDamageGOC* CProjectileGOC::GetTouchDamageGOC(const CStateManager& mgr) const {
  return CApplyDamageGOC::CastToPtr(
      const_cast< CStateManagerObject& >(mgr.GetObjectManager())
          .ComponentById(FindLinkedComponent(mgr.GetObjectManager(), skSL_TouchDamage, skApplyDamage)));
}

void CProjectileGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  ConnectAreaFunctorsInternal(mgr);
  if (active && !mWasActive) {
    if (!mMoverStarted && mMover) {
      mMover->Init(*this, mgr);
      mMoverStarted = true;
    }
    CreateInitialEffects(mgr);
    if (EntityGOC()->GetGeneration().mMode == 1) {
      QueueScriptMsgs(skSE_Activated, mgr);
    }
  } else if (!active && mWasActive) {
    if (EntityGOC()->GetGeneration().mMode == 1) {
      if (mFlightSoundHandle.IsValid() && mFlightSoundHandle.IsPlaying()) {
        mFlightSoundHandle.Stop();
      }
      mFlightEffects.clear();
    }
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
  mWasActive = active;
  IGameObjectSmallList* const list = EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_Projectiles);
  if (active) {
    list->UpdateObjectInList(mgr.GetObjectManager(), *this, NGameObjectList::kU_OnlyAdd);
  } else {
    list->RemoveObject(*this);
  }
}

NGeneration::EResetResult CProjectileGOC::ResetForGeneration(CStateManager& mgr,
                                                             const NGeneration::SGenerateOptions& options) {
  const SLdrProjectile& props = Properties< SLdrProjectile >();
  mDamagedEntities.clear();
  mDamageResult = CDamageResult::skNone;
  mWasActive = false;
  mMover = BuildMotion(props.mProjectileLaunchData.x38_);
  mMoverStarted = false;
  mWaitingForEndOfFlightEffect = false;
  mEnded = false;
  mIgnoresOriginator = props.x2b6_;
  mVelocity = CVector3f(0.f, 0.f, 0.f);
  mFlightEffectDelay = AsReal(props.mProjectileLifetimeData.xb8_);
  mWaitsForLaunchEffect = props.mProjectileLifetimeData.xce_;
  mLaunchEffectId = kInvalidUniqueId;
  mCurrentTime = 0.f;
  mCollisionDelay = CMath::FastMax(AsReal(props.mProjectileCollisionDataNew.x110_), 0.f);
  mLimitsLifetimeChange = props.mProjectileLifetimeData.xc8_;
  mMaxLifetimeExtension = mLimitsLifetimeChange ? props.mProjectileLifetimeData.xac_ : 1e+08f;
  mFrameCount = 0;
  mRotationTime = 0.f;
  mRotates = false;
  mAutoRotation = true;
  Create_SharedWithGenerationReset(mgr, options.mGeneratorId);
  if (mCollisionDelay > 0.f) {
    mPhysics->SetCollisionFilter(mgr, BuildEmptyFilter());
  } else {
    mPhysics->SetCollisionFilter(mgr, mCollisionFilter);
  }
  if (Properties< SLdrProjectile >().mProjectileCollisionDataNew.x11d_) {
    if (CPhysicsObject* const object = mPhysics->PhysicsObject(mgr)) {
      object->State().SetMoverCollider(mMoverCollider);
    }
  }
  if (mBouncer.get() != nullptr) {
    mBouncer->ResetForGeneration();
  } else if (mNoDamageBouncer.get() != nullptr) {
    mNoDamageBouncer->ResetForGeneration();
  }
  EntityLoaded_SharedWithGenerationReset(mgr);
  AreaEntitiesLoaded_SharedWithGenerationReset(mgr);
  return NGeneration::EResetResult(0);
}

void CProjectileGOC::ModifyLifetimeByAmount(float amount) {
  SetLifetime(mLifetime + amount);
}

void CProjectileGOC::UpdateEntityRotation(CStateManager& mgr) {
  const SLdrProjectileLifetimeData& data = Properties< SLdrProjectile >().mProjectileLifetimeData;
  if (!mAutoRotation) {
    return;
  }
  if (int(data.mProjectileOrientation) == 0 &&
      close_enough(mRotationSpeed, CVector3f::skZeroVector, 0.0001f)) {
    return;
  }
  CPhysicsObject* const object = mPhysics->PhysicsObject(mgr);
  if (object == nullptr) {
    return;
  }
  CQuaternion base = mRotation;
  if (int(data.mProjectileOrientation) == 1) {
    CVector3f direction =
        (object->GetState().GetTranslation() - object->GetState().GetPreviousTranslation()).AsNormalizedOrZero();
    if (direction.GetZ() != 0.f || direction.GetX() != 0.f || direction.GetY() != 0.f) {
      if (direction.GetZ() * direction.GetZ() + direction.GetX() * direction.GetX() + 0.f <= 0.00011f) {
        direction = CVector3f(direction.GetX() >= 0.f ? 0.010488f : -0.010488f, direction.GetY(),
                              direction.GetZ()); // almost straight up or down
      }
      CUnitVector3f forward(0.f, 0.f, 1.f);
      switch (int(data.mProjectileOrientationDirection)) {
      case 0:
        forward = CUnitVector3f(1.f, 0.f, 0.f);
        break;
      case 1:
        forward = CUnitVector3f(0.f, 1.f, 0.f);
        break;
      }
      base = CQuaternion::LookAt(forward, CUnitVector3f(direction), CRelAngle::FromRadians(6.2831855f));
    }
  }
  const float time = mRotationTime;
  const CQuaternion turn = CQuaternion::Multiply(
      CQuaternion::Multiply(CQuaternion::RollRotation(CRelAngle::FromDegrees(mRotationSpeed.GetZ() * time)),
                            CQuaternion::YawRotation(CRelAngle::FromDegrees(time * mRotationSpeed.GetY()))),
      CQuaternion::PitchRotation(CRelAngle::FromDegrees(time * mRotationSpeed.GetX())));
  const CQuaternion rotation = data.xcf_ ? CQuaternion::Multiply(base, turn) : CQuaternion::Multiply(turn, base);
  if (data.x50_ == CVector3f::skZeroVector) {
    object->TeleportObject(object->GetState().GetTranslation(), rotation, CPhysicsObject::ERetainPrevious(1));
  } else {
    // Turns around another point than its middle.
    CTransform4f xf = rotation.BuildTransform4f() * CTransform4f::Translate(-data.x50_);
    xf.SetTranslation(xf.GetTranslation() + object->GetState().GetTranslation() + data.x50_);
    object->TeleportObject(xf, CPhysicsObject::ERetainPrevious(1));
  }
  EntityGOC()->SetTransform(object->GetTransform());
}

void CProjectileGOC::CheckForCollidedWithMaterialType(CStateManager& mgr, const CDynamicActorCollisionGOC& collision,
                                                      const CCollisionInfoList& list) {
  for (const CCollisionImpact& impact : list.GetImpacts()) {
    const CCollisionContact& contact = OtherContact(impact, collision);
    if (int(contact.GetMaterial().GetMaterialType()) ==
        int(Properties< SLdrProjectile >().mProjectileCollisionDataNew.mMaterialTypeEnum)) {
      QueueScriptMsgs(
          skSE_CollidedWithMaterial, mgr,
          NScriptMsg::SOriginator(GetUniqueId(), NProjectile::GetOriginatorTransformForContact(
                                                     contact.GetCollisionPoint(list), contact.GetNormal())));
      return;
    }
  }
}

void CProjectileGOC::CheckForCollidedWithFilterPass(CStateManager& mgr, const CDynamicActorCollisionGOC& collision,
                                                    const CCollisionInfoList& list) {
  for (const CCollisionImpact& impact : list.GetImpacts()) {
    const CCollisionContact& contact = OtherContact(impact, collision);
    const CPhysicsObject* const object = mgr.PhysicsWorld()->GetPhysicsObjectById(contact.GetPhysicsObjectId());
    if (object != nullptr &&
        mCollidedWithFilter->Passes(*object->GetState().GetCollisionObject(), contact.GetMaterial())) {
      QueueScriptMsgs(
          skSE_CollidedWithFilter, mgr,
          NScriptMsg::SOriginator(GetUniqueId(), NProjectile::GetOriginatorTransformForContact(
                                                     contact.GetCollisionPoint(list), contact.GetNormal())));
      return;
    }
  }
}

const SLdrProjectileCollisionResponseData*
CProjectileGOC::GetCollisionResponseData(NProjectile::EProjectileCollisionEntityTypeFilter filter) const {
  const SLdrProjectileCollisionDataNew& data = Properties< SLdrProjectile >().mProjectileCollisionDataNew;
  const SLdrProjectileCollisionResponseData* forAll = nullptr;
  for (int i = 0; i < data.xd0_.size(); ++i) {
    const SLdrProjectileCollisionResponseData& response = data.xd0_[i];
    if (int(response.mProjectileCollisionEntityTypeFilter) == int(filter)) {
      return &response;
    }
    if (forAll == nullptr && int(response.mProjectileCollisionEntityTypeFilter) == 0) {
      forAll = &response;
    }
  }
  return forAll;
}

bool CProjectileGOC::ShouldWaitForEndOfFlightEffect() {
  for (int i = 0; i < mFlightEffects.size(); ++i) {
    if (mFlightEffects[i].get() != nullptr && Properties< SLdrProjectile >().mProjectileLifetimeData.x0_[i].x10_) {
      return true;
    }
  }
  return false;
}

void CProjectileGOC::SetWaitForEndOfFlightEffect(CStateManager& mgr) {
  for (const rstl::single_ptr< CParticleGen >& effect : mFlightEffects) {
    if (effect.get() != nullptr) {
      effect->SetParticleEmission(false, CParticleGen::ERecursive(1));
    }
  }
  if (mFlightSoundHandle.IsValid() && mFlightSoundHandle.IsPlaying()) {
    mFlightSoundHandle.Stop();
  }
  mWaitingForEndOfFlightEffect = true;
}

void CProjectileGOC::StopPhysics(CStateManager& mgr) {
  if (CPhysicsObject* const object = mPhysics->PhysicsObject(mgr)) {
    object->Stop();
    object->State().SetConstantForce(CVector3f::skZeroVector);
  }
}

void CProjectileGOC::DamageResultCallback_Collision(CStateManager& mgr, const CDamageResult& result) {
  mDamageResult = result;
}

const CDamageInfo* CProjectileGOC::GetDamageInfo() const {
  return mDamage != nullptr ? &mDamage->GetDamageInfo() : nullptr;
}

CDynamicActorCollisionGOC* CProjectileGOC::PhysicsGOC() {
  return mPhysics;
}

void CProjectileGOC::SetRemainingLifetime(float time) {
  if (time >= 0.f) {
    SetLifetime(mCurrentTime + time);
  }
}

float CProjectileGOC::GetRemainingLifetime() const {
  return CMath::FastMax(0.f, mLifetime - mCurrentTime);
}

void CProjectileGOC::ModifyMaxTravelDistanceByAmount(float amount) {
  SetMaxTravelDistance(mMaxTravelDistance + amount);
}

void CProjectileGOC::SetMaxTravelDistance(float distance) {
  if (mLimitsTravelDistanceChange) {
    const float limit = mMaxTravelDistance + mMaxTravelDistanceExtension - GetRemainingTravelDistance();
    mMaxTravelDistance = CMath::FastMin(CMath::FastMax(0.f, distance), limit);
  } else {
    mMaxTravelDistance = CMath::FastMax(0.f, distance);
  }
}

float CProjectileGOC::GetRemainingTravelDistance() const {
  return CMath::FastMax(0.f, mMaxTravelDistance - mTravelDistance);
}

void CProjectileGOC::SetRemainingTravelDistance(float distance) {
  if (distance >= 0.f) {
    SetMaxTravelDistance(mTravelDistance + distance);
  }
}

void CProjectileGOC::DecrementLifetimeProtectionCount() {
  mLifetimeProtectionCount = mLifetimeProtectionCount < 1 ? 0 : mLifetimeProtectionCount - 1;
}

rstl::rc_ptr< IProjectileMotion >& CProjectileGOC::Mover() {
  return mMover;
}

const rstl::rc_ptr< IProjectileMotion >& CProjectileGOC::GetMover() const {
  return mMover;
}

const IProjectileGOC::SDamagedEntities& CProjectileGOC::GetDamagedEntities() const {
  return mDamagedEntities;
}

TUniqueId CProjectileGOC::GetOriginatorEntityId() const {
  return mOriginatorId;
}

const CVector3f& CProjectileGOC::GetOriginatorPositionWR() const {
  return mOriginatorPosition;
}

const CTransform4f& CProjectileGOC::GetOriginatorRotation() const {
  return mOriginatorRotation;
}

float CProjectileGOC::GetCurrentTime() const {
  return mCurrentTime;
}

bool CProjectileGOC::CanBeEvaded() const {
  return Properties< SLdrProjectile >().x2b7_;
}

bool CProjectileGOC::IsWaitingForEndOfFlightEffect() const {
  return mWaitingForEndOfFlightEffect;
}

void CProjectileGOC::EnableAutoRotation(bool enable) {
  mAutoRotation = enable;
}

void CProjectileGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x6b25cff3:
    OnAction_Explode(mgr, msg);
    break;
  case 0x6bb11fdd:
    OnAction_RequestSecondaryMotion(mgr, msg);
    break;
  case 0x57b32397:
    OnAction_TeleportToOriginator(mgr, msg);
    break;
  case 0xac08636e:
    OnAction_ClearMover(mgr, msg);
    break;
  case 0x86b1a3ce:
    OnAction_QuietDeath(mgr, msg);
    break;
  case 0x92342d1f:
    OnAction_SwitchToMotionType(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0x0522dead:
    OnAction_ModifyLifetimeByAmount(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  }
}

COMPONENT_CONSTRUCT(CProjectileGOC)
COMPONENT_SIZE(CProjectileGOC)
