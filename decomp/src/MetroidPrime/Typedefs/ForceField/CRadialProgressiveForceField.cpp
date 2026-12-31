#include "MetroidPrime/Typedefs/ForceField/CRadialProgressiveForceField.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/NForceField.hpp"

CRadialProgressiveForceField::CRadialProgressiveForceField(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IForceField(properties) {}

CRadialProgressiveForceField::~CRadialProgressiveForceField() {}

TYPEDEF_CLASS_SOURCE(RadialProgressiveForceField, 0x69c85ede)
TYPEDEF_CLASS_BUILDS(RadialProgressiveForceField, ForceField)

CVector3f CRadialProgressiveForceField::GetObjectForce(CStateManager& mgr, const ITouchableGOC& self,
                                                       const ITouchableGOC* other, const CTriggerForceGOC& trigger,
                                                       float force) const {
  if (other == nullptr) {
    return CVector3f::skZeroVector;
  }
  const CTransform4f& xf = self.EntityGOC()->Placement().mTransform;
  const CVector3f center = xf.Rotate(GetData().mCenterOffset) + CVector3f(xf.Get(0, 3), xf.Get(1, 3), xf.Get(2, 3));
  const CVector3f direction = NForceField::calculate_constrained_direction(
      NForceField::ERadialForceConstraintPlane(GetData().mRadialForceConstraintPlane),
      other->EntityGOC()->Placement().mTranslation - center);
  const float at = CVector3f::Dot(direction, other->GetTouchBounds(mgr).ClosestPointAlongVector(direction));
  const float nearest = CVector3f::Dot(direction, self.GetTouchBounds(mgr).ClosestPointAlongVector(direction));
  const float length = CVector3f::Dot(center, direction) - nearest;
  if (length > 1.1920929e-7f) {
    force *= GetData().mSpline.EvaluateAt(CMath::Clamp(0.f, (at - nearest) / length, 1.f), nullptr);
  }
  return direction * force;
}

CVector3f CRadialProgressiveForceField::GetObjectForce(CStateManager& mgr, const CEntityGOC& self,
                                                       const ITouchableGOC* other, const CTriggerForceGOC& trigger,
                                                       float force) const {
  return CVector3f::skZeroVector;
}
