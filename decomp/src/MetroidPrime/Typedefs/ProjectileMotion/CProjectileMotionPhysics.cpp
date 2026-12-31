#include "MetroidPrime/Typedefs/ProjectileMotion/CProjectileMotionPhysics.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/NGOCUtils.hpp"

// Up, tilted by up to half the angles, which are in degrees.
static inline CVector3f RandomUp(CRandom16& random, float horizontal, float vertical) {
  const float a = horizontal * (random.Float() - 0.5f) * 0.017453292f;
  const float b = vertical * (random.Float() - 0.5f) * 0.017453292f;
  const float cosA = CMath::FastCosR(a);
  const float sinA = CMath::FastSinR(a);
  const float cosB = CMath::FastCosR(b);
  const float sinB = CMath::FastSinR(b);
  return CVector3f(-sinB, cosA * cosB, sinA * cosB);
}

CProjectileMotionPhysics::CProjectileMotionPhysics(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IProjectileMotion(properties)
, mStart(CVector3f::skZeroVector)
, mVelocity(CVector3f::skZeroVector)
, mDirection(CVector3f::skForwardVector)
, mTime(0.f)
, mDepthLeft(0.f)
, mDepthOffset(0.f) {}

CProjectileMotionPhysics::~CProjectileMotionPhysics() {}

TYPEDEF_CLASS_SOURCE(ProjectileMotionPhysics, 0x20073581)
TYPEDEF_CLASS_BUILDS(ProjectileMotionPhysics, ProjectileMotion)

const SLdrProjectileMotionCommonData& CProjectileMotionPhysics::GetCommonMotionData() const {
  return GetData().mProjectileMotionCommonData;
}

void CProjectileMotionPhysics::Init(IProjectileGOC& projectile, CStateManager& mgr) {
  const CEntityGOC& entity = *projectile.EntityGOC();
  const CTransform4f& own = entity.Placement().mTransform;
  CTransform4f xf = CTransform4f::skIdentity;
  xf.SetTranslation(own.GetTranslation());
  CVector3f direction = CVector3f::skForwardVector;
  switch (GetData().mProjectileLaunchDirectionSpace) { // names of the values aren't known
  case 0:
    xf.SetRotation(own.GetRotation());
    break;
  case 1:
    xf.SetRotation(own.GetRotation());
    xf.MakeUpright();
    break;
  case 2:
    xf.SetRotation(projectile.GetOriginatorRotation());
    break;
  case 3:
    xf.SetRotation(projectile.GetOriginatorRotation());
    xf.MakeUpright();
    break;
  case 4: {
    const CMatrix3f m = projectile.GetOriginatorRotation().BuildMatrix3f();
    const CMatrix3f transposed(m.Get(0, 0), m.Get(1, 0), m.Get(2, 0), m.Get(0, 1), m.Get(1, 1), m.Get(2, 1),
                               m.Get(0, 2), m.Get(1, 2), m.Get(2, 2));
    xf.SetRotation(CTransform4f(transposed, CVector3f::skZeroVector));
    break;
  }
  }
  CRandom16& random = entity.GetArea()->Random();
  switch (GetData().mProjectileLaunchDirection) {
  case 0:
    direction = xf.GetColumn(0);
    break;
  case 1:
    direction = xf.GetColumn(1);
    break;
  case 2:
    direction = xf.GetColumn(2);
    break;
  case 3:
    direction = -xf.GetColumn(0);
    break;
  case 4:
    direction = -xf.GetColumn(1);
    break;
  case 5:
    direction = -xf.GetColumn(2);
    break;
  case 6:
    direction = GetData().mLaunchVector.AsNormalizedOrZero();
    break;
  case 7:
    direction = xf.Rotate(GetData().mLocalLaunchVector.AsNormalizedOrZero());
    break;
  case 8:
    direction = (FindTarget(projectile, mgr) - entity.Placement().mTranslation).AsNormalizedOrZero();
    break;
  case 9: {
    const CQuaternion turn = CQuaternion::ShortestRotationArc(CVector3f::skUpVector, GetData().mLocalLaunchVector);
    float horizontal = GetData().mHorizontalSpread;
    float vertical = GetData().mVerticalSpread;
    if (GetData().mUseSpreadSplines) {
      const float distance = (FindTarget(projectile, mgr) - own.GetTranslation()).Magnitude();
      horizontal = GetData().mHorizontalSpreadSpline.EvaluateAt(distance, nullptr);
      vertical = GetData().mVerticalSpreadSpline.EvaluateAt(distance, nullptr);
    }
    direction = xf.Rotate(turn.Transform(RandomUp(random, horizontal, vertical)));
    break;
  }
  case 10:
  case 11: { // towards the target or away from it
    CVector3f to = (FindTarget(projectile, mgr) - entity.Placement().mTranslation).AsNormalizedOrZero();
    if (GetData().mProjectileLaunchDirection == 11) {
      to = -to;
    }
    if (!close_enough(to, CVector3f::skZeroVector, 0.0001f)) {
      const CQuaternion turn = CQuaternion::ShortestRotationArc(CVector3f::skUpVector, to);
      direction = turn.Transform(RandomUp(random, GetData().mHorizontalSpread, GetData().mVerticalSpread));
    }
    break;
  }
  case 12:
    if (const CEntityGOC* originator = NGOCUtils::GetRepresentativeEntity(projectile.GetOriginatorEntityId(), mgr)) {
      direction = originator->Placement().mTransform.GetColumn(2);
    }
    break;
  }
  if (GetData().mMirrorByCamera) {
    const CVector3f front = projectile.GetOriginatorRotation().GetColumn(2);
    if (CVector3f::Dot(front, -mgr.DisplayManager()->GetCurrentCameraTransform(mgr).GetColumn(0)) < 0.f) {
      direction.SetX(-direction.GetX());
    }
  }
  if (!GetData().mUseSpeedSpline) {
    mVelocity = direction * random.RangeF(GetData().mMinSpeed, GetData().mMaxSpeed);
  }
  mStart = xf.GetTranslation();
  mVelocity = mVelocity + projectile.GetOriginatorVelocity(
                              NProjectile::EOriginatorVelocityOptions(GetData().mOriginatorVelocityOptions), direction);
  mVelocity =
      mVelocity + projectile.GetLinkedObjectVelocity(
                      NProjectile::EOriginatorVelocityOptions(GetData().mLinkedObjectVelocityOptions), direction);
  mDirection = direction;
  if (GetData().mBlendToOriginatorDepth) {
    mDepthLeft = 1.f;
    mDepthOffset = entity.Placement().mTranslation.GetZ() - projectile.GetOriginatorPositionWR().GetZ();
  }
}

void CProjectileMotionPhysics::Think(IProjectileGOC& projectile, float dt, CStateManager& mgr) {
  if (__builtin_fabsf(mTime) < 0.00001f &&
      !close_enough(mStart, projectile.EntityGOC()->Placement().mTransform.GetTranslation(), 0.0001f)) {
    Init(projectile, mgr); // it was moved before it flew
  }
  mTime += dt;
  if (GetData().mUseSpeedSpline) {
    CPhysicsObject* object = projectile.PhysicsGOC()->PhysicsObject(mgr);
    if (!object) {
      return;
    }
    const float speed = GetData().mSpeedSpline.EvaluateAt(mTime, nullptr);
    object->State().SetVelocity(mVelocity + mDirection * speed +
                                CVector3f::skDownVector * 0.5f * GetData().mGravity * (mTime * mTime));
    return;
  }
  const float x = mStart.GetX() + mTime * mVelocity.GetX();
  const float y = mStart.GetY() + mTime * mVelocity.GetY() + mTime * (mTime * (GetData().mGravity * -0.5f));
  float z;
  if (GetData().mBlendToOriginatorDepth) {
    z = projectile.EntityGOC()->Placement().mTranslation.GetZ();
    if (mDepthLeft > 0.f) {
      const float step = CMath::FastMin(dt / GetData().mDepthBlendTime, mDepthLeft);
      mDepthLeft -= step;
      z -= mDepthOffset * step;
    }
  } else {
    z = mStart.GetZ() + mTime * mVelocity.GetZ();
  }
  projectile.PhysicsGOC()->MoveToWR_OverrideVelocity(mgr, CVector3f(x, y, z));
}

void CProjectileMotionPhysics::UpdateEffect(const CStateManager& mgr, IProjectileGOC& projectile, float dt) {}

bool CProjectileMotionPhysics::IsDone(const CStateManager& mgr, const IProjectileGOC& projectile) const {
  return GetData().mHasLifetime && mTime >= GetData().mLifetime;
}

bool CProjectileMotionPhysics::IsBounceAllowed(const CStateManager& mgr, const IProjectileGOC& projectile,
                                               CDynamicActorCollisionGOC& collision,
                                               const CCollisionInfoList& list) const {
  return GetData().mProjectileMotionCommonData.mIsBounceAllowed;
}

bool CProjectileMotionPhysics::DoBounce(CStateManager& mgr, IProjectileGOC& projectile,
                                        CDynamicActorCollisionGOC& collision, const CCollisionInfoList& list) {
  return false;
}

void CProjectileMotionPhysics::OnBounce(IProjectileGOC& projectile, CStateManager& mgr) {}

bool CProjectileMotionPhysics::IsReflectAllowed() const {
  return GetData().mProjectileMotionCommonData.mIsReflectAllowed;
}

void CProjectileMotionPhysics::RequestSecondaryMotion() {}

inline const CVector3f& CProjectileMotionPhysics::FindTarget(const IProjectileGOC& projectile,
                                                             const CStateManager& mgr) {
  if (!mTarget.valid()) {
    const TUniqueId id = projectile.FindLinkedObject(mgr.GetObjectManager(), projectile.GetTargetLink());
    if (const CEntityGOC* entity = NGOCUtils::GetRepresentativeEntity(id, mgr)) {
      mTarget = entity->Placement().mTranslation;
    } else {
      mTarget = projectile.GetOriginatorPositionWR();
    }
  }
  return *mTarget;
}
