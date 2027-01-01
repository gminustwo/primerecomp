#include "Kyoto/Physics/CPhysicsObject.hpp"

#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Physics/CPhysicsBroadPhase.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/IPhysicsMoverCollider.hpp"
#include "Kyoto/Physics/IPhysicsMovementIntegrator.hpp"

static const float kDefaultGroundVelocityDamp = 0.8f;

CPhysicsObject::CPhysicsObject(const rstl::ncrc_ptr< CCollidableObject >& collisionObject,
                               const CCollisionMaterial& material, NPhysicsTypes::EObjectType type,
                               const rstl::rc_ptr< IPhysicsMovementIntegrator >& integrator,
                               const rstl::rc_ptr< IPhysicsMoverCollider >& moverCollider,
                               const rstl::rc_ptr< ICollisionFilter >& filter,
                               const rstl::rc_ptr< IPhysicsCollisionResultFilter >& resultFilter,
                               float mass, const CVector3f& centerOfGravity,
                               const CVector3f& momentOfInertia, const CTransform4f& xf,
                               const TUniqueId& scriptObjectId, const TAreaId& area,
                               CPhysicsState::EObjectActivationState activationState)
: mId(kInvalidPhysicsObjectId)
, mScriptObjectId(scriptObjectId)
, mAreaId(area)
, mType(type)
, mState(mass, xf.GetColumn(3), CQuaternion::FromMatrix(xf.BuildMatrix3f()), xf.GetColumn(3),
         CQuaternion::FromMatrix(xf.BuildMatrix3f()), CVector3f::skZeroVector,
         CVector3f::skZeroVector, CAxisAngle::ZeroRotation(), CVector3f::skZeroVector,
         CAxisAngle::ZeroRotation(), CVector3f::skZeroVector, CAxisAngle::ZeroRotation(),
         CVector3f::skZeroVector, CAxisAngle::ZeroRotation(), CVector3f::skZeroVector,
         CAxisAngle::ZeroRotation(), momentOfInertia, centerOfGravity, 0.f, 0.f,
         kDefaultGroundVelocityDamp, CVector3f::skZeroVector, CPhysicsState::kCBR_Yes,
         CPhysicsState::kOS_OffGround, activationState, material, collisionObject, integrator,
         moverCollider, filter, resultFilter) {}

CAABox CPhysicsObject::PredictMotionBounds(const CPhysicsWorld& world, float dt) const {
  return mState.GetMoverCollider()->PredictMotionBounds(world, mState, dt);
}

void CPhysicsObject::__SetPhysicsObjectId(const TPhysicsObjectId& id) { mId = id; }

void CPhysicsObject::TeleportObject(const CVector3f& translation, const CQuaternion& rotation,
                                    ERetainPrevious retain) {
  mState.SetTranslation(translation);
  mState.SetRotation(rotation);
  if (retain == kRP_No) {
    mState.SetPreviousTranslation(translation);
    mState.SetPreviousRotation(rotation);
  }
}

void CPhysicsObject::TeleportObject(const CVector3f& translation, ERetainPrevious retain) {
  mState.SetTranslation(translation);
  if (retain == kRP_No) {
    mState.SetPreviousTranslation(translation);
  }
}

void CPhysicsObject::TeleportObject(const CTransform4f& xf, ERetainPrevious retain) {
  mState.SetTranslation(xf.GetColumn(3));
  mState.SetRotation(CQuaternion::FromMatrix(xf));
  if (retain == kRP_No) {
    mState.SetPreviousTranslation(xf.GetColumn(3));
    mState.SetPreviousRotation(CQuaternion::FromMatrix(xf));
  }
}

void CPhysicsObject::ForceScriptObjectIdChange(TUniqueId id) {
  mScriptObjectId = id;
  mState.SetScriptObjectId(id);
}

CTransform4f CPhysicsObject::GetTransform() const {
  return NPhysicsUtils::build_transform(mState.GetRotation(), mState.GetTranslation());
}

CPhysicsMotionState CPhysicsObject::PredictMotionState(const CPhysicsWorld& world,
                                                       float dt) const {
  return mState.GetMovementIntegrator()->PredictMotion(world, mState, dt,
                                                       IPhysicsMovementIntegrator::kAEM_Yes);
}

void CPhysicsObject::Stop() {
  mState.ClearForcesAndImpulses();
  mState.SetVelocity(CVector3f::skZeroVector);
  mState.SetAngularVelocity(CAxisAngle::ZeroRotation());
}

void CPhysicsObject::SetCollisionObject(rstl::ncrc_ptr< CCollidableObject > object) {
  object->SetPhysicsObjectId(mId);
  object->SetScriptObjectId(mScriptObjectId);
  mState.SetCollisionObject(object);
}

CAABox CPhysicsObject::GetTransformedCollisionBounds() const {
  const CCollidableObject* object = mState.GetCollisionObject().get();
  return object->GetTransformedAABox(
      NPhysicsUtils::build_transform(mState.GetRotation(), mState.GetTranslation()));
}

bool CPhysicsObject::HasRiders(const CPhysicsWorld& world) const {
  const CAABox box = mState.GetCollisionObject()->GetTransformedAABox(mState.GetTransform())
                         .MakePaddedAABox(CVector3f(0.1f, 0.1f, 0.1f));
  NPhysicsTypes::CPhysicsNearList nearList;
  const TPhysicsObjectId id = mId;
  world.GetBroadPhase().FindOverlap(box, id, nearList);
  for (NPhysicsTypes::CPhysicsNearList::const_iterator it = nearList.begin(); it != nearList.end(); ++it) {
    const CPhysicsObject* const object = world.GetPhysicsObjectById(*it);
    if (object != nullptr && object->mState.GetRiderController() == id) {
      return true;
    }
  }
  return false;
}
