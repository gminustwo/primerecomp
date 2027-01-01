#pragma once

#include "MetroidPrime/ScriptLoader/SLdrRadialProgressiveForceField.hpp"
#include "MetroidPrime/Typedefs/ForceField/IForceField.hpp"

class CRadialProgressiveForceField : public IForceField {
public:
  CRadialProgressiveForceField(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CRadialProgressiveForceField() override;

  TYPEDEF_CLASS(RadialProgressiveForceField);

  CVector3f GetObjectForce(CStateManager& mgr, const ITouchableGOC& self, const ITouchableGOC* other,
                           const CTriggerForceGOC& trigger, float force) const override;
  CVector3f GetObjectForce(CStateManager& mgr, const CEntityGOC& self, const ITouchableGOC* other,
                           const CTriggerForceGOC& trigger, float force) const override;

private:
  const SLdrRadialProgressiveForceField& GetData() const {
    return static_cast< const SLdrRadialProgressiveForceField& >(*mProperties);
  }
};
CHECK_SIZEOF(CRadialProgressiveForceField, 0x18);
