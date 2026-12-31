#include "MetroidPrime/Typedefs/ForceField/CRadialForceField.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/NForceField.hpp"

CRadialForceField::CRadialForceField(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IForceField(properties) {}

CRadialForceField::~CRadialForceField() {}

TYPEDEF_CLASS_SOURCE(RadialForceField, 0xd7951700)
TYPEDEF_CLASS_BUILDS(RadialForceField, ForceField)

CVector3f CRadialForceField::GetObjectForce(CStateManager& mgr, const ITouchableGOC& self, const ITouchableGOC* other,
                                            const CTriggerForceGOC& trigger, float force) const {
  return GetObjectForce(mgr, *self.EntityGOC(), other, trigger, force);
}

CVector3f CRadialForceField::GetObjectForce(CStateManager& mgr, const CEntityGOC& self, const ITouchableGOC* other,
                                            const CTriggerForceGOC& trigger, float force) const {
  if (other == nullptr) {
    return CVector3f::skZeroVector;
  }
  const CTransform4f& xf = self.Placement().mTransform;
  const CVector3f offset = xf.Rotate(GetData().mCenterOffset);
  const CVector3f center = CVector3f(xf.Get(0, 3), xf.Get(1, 3), xf.Get(2, 3)) + offset;
  CVector3f direction = center - other->EntityGOC()->Placement().mTranslation;
  if (GetData().mPushOutward) {
    direction = -direction;
  }
  return NForceField::calculate_constrained_direction(
             NForceField::ERadialForceConstraintPlane(GetData().mRadialForceConstraintPlane), direction) *
         force;
}
