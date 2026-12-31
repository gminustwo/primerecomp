#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDragCoefficientForceField.hpp"
#include "MetroidPrime/Typedefs/ForceField/IForceField.hpp"

class CDragCoefficientForceField : public IForceField {
public:
  CDragCoefficientForceField(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDragCoefficientForceField() override;

  TYPEDEF_CLASS(DragCoefficientForceField);

  CVector3f GetObjectForce(CStateManager& mgr, const ITouchableGOC& self, const ITouchableGOC* other,
                           const CTriggerForceGOC& trigger, float force) const override;
  CVector3f GetObjectForce(CStateManager& mgr, const CEntityGOC& self, const ITouchableGOC* other,
                           const CTriggerForceGOC& trigger, float force) const override;

private:
  const SLdrDragCoefficientForceField& GetData() const {
    return static_cast< const SLdrDragCoefficientForceField& >(*mProperties);
  }
};
CHECK_SIZEOF(CDragCoefficientForceField, 0x18);
