#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDirectionalForceField.hpp"
#include "MetroidPrime/Typedefs/ForceField/IForceField.hpp"

class CDirectionalForceField : public IForceField {
public:
  CDirectionalForceField(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDirectionalForceField() override;

  TYPEDEF_CLASS(DirectionalForceField);

  CVector3f GetObjectForce(CStateManager& mgr, const ITouchableGOC& self, const ITouchableGOC* other,
                           const CTriggerForceGOC& trigger, float force) const override;
  CVector3f GetObjectForce(CStateManager& mgr, const CEntityGOC& self, const ITouchableGOC* other,
                           const CTriggerForceGOC& trigger, float force) const override;

private:
  const SLdrDirectionalForceField& GetData() const {
    return static_cast< const SLdrDirectionalForceField& >(*mProperties);
  }
};
CHECK_SIZEOF(CDirectionalForceField, 0x18);
