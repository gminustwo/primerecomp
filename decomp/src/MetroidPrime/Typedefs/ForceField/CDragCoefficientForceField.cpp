#include "MetroidPrime/Typedefs/ForceField/CDragCoefficientForceField.hpp"

#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/NEntityUtils.hpp"

CDragCoefficientForceField::CDragCoefficientForceField(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IForceField(properties) {}

CDragCoefficientForceField::~CDragCoefficientForceField() {}

TYPEDEF_CLASS_SOURCE(DragCoefficientForceField, 0xbe2bde23)
TYPEDEF_CLASS_BUILDS(DragCoefficientForceField, ForceField)

CVector3f CDragCoefficientForceField::GetObjectForce(CStateManager& mgr, const ITouchableGOC& self,
                                                     const ITouchableGOC* other, const CTriggerForceGOC& trigger,
                                                     float force) const {
  if (other != nullptr) {
    if (const CPhysicsObject* object = NEntityUtils::GetPhysicsObject(mgr, *other->EntityGOC())) {
      const CVector3f momentum = object->GetState().GetVelocity() * object->GetState().GetMass();
      return momentum * (-GetData().mDragCoefficient * force);
    }
  }
  return CVector3f::skZeroVector;
}

CVector3f CDragCoefficientForceField::GetObjectForce(CStateManager& mgr, const CEntityGOC& self,
                                                     const ITouchableGOC* other, const CTriggerForceGOC& trigger,
                                                     float force) const {
  if (other != nullptr) {
    if (const CPhysicsObject* object = NEntityUtils::GetPhysicsObject(mgr, *other->EntityGOC())) {
      const CVector3f momentum = object->GetState().GetVelocity() * object->GetState().GetMass();
      return momentum * (-GetData().mDragCoefficient * force);
    }
  }
  return CVector3f::skZeroVector;
}
