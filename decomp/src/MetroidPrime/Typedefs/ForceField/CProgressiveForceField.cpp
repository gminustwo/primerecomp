#include "MetroidPrime/Typedefs/ForceField/CProgressiveForceField.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"

struct SExtent {
  float mNear;
  float mFar;
};

// How far a box reaches along a direction.
static SExtent GetExtent(const CAABox& box, const CVector3f& direction) {
  const CVector3f nearest = box.ClosestPointAlongVector(direction);
  const CVector3f farthest = box.FurthestPointAlongVector(direction);
  return {CVector3f::Dot(direction, nearest), CVector3f::Dot(direction, farthest)};
}

CProgressiveForceField::CProgressiveForceField(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IForceField(properties) {}

CProgressiveForceField::~CProgressiveForceField() {}

TYPEDEF_CLASS_SOURCE(ProgressiveForceField, 0x6ad00a54)
TYPEDEF_CLASS_BUILDS(ProgressiveForceField, ForceField)

CVector3f CProgressiveForceField::GetObjectForce(CStateManager& mgr, const ITouchableGOC& self,
                                                 const ITouchableGOC* other, const CTriggerForceGOC& trigger,
                                                 float force) const {
  CVector3f direction = GetData().mDirection.AsNormalizedOrZero();
  if (GetData().mLocalSpace) {
    direction = self.EntityGOC()->Placement().mTransform.Rotate(direction);
  }
  if (other != nullptr) {
    const SExtent theirs = GetExtent(other->GetTouchBounds(mgr), direction);
    const SExtent ours = GetExtent(self.GetTouchBounds(mgr), direction);
    const float length = ours.mFar - ours.mNear;
    if (length > 1.1920929e-7f) {
      force *= GetData().mSpline.EvaluateAt(CMath::Clamp(0.f, (theirs.mNear - ours.mNear) / length, 1.f), nullptr);
    }
  }
  return direction * force;
}

CVector3f CProgressiveForceField::GetObjectForce(CStateManager& mgr, const CEntityGOC& self, const ITouchableGOC* other,
                                                 const CTriggerForceGOC& trigger, float force) const {
  CGameObjectComponent* touchable = mgr.GetObjectManager().GetComponentById(
      self.GetFirstComponentByInterfaceType(mgr.GetObjectManager(), EComponentInterfaceType(0x3f069be4)));
  if (touchable == nullptr) {
    return CVector3f::skZeroVector;
  }
  return GetObjectForce(mgr, static_cast< const ITouchableGOC& >(*touchable), other, trigger, force);
}
