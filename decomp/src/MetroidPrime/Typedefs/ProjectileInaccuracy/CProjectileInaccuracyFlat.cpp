#include "MetroidPrime/Typedefs/ProjectileInaccuracy/CProjectileInaccuracyFlat.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureProjectileLauncherGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CLineOfSightGOC.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NProjectileInaccuracy.hpp"
#include "Simd.hpp"

// 0 for one that is too short. The name is a guess.
static inline void FastNormalizeOrZero(CVector3f& v) {
  const float squared = v.MagSquared();
  float inverse = 0.f;
  if (squared > 1.1920929e-07f) {
    const float32x2_t value = vset_lane_f32(squared, vdup_n_f32(1.f), 0);
    const float32x2_t estimate = vrsqrte_f32(value);
    inverse = vget_lane_f32(vmul_f32(estimate, vrsqrts_f32(value, vmul_f32(estimate, estimate))), 0);
  }
  v = v * inverse;
}

CProjectileInaccuracyFlat::CProjectileInaccuracyFlat(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IProjectileInaccuracy(properties)
, mLauncherId(kInvalidUniqueId)
, mShots(0)
, mAimBias(kNoBias)
, mStillTargetFactor(1.f) {}

CProjectileInaccuracyFlat::~CProjectileInaccuracyFlat() {}

TYPEDEF_CLASS_SOURCE(ProjectileInaccuracyFlat, 0xd3099e89)
TYPEDEF_CLASS_BUILDS(ProjectileInaccuracyFlat, ProjectileInaccuracy)

void CProjectileInaccuracyFlat::Initialize(const CStateManager& mgr, TUniqueId launcher) { mLauncherId = launcher; }

bool CProjectileInaccuracyFlat::AdjustProjectile(CStateManager& mgr, const CVector3f& up, const CVector3f& origin,
                                                 float gravity, CVector3f& velocity, CVector3f& target) {
  const bool moved =
      MissFirstShot(mgr, origin, gravity, velocity, target) || Miss(mgr, origin, gravity, velocity, target);
  ++mShots;
  return moved;
}

void CProjectileInaccuracyFlat::Reset(CStateManager& mgr) {
  mShots = 0;
  mAimBias = kNoBias;
  mLastTargetPosition.clear();
}

void CProjectileInaccuracyFlat::ResetAccuracyBoost() { mStillTargetFactor = 1.f; }

void CProjectileInaccuracyFlat::SetAimBias(uint bias) { mAimBias = bias; }

const CCreatureProjectileLauncherGOC* CProjectileInaccuracyFlat::GetOwnerGOC(const CStateManager& mgr) const {
  return CCreatureProjectileLauncherGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mLauncherId));
}

const CEntityGOC* CProjectileInaccuracyFlat::GetEntityGOC(const CStateManager& mgr) const {
  return GetOwnerGOC(mgr)->EntityGOC();
}

const CCreatureTargetingGOC* CProjectileInaccuracyFlat::GetCreatureTargetingGOC(const CStateManager& mgr) const {
  return GetOwnerGOC(mgr)->GetCreatureTargetingGOC(mgr);
}

const CLineOfSightGOC* CProjectileInaccuracyFlat::GetLineOfSightGOC(const CStateManager& mgr) const {
  return GetOwnerGOC(mgr)->GetLineOfSightGOC(mgr);
}

bool CProjectileInaccuracyFlat::IsEntityOnScreenAndVisible(CStateManager& mgr) const {
  const rstl::optional_object< CAABox > bounds = NEntityUtils::GetTouchBounds(*GetEntityGOC(mgr), mgr);
  return bounds.valid() && NEntityUtils::IsBoxOnScreenAndVisible(mgr, *bounds);
}

inline bool CProjectileInaccuracyFlat::MissFirstShot(CStateManager& mgr, const CVector3f& origin, float gravity,
                                                     CVector3f& velocity, CVector3f& target) const {
  if (mShots != 0 || !GetData().mFirstShotMisses) {
    return false;
  }
  const CVector3f offset = target - origin;
  CVector3f level(offset.GetX(), 0.f, offset.GetZ());
  if (!level.IsNormalizable() || !(level.MagSquared() > GetData().mFirstShotMinRange * GetData().mFirstShotMinRange)) {
    return false;
  }
  CVector3f miss = CVector3f::skZeroVector;
  if (IsEntityOnScreenAndVisible(mgr)) {
    // The player sees who shoots: short of the target and low.
    FastNormalizeOrZero(level);
    miss = -level * GetData().mFirstShotMissDistance;
    miss.SetY(-1.5f - level.GetY() * GetData().mFirstShotMissDistance);
  } else if (const CEntityGOC* entity = GetCreatureTargetingGOC(mgr)->GetTargetEntityGOC(mgr)) {
    // Past the front of the target, so that it is seen.
    const CTransform4f& xf = entity->Placement().mTransform;
    const CVector3f front = xf.GetColumn(2) * GetData().mFirstShotMissDistance;
    const float facing = CVector3f::Dot(xf.GetColumn(2), GetEntityGOC(mgr)->Placement().mTransform.GetColumn(2));
    miss = front + xf.GetColumn(1) * facing;
  }
  target = target + miss;
  NProjectileInaccuracy::update_velocity_from_vector_to_intersect_change(offset, target - origin, gravity, velocity);
  return true;
}

inline bool CProjectileInaccuracyFlat::Miss(CStateManager& mgr, const CVector3f& origin, float gravity,
                                            CVector3f& velocity, CVector3f& target) {
  const CVector3f offset = target - origin;
  const float distance = offset.Magnitude();
  CRandom16& random = GetEntityGOC(mgr)->GetArea()->Random();
  if (const CEntityGOC* entity = GetCreatureTargetingGOC(mgr)->GetTargetEntityGOC(mgr)) {
    const CVector3f position = entity->Placement().mTranslation;
    if (mLastTargetPosition.valid() && (*mLastTargetPosition - position).MagSquared() < 0.5f) {
      mStillTargetFactor *= GetData().mStillTargetMultiplier;
    } else {
      mStillTargetFactor = 1.f;
    }
    mLastTargetPosition = position;
    if (const CLineOfSightGOC* lineOfSight = GetLineOfSightGOC(mgr)) {
      lineOfSight->GetTimeWithLineOfSight(entity->GetUniqueId()); // the game doesn't use it
    }
  }
  float error = GetData().mSpline.EvaluateAt(distance, nullptr);
  const uint bias = mAimBias;
  if (bias == kNoBias) {
    error = error * random.Float() * mStillTargetFactor;
  }
  if (__builtin_fabsf(error) < 0.00001f) {
    return false;
  }
  CVector3f level(offset.GetX(), 0.f, offset.GetZ());
  if (!level.IsNormalizable()) {
    return false;
  }
  FastNormalizeOrZero(level);
  float angle = 0.f;
  if (bias == kNoBias) {
    angle = random.RangeF(-1.5707964f, 1.5707964f);
  } else if (mAimBias == 0x524e84df) {
    angle = random.RangeF(0.7853982f, 2.3561945f);
  } else if (mAimBias == 0x33e595d5) {
    angle = random.RangeF(-2.3561945f, -0.7853982f);
  }
  target = target + CTransform4f::RotateY(CRelAngle::FromRadians(angle)) * level * error;
  NProjectileInaccuracy::update_velocity_from_vector_to_intersect_change(offset, target - origin, gravity, velocity);
  mAimBias = kNoBias;
  return true;
}
