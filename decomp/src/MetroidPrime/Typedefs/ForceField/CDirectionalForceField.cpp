#include "MetroidPrime/Typedefs/ForceField/CDirectionalForceField.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"

CDirectionalForceField::CDirectionalForceField(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IForceField(properties) {}

CDirectionalForceField::~CDirectionalForceField() {}

TYPEDEF_CLASS_SOURCE(DirectionalForceField, 0xb04dbf28)
TYPEDEF_CLASS_BUILDS(DirectionalForceField, ForceField)

CVector3f CDirectionalForceField::GetObjectForce(CStateManager& mgr, const ITouchableGOC& self,
                                                 const ITouchableGOC* other, const CTriggerForceGOC& trigger,
                                                 float force) const {
  return GetObjectForce(mgr, *self.EntityGOC(), other, trigger, force);
}

CVector3f CDirectionalForceField::GetObjectForce(CStateManager& mgr, const CEntityGOC& self, const ITouchableGOC* other,
                                                 const CTriggerForceGOC& trigger, float force) const {
  CVector3f direction = GetData().mDirection.AsNormalizedOrZero();
  if (GetData().mLocalSpace) {
    direction = self.Placement().mTransform.Rotate(direction);
  }
  return direction * force;
}
