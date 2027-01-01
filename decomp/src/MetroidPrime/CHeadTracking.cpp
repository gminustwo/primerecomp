#include "MetroidPrime/CHeadTracking.hpp"

#include "Kyoto/Animation/CAnimSecondaryPlaybackParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CPoiObjectGOC.hpp"
#include "MetroidPrime/NFaction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHeadTrackingSetup.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPoiObject.hpp"
#include "rstl/growable_reserved_vector.hpp"

static const CGuid skPoiObjectLookup(0x424ea566, 0xe6f4, 0x4c65, 0x8e, 0x6b, 0xe6, 0xcd, 0xe8, 0xa1, 0xe7, 0x53);

static const float skMaxStillTime = 3.4028235e38f;

static inline CChar& CharOf(const CAnimationControllerProxy& animation) {
  return animation.GetController().GetChar();
}

static inline float LookTimeOf(const CPoiObjectGOC& poi) {
  const SLdrPoiObject& properties = poi.GetPoiProperties();
  return properties.mHasOwnTimes ? properties.mLookTime : 3.f;
}

static inline float IgnoreTimeOf(const CPoiObjectGOC& poi) {
  const SLdrPoiObject& properties = poi.GetPoiProperties();
  return properties.mHasOwnTimes ? properties.mIgnoreTime : 10.f;
}

static inline float ClampToOne(float value) { return CMath::Clamp(-1.f, value, 1.f); }

inline void CHeadTracking::ForgetTargetMotion() {
  mIsOutOfLimits = false;
  mLastTargetPosition.clear();
  mStillTime = skMaxStillTime;
}

CHeadTracking::CHeadTracking()
: mAnimation(nullptr)
, mSetup(nullptr)
, mCurrentPoi(kInvalidUniqueId, 0.f)
, mPoiSearchTime(0.f)
, mTargetId(kInvalidUniqueId)
, mStillTime(skMaxStillTime)
, mLookAwayTime(0.f)
, mEntity(nullptr)
, mAnim(-1)
, mNode(-1)
, mGridParameters(CVector2f::skZeroVector)
, mIsAtTarget(false)
, mIsNotPoi(true)
, mIsPlaying(false)
, mIsAllowed(false)
, mIsOutOfLimits(false)
, xf5_(true)
, xf6_(true) {}

CHeadTracking::~CHeadTracking() {}

uint CHeadTracking::Init(const CEntityGOC& entity, CAnimationControllerProxy& animation,
                         const CPASAnimParmData& parms, const SLdrHeadTrackingSetup& setup) {
  mEntity = &entity;
  mAnimation = &animation;
  mSetup = &setup;
  mIsAllowed = setup.mEnabled;
  const CChar& character = CharOf(animation);
  mAnim = character.FindFirstPASAnimation(parms, 100.f).second;
  mNode = character.GetNodeId(mSetup->mHeadLocator, NAnim::EAttrSpace(3));
  return mNode;
}

void CHeadTracking::Reset() {
  if (mAnim != -1) {
    CChar& character = CharOf(*mAnimation);
    if (character.IsSecondaryAnimationActive(mAnim)) {
      character.DelSecondaryAnimation(mAnim, true, true);
    }
  }
  mIsPlaying = false;
  mIsAllowed = mSetup->mEnabled;
  mIsAtTarget = false;
  mGridParameters = CVector2f::skZeroVector;
  mTargetId = kInvalidUniqueId;
  mStillTime = skMaxStillTime;
  mLookAwayTime = 0.f;
  mCurrentPoi = SPoiObject(kInvalidUniqueId, 0.f);
  mPoiSearchTime = 0.f;
  mIgnoredPois.clear();
  mLastTargetPosition.clear();
  mIsNotPoi = true;
  xf6_ = true;
  mIsOutOfLimits = false;
  xf5_ = true;
}

void CHeadTracking::Update(CStateManager& mgr, float dt, const CEntityGOC* target) {
  if (mAnim != -1) {
    UpdateEnableHeadTrackingState(mgr, dt, target);
    UpdateHeadTrackingGridValues(mgr, dt);
  }
}

void CHeadTracking::UpdateEnableHeadTrackingState(CStateManager& mgr, float dt, const CEntityGOC* target) {
  const bool allowed = mIsAllowed && xf5_ && xf6_;
  bool enable = false;
  mIsNotPoi = true;
  const TUniqueId last = mTargetId;
  mTargetId = kInvalidUniqueId;
  if (allowed) {
    const CEntityGOC* entity = mSetup->mTrackTarget ? target : nullptr;
    if (entity == nullptr && mSetup->mTrackPois) {
      entity = UpdatePoiHeadTracking(mgr, dt);
      mIsNotPoi = false;
    }
    mTargetId = entity != nullptr ? entity->GetUniqueId() : kInvalidUniqueId;
    if (mTargetId != kInvalidUniqueId) {
      enable = true;
      // Who is asked may add others.
      for (auto it = mAllowCallbacks.begin(); enable && it != mAllowCallbacks.end(); ++it) {
        const TAllowFunctor callback = *it;
        enable = callback(mgr, mTargetId);
      }
    }
  }
  if (last != mTargetId) {
    ForgetTargetMotion();
    mIsAtTarget = false;
  }
  EnableHeadTracking(enable);
}

void CHeadTracking::UpdateHeadTrackingGridValues(CStateManager& mgr, float dt) {
  CChar& character = CharOf(*mAnimation);
  CVector2f parameters = CVector2f::skZeroVector;
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mTargetId);
  const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
  if (entity != nullptr) {
    const CTransform4f xf = character.GetTransform(mNode);
    CVector3f position = entity->Placement().mTranslation;
    if (mIsNotPoi) {
      position.SetY(position.GetY() + mSetup->mHeightOffset);
    }

    if (mSetup->mLooksAway) {
      if (mLastTargetPosition.valid()) {
        const CVector3f moved = position - *mLastTargetPosition;
        const float still = mSetup->mStillSpeed * dt;
        mStillTime = CVector3f::Dot(moved, moved) <= still * still ? mStillTime + dt : 0.f;
      }
      mLastTargetPosition = position;
      if (mLookAwayTime <= 0.f && mStillTime > mSetup->mStillTime) {
        CRandom16& random = mAnimation->GetController().GetEntity().GetArea()->Random();
        const SLdrMinMaxDouble time = SLdrMinMaxDouble::MakeCopy(mSetup->mLookAwayTime);
        mLookAwayTime = random.RangeF(time.mMin, time.mMax);
      }
      mLookAwayTime -= dt;
    }

    if (mLookAwayTime > 0.f) {
      parameters = mGridParameters;
    } else {
      const CVector3f delta = xf.TransposeRotate(position - xf.GetTranslation());
      if (delta.IsNormalizable()) {
        const CVector3f& forward = CVector3f::skForwardVector;
        const float yawTurn = CVector2f::GetAngleDiff(CVector2f(delta.GetX(), delta.GetZ()),
                                                      CVector2f(forward.GetX(), forward.GetZ()));
        const bool isLeft = forward.GetZ() * delta.GetX() - forward.GetX() * delta.GetZ() >= 0.f;
        const float yaw = CRelAngle::FromRadians(isLeft ? yawTurn : -yawTurn).AsDegrees();
        parameters.SetX(ClampToOne(yaw / mSetup->mLimits.mSide));

        const float pitchTurn = CVector3f::GetAngleDiff(delta, CVector3f(delta.GetX(), 0.f, delta.GetZ()));
        const float pitch =
            CRelAngle::FromRadians(delta.GetY() >= 0.f ? pitchTurn : -pitchTurn).AsDegrees();
        parameters.SetY(ClampToOne(
            pitch / (delta.GetY() > 0.f ? mSetup->mLimits.mUp : mSetup->mLimits.mDown)));

        const float side = __builtin_fabsf(yaw);
        if (mIsOutOfLimits) {
          const SLdrHeadTrackingConstraints& limits = mSetup->mRegainLimits;
          if (side > limits.mSide || pitch > limits.mUp || pitch < -limits.mDown) {
            parameters = CVector2f::skZeroVector;
          } else {
            mIsOutOfLimits = false;
          }
        } else {
          const SLdrHeadTrackingConstraints& limits = mSetup->mLoseLimits;
          if (side > limits.mSide || pitch > limits.mUp || pitch < -limits.mDown) {
            parameters = CVector2f::skZeroVector;
            mIsOutOfLimits = true;
          }
        }
      }
    }
  }

  const float blend = mSetup->mBlendSpeed * dt;
  mGridParameters = CVector2f(mGridParameters.GetX() * (1.f - blend) + blend * parameters.GetX(),
                              mGridParameters.GetY() * (1.f - blend) + blend * parameters.GetY());
  mIsAtTarget = close_enough(mGridParameters, parameters, 0.1f);
  character.SetSecondaryGridParameters(mAnim, mGridParameters);
}

// Doubles what there is room for when it is full.
template < typename T >
static inline void make_room_for_one(rstl::vector< T >& items) {
  const ulong needed = ulong(long(items.size()) + 1);
  if (needed > ulong(long(items.capacity()))) {
    ulong capacity = ulong(long(items.capacity() == 0 ? 1 : items.capacity() * 2));
    while (capacity < needed) {
      capacity *= 2;
    }
    items.reserve(capacity);
  }
}

void CHeadTracking::ConnectAllowHeadTracking(const TAllowFunctor& callback) {
  make_room_for_one(mAllowCallbacks);
  mAllowCallbacks.push_back(callback);
}

bool CHeadTracking::AllowTurnToFaceTarget() const {
  if (mIsPlaying && mSetup->mLooksAway) {
    return mLookAwayTime <= 0.f && mIsAtTarget;
  }
  return true;
}

void CHeadTracking::EnableHeadTracking() { mIsAllowed = true; }

void CHeadTracking::DisableHeadTracking() { mIsAllowed = false; }

void CHeadTracking::DisableHeadTrackingImmediately() {
  mIsAllowed = false;
  CChar& character = CharOf(*mAnimation);
  if (character.IsSecondaryAnimationActive(mAnim)) {
    character.DelSecondaryAnimation(mAnim, true, true);
  }
}

void CHeadTracking::ResetHeadTracking() { mIsAllowed = mSetup->mEnabled; }

const CEntityGOC* CHeadTracking::UpdatePoiHeadTracking(CStateManager& mgr, float dt) {
  for (SPoiObject* it = mIgnoredPois.begin(); it != mIgnoredPois.end();) {
    it->mTime = CMath::FastMax(0.f, it->mTime - dt);
    if (it->mTime > 0.f) {
      ++it;
    } else {
      it = mIgnoredPois.erase(it, it + 1);
    }
  }

  if (mPoiSearchTime > 0.f) {
    mPoiSearchTime -= dt;
    if (mPoiSearchTime <= 0.f) {
      mPoiSearchTime = 0.f;
      if (!FindNewPOI(mgr)) {
        mPoiSearchTime = mSetup->mPoiSearchInterval;
      }
    }
  } else if (const CPoiObjectGOC* poi = GetPoiGOC(mgr, mCurrentPoi.mId)) {
    bool isDone = true;
    if (poi->IsReallyActive()) {
      mCurrentPoi.mTime = CMath::FastMax(0.f, mCurrentPoi.mTime - dt);
      isDone = mCurrentPoi.mTime <= 0.f || !IsPointAcceptable(mgr, mCurrentPoi);
    }
    if (isDone) {
      IgnoreCurrentPOI(poi);
    }
  } else {
    mPoiSearchTime = mSetup->mPoiSearchInterval;
  }

  const CPoiObjectGOC* const poi = GetPoiGOC(mgr, mCurrentPoi.mId);
  return poi != nullptr ? poi->EntityGOC() : nullptr;
}

void CHeadTracking::EnableHeadTracking(bool enable) {
  if (mIsPlaying == enable) {
    return;
  }
  if (mAnim == -1) {
    mIsPlaying = false;
    return;
  }
  CChar& character = CharOf(*mAnimation);
  if (enable) {
    if (character.IsSecondaryAnimationActive(mAnim)) {
      character.DelSecondaryAnimation(mAnim, true, true);
    }
    mIsPlaying = character.PlaySecondaryAnimation(CAnimSecondaryPlaybackParms(mAnim, true, false));
  } else {
    character.DelSecondaryAnimation(mAnim, false, true);
    mIsPlaying = false;
    ForgetTargetMotion();
  }
}

const CPoiObjectGOC* CHeadTracking::GetPoiGOC(const CStateManager& mgr, TUniqueId id) const {
  return CPoiObjectGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
}

void CHeadTracking::IgnoreCurrentPOI(const CPoiObjectGOC* poi) {
  mIgnoredPois.push_back(SPoiObject(mCurrentPoi.mId, IgnoreTimeOf(*poi)));
  mCurrentPoi = SPoiObject(kInvalidUniqueId, 0.f);
  mPoiSearchTime = mSetup->mPoiSearchInterval;
}

bool CHeadTracking::FindNewPOI(CStateManager& mgr) {
  const CPoiObjectGOC* const poi = GetBestPoiToLookAt(mgr);
  if (poi == nullptr) {
    return false;
  }
  mCurrentPoi = SPoiObject(poi->GetUniqueId(), LookTimeOf(*poi));
  return true;
}

inline bool CHeadTracking::IsIgnored(TUniqueId id) const {
  const SPoiObject* it = mIgnoredPois.begin();
  while (it != mIgnoredPois.end() && it->mId != id) {
    ++it;
  }
  return it != mIgnoredPois.end();
}

inline bool CHeadTracking::IsWithinLimits(const CVector3f& forward, const CVector3f& delta) const {
  const SLdrHeadTrackingConstraints& limits = mSetup->mLimits;
  if (!CVector2f::IsAngleBetweenLessThan(CVector2f(forward.GetX(), forward.GetZ()),
                                         CVector2f(delta.GetX(), delta.GetZ()),
                                         CRelAngle::FromRadians(CMath::Deg2Rad(limits.mSide)))) {
    return false;
  }
  if (delta.GetY() > 0.f) {
    return CVector2f::IsAngleBetweenLessThan(CVector2f(forward.GetY(), forward.GetZ()),
                                             CVector2f(delta.GetY(), delta.GetZ()),
                                             CRelAngle::FromRadians(CMath::Deg2Rad(limits.mUp)));
  }
  if (delta.GetY() < 0.f) {
    // Yes, the other way around.
    return !CVector2f::IsAngleBetweenLessThan(CVector2f(forward.GetY(), forward.GetZ()),
                                              CVector2f(delta.GetY(), delta.GetZ()),
                                              CRelAngle::FromRadians(CMath::Deg2Rad(limits.mDown)));
  }
  return true;
}

const CPoiObjectGOC* CHeadTracking::GetBestPoiToLookAt(const CStateManager& mgr) {
  const CVector3f position = CharOf(*mAnimation).GetTransform(mNode).GetTranslation();
  const CVector3f forward = mEntity->Placement().mTransform.GetColumn(2);
  const float min = mSetup->mPoiDistance.mMin;
  const float max = mSetup->mPoiDistance.mMax;

  rstl::growable_reserved_vector< TUniqueId, 128 > found;
  mgr.GameData()->GetComponentSpatialLookupManager()->GetComponentsInAABox(
      mgr, skPoiObjectLookup,
      CAABox(CVector3f(position.GetX() - max, position.GetY() - max, position.GetZ() - max),
             CVector3f(position.GetX() + max, position.GetY() + max, position.GetZ() + max)),
      found);

  const CPoiObjectGOC* best = nullptr;
  int bestPriority = 0;
  float bestScore = -1.f;
  for (const TUniqueId& id : found) {
    const CPoiObjectGOC* const poi = GetPoiGOC(mgr, id);
    if (poi == nullptr || IsIgnored(poi->GetUniqueId())) {
      continue;
    }
    const int priority = poi->GetPoiProperties().mPriority;
    if (priority < bestPriority) {
      continue;
    }
    const CVector3f delta = poi->EntityGOC()->Placement().mTranslation - position;
    const float distance = delta.Magnitude();
    const CDataEnumBitField factions = poi->GetPoiProperties().mFactionFlags.mFactions;
    if (!factions.AnyMatchingSetBits(NFaction::GetFactions(mgr.GetObjectManager(), *mEntity)) ||
        !IsWithinLimits(forward, delta) || !(distance <= poi->GetPoiProperties().mMaxDistance)) {
      continue;
    }
    const float nearness =
        CMath::FastMax(0.f, 1.f - ReciprocalEstimateF(max - min) * (distance - min));
    const float speed = CMath::FastMax(0.f, (poi->GetVelocity().Magnitude() + -0.1f) * (1.f / 9.9f));
    const float score = (nearness + -1.f >= 0.f ? 0.3f : nearness * 0.3f) +
                        (speed + -1.f >= 0.f ? 0.7f : speed * 0.7f);
    if (score > bestScore) {
      best = poi;
      bestPriority = priority;
      bestScore = score;
    }
  }
  return best;
}

bool CHeadTracking::IsPointAcceptable(const CStateManager& mgr, const SPoiObject& poi) const {
  const CPoiObjectGOC* const object = GetPoiGOC(mgr, poi.mId);
  if (object == nullptr) {
    return false;
  }
  const CTransform4f xf = CharOf(*mAnimation).GetTransform(mNode);
  return IsWithinLimits(mEntity->Placement().mTransform.GetColumn(2),
                        object->EntityGOC()->Placement().mTranslation - xf.GetTranslation());
}

rstl::optional_object< CTransform4f > CHeadTracking::GetHeadTransform() const {
  if (mAnimation != nullptr && mAnimation->HasController()) {
    return CharOf(*mAnimation).GetTransform(mNode);
  }
  return rstl::optional_object< CTransform4f >();
}
