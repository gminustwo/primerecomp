#pragma once

#include "MetroidPrime/ScriptLoader/SLdrProgressiveForceField.hpp"
#include "MetroidPrime/Typedefs/ForceField/IForceField.hpp"

class CProgressiveForceField : public IForceField {
public:
  CProgressiveForceField(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CProgressiveForceField() override;

  TYPEDEF_CLASS(ProgressiveForceField);

  CVector3f GetObjectForce(CStateManager& mgr, const ITouchableGOC& self, const ITouchableGOC* other,
                           const CTriggerForceGOC& trigger, float force) const override;
  CVector3f GetObjectForce(CStateManager& mgr, const CEntityGOC& self, const ITouchableGOC* other,
                           const CTriggerForceGOC& trigger, float force) const override;

private:
  const SLdrProgressiveForceField& GetData() const {
    return static_cast< const SLdrProgressiveForceField& >(*mProperties);
  }
};
CHECK_SIZEOF(CProgressiveForceField, 0x18);
